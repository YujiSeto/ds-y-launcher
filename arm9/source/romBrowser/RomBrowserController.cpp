#include "common.h"
#include <array>
#include "picoLoaderBootstrap.h"
#include "PicoLoaderProcess.h"
#include "settings/SettingsProcess.h"
#include "FileType/ExtensionFileTypeProvider.h"
#include "FileType/FileType.h"
#include "SdFolderFactory.h"
#include "services/settings/IAppSettingsService.h"
#include "cheats/UsrCheatRepositoryFactory.h"
#include "cheats/EmptyCheatRepository.h"
#include "cheats/PicoLoaderCheatDataFactory.h"
#include "sfx/UiSfx.h"
#include "RomBrowserController.h"

RomBrowserController::RomBrowserController(
    IAppSettingsService* appSettingsService, TaskQueueBase* ioTaskQueue,
    TaskQueueBase* bgTaskQueue)
    : _appSettingsService(appSettingsService)
    , _ioTaskQueue(ioTaskQueue), _bgTaskQueue(bgTaskQueue)
    , _fileTypeProvider(appSettingsService->GetAppSettings()) { }

void RomBrowserController::NavigateUp()
{
    UiSfx::Play(UiSfx::Sound::Back);
    if (_browseMode != RomBrowserBrowseMode::Folder)
    {
        _pendingBrowseMode = RomBrowserBrowseMode::Folder;
        StringUtil::Copy(_navigatePath, _lastFolderPath, sizeof(_navigatePath) / sizeof(_navigatePath[0]));
        _stateMachine.Fire(RomBrowserStateTrigger::Navigate);
    }
    else
    {
        NavigateToPath("..");
    }
}

void RomBrowserController::NavigateToPath(const TCHAR* name)
{
    _pendingBrowseMode = RomBrowserBrowseMode::Folder;
    StringUtil::Copy(_navigatePath, name, sizeof(_navigatePath) / sizeof(_navigatePath[0]));
    _stateMachine.Fire(RomBrowserStateTrigger::Navigate);
}

void RomBrowserController::ShowFavorites()
{
    if (_browseMode == RomBrowserBrowseMode::Favorites)
    {
        NavigateUp();
        return;
    }
    UiSfx::Play(UiSfx::Sound::Confirm);
    _pendingBrowseMode = RomBrowserBrowseMode::Favorites;
    _stateMachine.Fire(RomBrowserStateTrigger::Navigate);
}

void RomBrowserController::ShowRecents()
{
    if (_browseMode == RomBrowserBrowseMode::Recents)
    {
        NavigateUp();
        return;
    }
    UiSfx::Play(UiSfx::Sound::Confirm);
    _pendingBrowseMode = RomBrowserBrowseMode::Recents;
    _stateMachine.Fire(RomBrowserStateTrigger::Navigate);
}

void RomBrowserController::LaunchFile(const FileInfo& fileInfo)
{
    UiSfx::Play(UiSfx::Sound::Launch);
    _triggerFileInfo = FileInfo(fileInfo);
    _stateMachine.Fire(RomBrowserStateTrigger::Launch);
}

void RomBrowserController::LaunchPkmnChest()
{
    UiSfx::Play(UiSfx::Sound::Confirm);
    _stateMachine.Fire(RomBrowserStateTrigger::LaunchPkmnChest);
}

void RomBrowserController::HidePkmnChestNotFound()
{
    UiSfx::Play(UiSfx::Sound::Back);
    _stateMachine.Fire(RomBrowserStateTrigger::HidePkmnChestNotFound);
}

void RomBrowserController::ShowGameInfo(const FileInfo& fileInfo)
{
    UiSfx::Play(UiSfx::Sound::Confirm);
    _triggerFileInfo = FileInfo(fileInfo);
    BuildFullPath(_triggerFileInfo, _triggerFullPath, sizeof(_triggerFullPath));
    _triggerIsFavorite = _gameLibraryService.IsFavorite(_triggerFullPath);
    _favoritesRefreshPending = false;
    _stateMachine.Fire(RomBrowserStateTrigger::ShowGameInfo);
}

