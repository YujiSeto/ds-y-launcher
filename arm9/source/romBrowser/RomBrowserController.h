#pragma once
#include <memory>
#include "core/SharedPtr.h"
#include "SdFolder.h"
#include "viewModels/RomBrowserViewModel.h"
#include "RomBrowserStateMachine.h"
#include "core/task/TaskQueue.h"
#include "IRomBrowserController.h"
#include "CoverRepository.h"
#include "IconRepository.h"
#include "BannerRepository.h"
#include "FileType/ExtensionFileTypeProvider.h"
#include "services/settings/IAppSettingsService.h"
#include "services/library/GameLibraryService.h"
#include "cheats/ICheatRepository.h"

class RomBrowserController : public IRomBrowserController
{
public:
    RomBrowserController(IAppSettingsService* appSettingsService,
        TaskQueueBase* ioTaskQueue, TaskQueueBase* bgTaskQueue);

    void NavigateUp() override;
    void NavigateToPath(const TCHAR* name) override;
    void ShowFavorites() override;
    void ShowRecents() override;
    void ShowTools() override;
    RomBrowserBrowseMode GetBrowseMode() const override { return _browseMode; }
    void LaunchFile(const FileInfo& fileInfo) override;
    void HidePkmnChestNotFound() override;
    void ShowGameInfo(const FileInfo& fileInfo) override;
    void HideGameInfo() override;
    void ShowDisplaySettings() override;
    void HideDisplaySettings() override;
    void GotoSettingsScreen() override;

    const char* GetActiveThemeName() const override
    {
        return _appSettingsService->GetAppSettings().theme.GetString();
    }

    bool IsDarkAppearance() const override;
    void ToggleAppearance() override;

    const char* GetCurrentFolderPath() const override
    {
        return _lastFolderPath;
    }

    const char* GetDefaultFolder() const override
    {
        return _appSettingsService->GetAppSettings().defaultFolder.GetString();
    }

    void SetDefaultFolder(const char* path) override;

    u16 GetExitComboKeys() const override { return _appSettingsService->GetAppSettings().exitComboKeys; }
    void SetExitComboKeys(u16 keys) override;

    u8 GetGameLanguage() const override { return _appSettingsService->GetAppSettings().gameLanguage; }
    void SetGameLanguage(u8 language) override;

    bool IsTriggerFileFavorite() const override { return _triggerIsFavorite; }
    void ToggleTriggerFileFavorite() override;

    bool GetShowSplash() const override { return _appSettingsService->GetAppSettings().showSplash; }
    void SetShowSplash(bool showSplash) override;

    bool GetUiSfxEnabled() const override { return _appSettingsService->GetAppSettings().uiSfxEnabled; }
    void SetUiSfxEnabled(bool enabled) override;

    bool GetShowStatusBar() const override { return _appSettingsService->GetAppSettings().showStatusBar; }
    void SetShowStatusBar(bool showStatusBar) override;

    void Update() override;

    const SdFolder& GetSdFolder() const override { return *_sdFolder; }

    const RomBrowserStateMachine& GetStateMachine() const override { return _stateMachine; }

    const SharedPtr<RomBrowserViewModel>& GetRomBrowserViewModel() override { return _romBrowserViewModel; }

    TaskQueueBase* GetIoTaskQueue() const override { return _ioTaskQueue; }
    TaskQueueBase* GetBgTaskQueue() const override { return _bgTaskQueue; }
    const ICoverRepository& GetCoverRepository() const override { return *_coverRepository; }
    const IIconRepository& GetIconRepository() const override { return *_iconRepository; }
    const IBannerRepository& GetBannerRepository() const override { return *_bannerRepository; }
    const ICheatRepository& GetCheatRepository() const override { return *_cheatRepository; }

    void SetRomBrowserDisplaySettings(const RomBrowserDisplaySettings& romBrowserDisplaySettings) override;

    const RomBrowserDisplaySettings& GetRomBrowserDisplaySettings() const override
    {
        return _appSettingsService->GetAppSettings().romBrowserDisplaySettings;
    }

    virtual const FileInfo& GetTriggerFileInfo() const override { return _triggerFileInfo; }

private:
    IAppSettingsService* _appSettingsService;
    TaskQueueBase* _ioTaskQueue;
    TaskQueueBase* _bgTaskQueue;

    std::unique_ptr<SdFolder> _sdFolder;
    SharedPtr<RomBrowserViewModel> _romBrowserViewModel;
    std::unique_ptr<SdFolder> _newSdFolder;
    RomBrowserStateMachine _stateMachine;
    TCHAR _navigatePath[256];
    TCHAR _lastFolderPath[256] = "/";
    TCHAR _homeFolderPath[256] = "/";
    bool _homeFolderResolved = false;
    TCHAR _triggerFullPath[256] = { 0 };
    TCHAR* _navigateFileName;
    FileInfo _triggerFileInfo;
    RomBrowserBrowseMode _browseMode = RomBrowserBrowseMode::Folder;
    RomBrowserBrowseMode _pendingBrowseMode = RomBrowserBrowseMode::Folder;
    bool _triggerIsFavorite = false;
    bool _favoritesRefreshPending = false;
    bool _refreshFavoritesOnBrowser = false;
    QueueTask<void> _navigateTask;
    bool _toolsEmpty = false;
    bool _saveSettingsPending = false;
    GameLibraryService _gameLibraryService;
    std::unique_ptr<CoverRepository> _coverRepository;
    std::unique_ptr<IconRepository> _iconRepository;
    std::unique_ptr<BannerRepository> _bannerRepository;
    ExtensionFileTypeProvider _fileTypeProvider;
    std::unique_ptr<ICheatRepository> _cheatRepository;

    void HandleTrigger();
    void HandleNavigateTrigger();
    void HandleFolderLoadDoneTrigger();
    void HandleLaunchTrigger();
    void HandleChangeDisplayModeTrigger();
    void HandleGotoSettingsScreenTrigger();
    void UpdateLastUsedFilepath();
    void BuildFullPath(const FileInfo& fileInfo, char* dst, u32 dstSize) const;
    void SetPicoLoaderParams() const;
    void LoadCheats() const;
};
