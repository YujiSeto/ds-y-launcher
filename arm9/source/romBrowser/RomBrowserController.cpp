#include "common.h"
#include <array>
#include "picoLoaderBootstrap.h"
#include "PicoLoaderProcess.h"
#include "App.h"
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

namespace
{
    const char* stripDrivePrefix(const char* path)
    {
        if (path == nullptr || path[0] == '\0')
            return "/";
        const char* colon = strchr(path, ':');
        return (colon != nullptr && colon[1] != '\0') ? (colon + 1) : path;
    }
}

RomBrowserController::RomBrowserController(
    IAppSettingsService* appSettingsService, TaskQueueBase* ioTaskQueue,
    TaskQueueBase* bgTaskQueue)
    : _appSettingsService(appSettingsService)
    , _ioTaskQueue(ioTaskQueue), _bgTaskQueue(bgTaskQueue)
    , _fileTypeProvider(appSettingsService->GetAppSettings()) { }

void RomBrowserController::NavigateUp()
{
    if (_browseMode != RomBrowserBrowseMode::Folder)
    {
        UiSfx::Play(UiSfx::Sound::Back);
        _pendingBrowseMode = RomBrowserBrowseMode::Folder;
        StringUtil::Copy(_navigatePath, _lastFolderPath, sizeof(_navigatePath) / sizeof(_navigatePath[0]));
        _stateMachine.Fire(RomBrowserStateTrigger::Navigate);
    }
    else
    {
        const char* cur = stripDrivePrefix(_lastFolderPath);
        const char* home = stripDrivePrefix(_homeFolderPath);
        if (strcasecmp(cur, home) == 0 || strcmp(cur, "/") == 0)
        {
            return;
        }
        UiSfx::Play(UiSfx::Sound::Back);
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

void RomBrowserController::ShowTools()
{
    if (_browseMode == RomBrowserBrowseMode::Tools)
    {
        NavigateUp();
        return;
    }
    UiSfx::Play(UiSfx::Sound::Confirm);
    _pendingBrowseMode = RomBrowserBrowseMode::Tools;
    _stateMachine.Fire(RomBrowserStateTrigger::Navigate);
}

void RomBrowserController::LaunchFile(const FileInfo& fileInfo)
{
    UiSfx::Play(UiSfx::Sound::Launch);
    _triggerFileInfo = FileInfo(fileInfo);
    _stateMachine.Fire(RomBrowserStateTrigger::Launch);
}

void RomBrowserController::HidePkmnChestNotFound()
{
    UiSfx::Play(UiSfx::Sound::Back);
    _stateMachine.Fire(RomBrowserStateTrigger::HidePkmnChestNotFound);
}

void RomBrowserController::ShowGameInfo(const FileInfo& fileInfo)
{
    if (!_cheatRepository || !_cheatRepository->HasCheatDatabase())
    {
        UiSfx::Play(UiSfx::Sound::Back);
        return;
    }
    UiSfx::Play(UiSfx::Sound::Confirm);
    _triggerFileInfo = FileInfo(fileInfo);
    _stateMachine.Fire(RomBrowserStateTrigger::ShowGameInfo);
}

void RomBrowserController::HideGameInfo()
{
    UiSfx::Play(UiSfx::Sound::Back);
    _stateMachine.Fire(RomBrowserStateTrigger::HideGameInfo);
}

bool RomBrowserController::IsFileFavorite(const FileInfo& fileInfo) const
{
    if (_browseMode == RomBrowserBrowseMode::Tools)
        return false;
    if (fileInfo.GetFileType()->GetClassification() == FileTypeClassification::Folder)
        return false;

    char fullPath[256];
    BuildFullPath(fileInfo, fullPath, sizeof(fullPath));
    return _gameLibraryService.IsFavorite(fullPath);
}

void RomBrowserController::ToggleFavorite(const FileInfo& fileInfo)
{
    if (_browseMode == RomBrowserBrowseMode::Tools)
        return;
    if (fileInfo.GetFileType()->GetClassification() == FileTypeClassification::Folder)
        return;

    char fullPath[256];
    BuildFullPath(fileInfo, fullPath, sizeof(fullPath));
    if (fullPath[0] == '\0')
        return;

    bool added = _gameLibraryService.ToggleFavoriteInMemory(fullPath);
    _favoritesVersion++;
    UiSfx::Play(added ? UiSfx::Sound::Confirm : UiSfx::Sound::Back);

    u32 snapCount = 0;
    auto snapshot = _gameLibraryService.SnapshotFavorites(snapCount);
    _ioTaskQueue->Enqueue([snapshot = std::move(snapshot), snapCount] (const vu8& cancelRequested)
    {
        GameLibraryService::SaveFavoritesSnapshot(snapshot.get(), snapCount);
        return TaskResult<void>::Completed();
    });

    if (!added && _browseMode == RomBrowserBrowseMode::Favorites)
    {
        _pendingBrowseMode = RomBrowserBrowseMode::Favorites;
        _stateMachine.Fire(RomBrowserStateTrigger::Navigate);
    }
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
    if (_saveSettingsPending)
    {
        _saveSettingsPending = false;
        _ioTaskQueue->Enqueue([this] (const vu8& cancelRequested)
        {
            _appSettingsService->Save();
            return TaskResult<void>::Completed();
        });
    }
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

void RomBrowserController::SetDefaultFolder(const char* path)
{
    UiSfx::Play(UiSfx::Sound::Confirm);
    const char* cleanPath = (path != nullptr && path[0] != '\0') ? stripDrivePrefix(path) : "";
    _appSettingsService->GetAppSettings().defaultFolder = cleanPath;
    if (cleanPath[0] != '\0')
    {
        StringUtil::Copy(_homeFolderPath, cleanPath, sizeof(_homeFolderPath));
        _homeFolderResolved = true;
    }
    else
    {
        _homeFolderResolved = false;
    }
    _saveSettingsPending = true;
}

bool RomBrowserController::IsDarkAppearance() const
{
    const char* theme = _appSettingsService->GetAppSettings().theme.GetString();
    return strcasecmp(theme, "ds_light") != 0 && strcasecmp(theme, "material") != 0;
}

void RomBrowserController::ToggleAppearance()
{
    UiSfx::Play(UiSfx::Sound::Confirm);
    _appSettingsService->GetAppSettings().theme = IsDarkAppearance() ? "ds_light" : "ds_dark";
    _saveSettingsPending = false;
    _ioTaskQueue->Enqueue([this] (const vu8& cancelRequested)
    {
        _appSettingsService->Save();
        return TaskResult<void>::Completed();
    });
    App::SkipNextSplash();
    gProcessManager.Goto<App>();
}

void RomBrowserController::SetExitComboKeys(u16 keys)
{
    UiSfx::Play(UiSfx::Sound::Confirm);
    _appSettingsService->GetAppSettings().exitComboKeys = keys;
    _saveSettingsPending = true;
}

void RomBrowserController::SetGameLanguage(u8 language)
{
    UiSfx::Play(UiSfx::Sound::Confirm);
    _appSettingsService->GetAppSettings().gameLanguage = language;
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
            const auto& settings = _appSettingsService->GetAppSettings();
            const char* defaultFolder = settings.defaultFolder.GetString();
            const char* rawLastUsed = settings.lastUsedFilePath.GetString();
            const char* lastUsed = (rawLastUsed[0] != '\0') ? stripDrivePrefix(rawLastUsed) : "";

            if (defaultFolder[0] != '\0')
            {
                if (strcmp(defaultFolder, "/") == 0)
                {
                    NavigateToPath(lastUsed[0] != '\0' ? lastUsed : "/");
                }
                else
                {
                    size_t defLen = strlen(defaultFolder);
                    if (strncasecmp(lastUsed, defaultFolder, defLen) == 0 && lastUsed[defLen] == '/')
                    {
                        NavigateToPath(lastUsed);
                    }
                    else
                    {
                        NavigateToPath(defaultFolder);
                    }
                }
            }
            else
            {
                const char* secondSlash = (lastUsed[0] == '/')
                    ? strchr(lastUsed + 1, '/')
                    : strchr(lastUsed, '/');
                if (lastUsed[0] != '\0' && secondSlash != nullptr)
                {
                    NavigateToPath(lastUsed);
                }
                else
                {
                    // Empty string instructs HandleNavigateTrigger to auto-detect default ROMs folder
                    NavigateToPath("");
                }
            }
            break;
        }
        case RomBrowserState::Browser:
        {
            break;
        }
        case RomBrowserState::LoadingFolder:
        {
            if (_navigateTask.GetTask().IsCompletedSuccessfully())
            {
                _navigateTask.Dispose();
                if (_toolsEmpty)
                {
                    _toolsEmpty = false;
                    _stateMachine.Fire(RomBrowserStateTrigger::PkmnChestNotFound);
                }
                else
                {
                    _stateMachine.Fire(RomBrowserStateTrigger::FolderLoadDone);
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
            const char* cheatPaths[] =
            {
                "/_pico/usrcheat.dat",
                "/usrcheat.dat",
                "/_nds/TWiLightMenu/extras/usrcheat.dat"
            };
            UsrCheatRepositoryFactory cheatFactory;
            for (const char* path : cheatPaths)
            {
                _cheatRepository = cheatFactory.FromUsrCheatDat(path);
                if (_cheatRepository)
                    break;
            }
            if (!_cheatRepository)
            {
                // When usrcheat.dat is not found or cannot be read use a dummy empty cheat repository
                _cheatRepository = std::make_unique<EmptyCheatRepository>();
            }
        }

        _gameLibraryService.Load();

        u64 startTick = gTickCounter.GetValue();
        auto prevBrowseMode = _browseMode;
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
        else if (_browseMode == RomBrowserBrowseMode::Tools)
        {
            static constexpr u32 MaxTools = 32;
            auto toolPaths = std::make_unique<String<char, 256>[]>(MaxTools);
            const char* pathPtrs[MaxTools];
            u32 count = 0;

            auto toolsDir = std::make_unique<DIR>();
            auto entryInfo = std::make_unique<FILINFO>();
            auto subDir = std::make_unique<DIR>();
            auto subInfo = std::make_unique<FILINFO>();

            auto isToolNds = [](const char* name) -> bool
            {
                if (!name || name[0] == '.')
                    return false;
                const char* dot = strrchr(name, '.');
                return dot && (!strcasecmp(dot, ".nds") || !strcasecmp(dot, ".dsi"));
            };

            if (f_opendir(toolsDir.get(), "/_pico/tools") == FR_OK)
            {
                while (count < MaxTools && f_readdir(toolsDir.get(), entryInfo.get()) == FR_OK && entryInfo->fname[0] != '\0')
                {
                    if ((entryInfo->fattrib & AM_HID) || entryInfo->fname[0] == '.')
                        continue;

                    if (entryInfo->fattrib & AM_DIR)
                    {
                        char subPath[256];
                        StringUtil::Copy(subPath, "/_pico/tools/", sizeof(subPath));
                        strlcat(subPath, entryInfo->fname, sizeof(subPath));
                        if (f_opendir(subDir.get(), subPath) == FR_OK)
                        {
                            while (count < MaxTools && f_readdir(subDir.get(), subInfo.get()) == FR_OK && subInfo->fname[0] != '\0')
                            {
                                if (!(subInfo->fattrib & AM_DIR) && isToolNds(subInfo->fname))
                                {
                                    char full[256];
                                    StringUtil::Copy(full, subPath, sizeof(full));
                                    strlcat(full, "/", sizeof(full));
                                    strlcat(full, subInfo->fname, sizeof(full));
                                    toolPaths[count] = full;
                                    pathPtrs[count] = toolPaths[count].GetString();
                                    count++;
                                }
                            }
                            f_closedir(subDir.get());
                        }
                    }
                    else if (isToolNds(entryInfo->fname))
                    {
                        char full[256];
                        StringUtil::Copy(full, "/_pico/tools/", sizeof(full));
                        strlcat(full, entryInfo->fname, sizeof(full));
                        toolPaths[count] = full;
                        pathPtrs[count] = toolPaths[count].GetString();
                        count++;
                    }
                }
                f_closedir(toolsDir.get());
            }

            if (count == 0)
            {
                _toolsEmpty = true;
                _browseMode = prevBrowseMode;
            }
            else
            {
                _toolsEmpty = false;
                _newSdFolder = sdFolderFactory.CreateFromFilePaths(pathPtrs, count);
            }
        }
        else
        {
            auto resolveHomeFolder = [&]()
            {
                auto info = std::make_unique<FILINFO>();
                const char* configuredDefault = _appSettingsService->GetAppSettings().defaultFolder.GetString();
                if (configuredDefault != nullptr && strcmp(configuredDefault, "/") == 0)
                {
                    StringUtil::Copy(_homeFolderPath, "/", sizeof(_homeFolderPath));
                    _homeFolderResolved = true;
                    return;
                }
                const char* candidates[] =
                {
                    configuredDefault,
                    "/roms/nds",
                    "/roms",
                    "/nds",
                    "/ds",
                    "/games",
                    "/jogos"
                };
                for (const char* candidate : candidates)
                {
                    if (candidate == nullptr || candidate[0] == '\0' || strcmp(candidate, "/") == 0)
                        continue;
                    if (f_stat(candidate, info.get()) == FR_OK && (info->fattrib & AM_DIR))
                    {
                        StringUtil::Copy(_homeFolderPath, candidate, sizeof(_homeFolderPath));
                        _homeFolderResolved = true;
                        return;
                    }
                }

                // Auto-scan root for the first non-system folder containing .nds/.dsi/.gba ROMs
                auto rootDir = std::make_unique<DIR>();
                auto subDir = std::make_unique<DIR>();
                auto subInfo = std::make_unique<FILINFO>();
                if (f_opendir(rootDir.get(), "/") == FR_OK)
                {
                    while (f_readdir(rootDir.get(), info.get()) == FR_OK && info->fname[0] != '\0')
                    {
                        if (!(info->fattrib & AM_DIR) || (info->fattrib & AM_HID) || info->fname[0] == '.')
                            continue;
                        const char* name = info->fname;
                        if (!strcasecmp(name, "_pico") || !strcasecmp(name, "_nds") ||
                            !strcasecmp(name, "System Volume Information") || !strcasecmp(name, "$RECYCLE.BIN") ||
                            !strcasecmp(name, "photo") || !strcasecmp(name, "shared1") ||
                            !strcasecmp(name, "shared2") || !strcasecmp(name, "sys") ||
                            !strcasecmp(name, "sha") || !strcasecmp(name, "ticket") ||
                            !strcasecmp(name, "title") || !strcasecmp(name, "import") ||
                            !strcasecmp(name, "tmp") || !strcasecmp(name, "3ds") ||
                            !strcasecmp(name, "luma") || !strcasecmp(name, "gm9") ||
                            !strcasecmp(name, "Nintendo 3DS") || !strcasecmp(name, "DCIM") ||
                            !strcasecmp(name, "cias") || !strcasecmp(name, "boot9strap"))
                            continue;

                        char subPath[256];
                        subPath[0] = '/';
                        StringUtil::Copy(subPath + 1, name, sizeof(subPath) - 1);
                        if (f_opendir(subDir.get(), subPath) == FR_OK)
                        {
                            bool hasRom = false;
                            for (int scanned = 0; scanned < 64; scanned++)
                            {
                                if (f_readdir(subDir.get(), subInfo.get()) != FR_OK || subInfo->fname[0] == '\0')
                                    break;
                                if (subInfo->fattrib & AM_DIR)
                                    continue;
                                const char* dot = strrchr(subInfo->fname, '.');
                                if (dot && (!strcasecmp(dot, ".nds") || !strcasecmp(dot, ".dsi") || !strcasecmp(dot, ".gba")))
                                {
                                    hasRom = true;
                                    break;
                                }
                            }
                            f_closedir(subDir.get());
                            if (hasRom)
                            {
                                f_closedir(rootDir.get());
                                StringUtil::Copy(_homeFolderPath, subPath, sizeof(_homeFolderPath));
                                _homeFolderResolved = true;
                                return;
                            }
                        }
                    }
                    f_closedir(rootDir.get());
                }

                StringUtil::Copy(_homeFolderPath, "/", sizeof(_homeFolderPath));
                _homeFolderResolved = true;
            };

            if (!_homeFolderResolved)
            {
                resolveHomeFolder();
            }

            auto trySelectDefaultFolder = [&]()
            {
                StringUtil::Copy(_navigatePath, _homeFolderPath, sizeof(_navigatePath) / sizeof(_navigatePath[0]));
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
    bool isTool = (_browseMode == RomBrowserBrowseMode::Tools);
    _ioTaskQueue->Enqueue([this, isTool] (const vu8& cancelRequested)
    {
        if (isTool)
        {
            BuildFullPath(_triggerFileInfo, _navigatePath, sizeof(_navigatePath));
            pload_setCheatData(nullptr);
            SetPicoLoaderParams();
        }
        else
        {
            UpdateLastUsedFilepath();
            LoadCheats();
            SetPicoLoaderParams();
        }
        return TaskResult<void>::Completed();
    });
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
    const auto& settings = _appSettingsService->GetAppSettings();
    pload_setExitComboKeys(settings.exitComboKeys);
    pload_setGameLanguage(settings.gameLanguage);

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