void RomBrowserController::HideGameInfo()
{
    UiSfx::Play(UiSfx::Sound::Back);
    _stateMachine.Fire(RomBrowserStateTrigger::HideGameInfo);
    if (_favoritesRefreshPending && _browseMode == RomBrowserBrowseMode::Favorites)
    {
        _favoritesRefreshPending = false;
        _refreshFavoritesOnBrowser = true;
    }
}

void RomBrowserController::ToggleTriggerFileFavorite()
{
    if (_triggerFullPath[0] == '\0')
        return;

    _triggerIsFavorite = !_triggerIsFavorite;
    if (_browseMode == RomBrowserBrowseMode::Favorites)
    {
        _favoritesRefreshPending = true;
    }
    UiSfx::Play(UiSfx::Sound::Confirm);

    String<char, 256> pathCopy(_triggerFullPath);
    _ioTaskQueue->Enqueue([this, pathCopy] (const vu8& cancelRequested)
    {
        _gameLibraryService.ToggleFavorite(pathCopy.GetString());
        return TaskResult<void>::Completed();
    });
}

void RomBrowserController::ShowDisplaySettings()
{
    UiSfx::Play(UiSfx::Sound::Confirm);
    _stateMachine.Fire(RomBrowserStateTrigger::ShowDisplaySettings);
}

void RomBrowserController::HideDisplaySettings()
{
    UiSfx::Play(UiSfx::Sound::Back);
    if (_saveSettingsPending)
    {
        _saveSettingsPending = false;
        _ioTaskQueue->Enqueue([this] (const vu8& cancelRequested)
        {
            _appSettingsService->Save();
            return TaskResult<void>::Completed();
        });
    }
    _stateMachine.Fire(RomBrowserStateTrigger::HideDisplaySettings);
}

void RomBrowserController::GotoSettingsScreen()
{
    UiSfx::Play(UiSfx::Sound::Confirm);
    _stateMachine.Fire(RomBrowserStateTrigger::GotoSettingsScreen);
}

void RomBrowserController::SetRomBrowserDisplaySettings(
    const RomBrowserDisplaySettings& romBrowserDisplaySettings)
{
    UiSfx::Play(UiSfx::Sound::Confirm);
    _appSettingsService->GetAppSettings().romBrowserDisplaySettings = romBrowserDisplaySettings;
    _saveSettingsPending = true;
    _stateMachine.Fire(RomBrowserStateTrigger::ChangeDisplayMode);
}

void RomBrowserController::SetShowSplash(bool showSplash)
{
    UiSfx::Play(UiSfx::Sound::Confirm);
    _appSettingsService->GetAppSettings().showSplash = showSplash;
    _saveSettingsPending = true;
}

void RomBrowserController::SetUiSfxEnabled(bool enabled)
{
    _appSettingsService->GetAppSettings().uiSfxEnabled = enabled;
    UiSfx::SetEnabled(enabled);
    if (enabled)
    {
        UiSfx::Play(UiSfx::Sound::Confirm);
    }
    _saveSettingsPending = true;
}

void RomBrowserController::SetShowStatusBar(bool showStatusBar)
{
    UiSfx::Play(UiSfx::Sound::Confirm);
    _appSettingsService->GetAppSettings().showStatusBar = showStatusBar;
    _saveSettingsPending = true;
}

void RomBrowserController::Update()
{
    _stateMachine.Update();
    if (_stateMachine.HasStateChanged())
    {
        HandleTrigger();
    }
    switch (_stateMachine.GetCurrentState())
    {
        case RomBrowserState::Start:
        {
            LOG_DEBUG("RomBrowserState::Start\n");
            const auto& lastUsed = _appSettingsService->GetAppSettings().lastUsedFilePath;
            if (strlen(lastUsed.GetString()) != 0)
            {
                NavigateToPath(lastUsed.GetString());
            }
            else
            {
                // Empty string instructs HandleNavigateTrigger to auto-detect default ROMs folder
                NavigateToPath("");
            }
            break;
        }
        case RomBrowserState::Browser:
        {
            if (_refreshFavoritesOnBrowser)
            {
                _refreshFavoritesOnBrowser = false;
                _pendingBrowseMode = RomBrowserBrowseMode::Favorites;
                _stateMachine.Fire(RomBrowserStateTrigger::Navigate);
            }
            break;
        }
        case RomBrowserState::LoadingFolder:
        {
            if (_navigateTask.GetTask().IsCompletedSuccessfully())
            {
                _navigateTask.Dispose();
                _stateMachine.Fire(RomBrowserStateTrigger::FolderLoadDone);
            }
            break;
        }
        case RomBrowserState::CheckingPkmnChest:
        {
            if (_pkmnChestLookupTask.GetTask().IsCompletedSuccessfully())
            {
                _pkmnChestLookupTask.Dispose();
                if (_pkmnChestFound)
                {
                    _stateMachine.Fire(RomBrowserStateTrigger::PkmnChestFound);
                }
                else
                {
                    _stateMachine.Fire(RomBrowserStateTrigger::PkmnChestNotFound);
                }
            }
            break;
        }
        case RomBrowserState::Launching:
        default:
        {
            break;
        }
    }
}

void RomBrowserController::HandleTrigger()
{
    switch (_stateMachine.GetLastTrigger())
    {
        case RomBrowserStateTrigger::Navigate:
            HandleNavigateTrigger();
            break;

        case RomBrowserStateTrigger::FolderLoadDone:
            HandleFolderLoadDoneTrigger();
            break;

        case RomBrowserStateTrigger::Launch:
            HandleLaunchTrigger();
            break;

        case RomBrowserStateTrigger::LaunchPkmnChest:
            HandleLaunchPkmnChestTrigger();
            break;

        case RomBrowserStateTrigger::PkmnChestFound:
            HandlePkmnChestFoundTrigger();
            break;

        case RomBrowserStateTrigger::ChangeDisplayMode:
            HandleChangeDisplayModeTrigger();
            break;

        case RomBrowserStateTrigger::GotoSettingsScreen:
            HandleGotoSettingsScreenTrigger();
            break;

        default:
            break;
    }
}

void RomBrowserController::HandleNavigateTrigger()
{
    LOG_DEBUG("RomBrowserStateTrigger::Navigate\n");
    _navigateTask = _ioTaskQueue->Enqueue([this] (const vu8& cancelRequested)
    {
        if (!_coverRepository)
        {
            _coverRepository = std::make_unique<CoverRepository>();
            _coverRepository->Initialize();
        }
        if (!_iconRepository)
        {
            _iconRepository = std::make_unique<IconRepository>();
            _iconRepository->Initialize();
        }
        if (!_bannerRepository)
        {
            _bannerRepository = std::make_unique<BannerRepository>();
            _bannerRepository->Initialize();
        }
        if (!_cheatRepository)
        {
            _cheatRepository = UsrCheatRepositoryFactory().FromUsrCheatDat("/_pico/usrcheat.dat");
            if (!_cheatRepository)
            {
                // When usrcheat.dat is not found or cannot be read use a dummy empty cheat repository
                _cheatRepository = std::make_unique<EmptyCheatRepository>();
            }
        }

        _gameLibraryService.Load();

        u64 startTick = gTickCounter.GetValue();
        _browseMode = _pendingBrowseMode;
        _navigateFileName = nullptr;
        SdFolderFactory sdFolderFactory { &_fileTypeProvider };

        if (_browseMode == RomBrowserBrowseMode::Favorites)
        {
            u32 count = _gameLibraryService.GetFavoriteCount();
            const char* paths[GameLibraryService::MaxFavorites];
            for (u32 i = 0; i < count; i++)
                paths[i] = _gameLibraryService.GetFavoritePath(i);
            _newSdFolder = sdFolderFactory.CreateFromFilePaths(paths, count);
        }
        else if (_browseMode == RomBrowserBrowseMode::Recents)
        {
            u32 count = _gameLibraryService.GetRecentCount();
            const char* paths[GameLibraryService::MaxRecents];
            for (u32 i = 0; i < count; i++)
                paths[i] = _gameLibraryService.GetRecentPath(i);
            _newSdFolder = sdFolderFactory.CreateFromFilePaths(paths, count);
        }
        else
        {
            auto trySelectDefaultFolder = [&]()
            {
                const char* configuredDefault = _appSettingsService->GetAppSettings().defaultFolder.GetString();
                const char* candidates[] =
                {
                    configuredDefault,
                    "/roms",
                    "/games",
                    "/nds"
                };
                for (const char* candidate : candidates)
                {
                    if (candidate == nullptr || candidate[0] == '\0' || strcmp(candidate, "/") == 0)
                        continue;
                    FILINFO info;
                    if (f_stat(candidate, &info) == FR_OK && (info.fattrib & AM_DIR))
                    {
                        StringUtil::Copy(_navigatePath, candidate, sizeof(_navigatePath) / sizeof(_navigatePath[0]));
                        return;
                    }
                }
                StringUtil::Copy(_navigatePath, "/", sizeof(_navigatePath) / sizeof(_navigatePath[0]));
            };

            if (_navigatePath[0] == '\0')
            {
                trySelectDefaultFolder();
            }
            else if (strcmp(_navigatePath, "/") != 0 && strcmp(_navigatePath, "..") != 0) // can't f_stat on root dir or parent nav
            {
                FILINFO fileInfo;
                if (f_stat(_navigatePath, &fileInfo) != FR_OK)
                {
                    trySelectDefaultFolder();
                }
                else if (!(fileInfo.fattrib & AM_DIR))
                {
                    _navigateFileName = strrchr(_navigatePath, '/') + 1;
                    _navigateFileName[-1] = 0;
                }
            }
            f_chdir(_navigatePath);
            f_getcwd(_lastFolderPath, sizeof(_lastFolderPath) / sizeof(_lastFolderPath[0]));
            _newSdFolder = sdFolderFactory.CreateFromPath(".");
        }

        u64 endTick = gTickCounter.GetValue();
        LOG_DEBUG("Loading files in folder took: %d us\n", (u32)TickCounter::TicksToMicroSeconds(endTick - startTick));
        return TaskResult<void>::Completed();
    });
}

void RomBrowserController::HandleFolderLoadDoneTrigger()
{
    LOG_DEBUG("RomBrowserStateTrigger::FolderLoadDone\n");
    _romBrowserViewModel.Reset();
    _sdFolder = std::move(_newSdFolder);
    _romBrowserViewModel = SharedPtr<RomBrowserViewModel>::MakeShared(this, _navigateFileName);
}

void RomBrowserController::HandleLaunchTrigger()
{
    LOG_DEBUG("RomBrowserStateTrigger::Launch\n");
    _ioTaskQueue->Enqueue([this] (const vu8& cancelRequested)
    {
        UpdateLastUsedFilepath();
        SetPicoLoaderParams();
        LoadCheats();
        return TaskResult<void>::Completed();
    });
}

void RomBrowserController::HandleLaunchPkmnChestTrigger()
{
    LOG_DEBUG("RomBrowserStateTrigger::LaunchPkmnChest\n");
    _pkmnChestFound = false;
    _resolvedPkmnChestPath[0] = 0;
    _pkmnChestLookupTask = _ioTaskQueue->Enqueue([this] (const vu8& cancelRequested)
    {
        const char* configuredPath = _appSettingsService->GetAppSettings().pkmnChestPath.GetString();
        const char* candidates[] =
        {
            configuredPath,
            "/_pico/tools/pkmn-chest.nds",
            "/_nds/pkmn-chest/pkmn-chest.nds",
            "/_nds/pkmn-chest.nds",
            "/pkmn-chest.nds"
        };

        for (const char* candidate : candidates)
        {
            if (candidate == nullptr || candidate[0] == '\0')
                continue;

            FILINFO fileInfo;
            if (f_stat(candidate, &fileInfo) == FR_OK && !(fileInfo.fattrib & AM_DIR))
            {
                StringUtil::Copy(_resolvedPkmnChestPath, candidate, sizeof(_resolvedPkmnChestPath));
                _pkmnChestFound = true;
                break;
            }
        }

        return TaskResult<void>::Completed();
    });
}

void RomBrowserController::HandlePkmnChestFoundTrigger()
{
    LOG_DEBUG("RomBrowserStateTrigger::PkmnChestFound (%s)\n", _resolvedPkmnChestPath);
    UiSfx::Play(UiSfx::Sound::Launch);
    auto loadParams = pload_getLoadParams();
    loadParams->savePath[0] = 0;
    loadParams->arguments[0] = 0;
    loadParams->argumentsLength = 0;
    StringUtil::Copy(loadParams->romPath, _resolvedPkmnChestPath, sizeof(loadParams->romPath));
    pload_setCheatData(nullptr);
    gProcessManager.Goto<PicoLoaderProcess>();
}

void RomBrowserController::HandleChangeDisplayModeTrigger()
{
    LOG_DEBUG("RomBrowserStateTrigger::ChangeDisplayMode\n");
    _romBrowserViewModel = SharedPtr<RomBrowserViewModel>::MakeShared(this);
}

void RomBrowserController::HandleGotoSettingsScreenTrigger()
{
    gProcessManager.Goto<SettingsProcess>();
}

void RomBrowserController::BuildFullPath(const FileInfo& fileInfo, char* dst, u32 dstSize) const
{
    if (fileInfo.GetFullPath() != nullptr && fileInfo.GetFullPath()[0] != '\0')
    {
        StringUtil::Copy(dst, fileInfo.GetFullPath(), dstSize);
        return;
    }

    StringUtil::Copy(dst, _lastFolderPath, dstSize);
    int idx = strlcat(dst, "/", dstSize);
    if (idx >= 2 && dst[idx - 2] == '/')
    {
        dst[idx - 1] = 0;
    }
    strlcat(dst, fileInfo.GetFileName(), dstSize);
}

void RomBrowserController::UpdateLastUsedFilepath()
{
    BuildFullPath(_triggerFileInfo, _navigatePath, sizeof(_navigatePath));
    _gameLibraryService.RecordRecent(_navigatePath);
    _appSettingsService->GetAppSettings().lastUsedFilePath = _navigatePath;
    _appSettingsService->Save();
}

void RomBrowserController::SetPicoLoaderParams() const
{
    auto loadParams = pload_getLoadParams();
    loadParams->savePath[0] = 0;
    loadParams->arguments[0] = 0;
    loadParams->argumentsLength = 0;
    if (_triggerFileInfo.GetFileType()->TrySetLaunchParameters(loadParams, _navigatePath))
    {
        gProcessManager.Goto<PicoLoaderProcess>();
    }
    else
    {
        LOG_FATAL("Failed to set launch parameters.\n");
    }
}

void RomBrowserController::LoadCheats() const
{
    auto cheats = _cheatRepository->GetCheatsForGame(_triggerFileInfo.GetFastFileRef());
    auto cheatData = PicoLoaderCheatDataFactory().CreateCheatData(cheats);
    pload_setCheatData(cheatData);
}
