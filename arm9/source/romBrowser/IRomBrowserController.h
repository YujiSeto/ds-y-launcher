#pragma once
#include "core/SharedPtr.h"
#include "services/settings/AppSettings.h"

class SdFolder;
class RomBrowserStateMachine;
class RomBrowserViewModel;
class FileInfo;
class TaskQueueBase;
class ICoverRepository;
class IIconRepository;
class IBannerRepository;
class ICheatRepository;

enum class RomBrowserBrowseMode
{
    Folder,
    Favorites,
    Recents,
    Tools
};

class IRomBrowserController
{
public:
    virtual ~IRomBrowserController() = 0;

    virtual void NavigateUp() = 0;
    virtual void NavigateToPath(const TCHAR* name) = 0;
    virtual void ShowFavorites() = 0;
    virtual void ShowRecents() = 0;
    virtual void ShowTools() = 0;
    virtual RomBrowserBrowseMode GetBrowseMode() const = 0;
    virtual void LaunchFile(const FileInfo& fileInfo) = 0;
    virtual void HidePkmnChestNotFound() = 0;
    virtual void ShowGameInfo(const FileInfo& fileInfo) = 0;
    virtual void HideGameInfo() = 0;
    virtual void ShowDisplaySettings() = 0;
    virtual void HideDisplaySettings() = 0;
    virtual void GotoSettingsScreen() = 0;

    virtual const char* GetActiveThemeName() const = 0;
    virtual bool IsDarkAppearance() const = 0;
    virtual void ToggleAppearance() = 0;
    virtual const char* GetCurrentFolderPath() const = 0;
    virtual const char* GetDefaultFolder() const = 0;
    virtual void SetDefaultFolder(const char* path) = 0;
    virtual u16 GetExitComboKeys() const = 0;
    virtual void SetExitComboKeys(u16 keys) = 0;
    virtual u8 GetGameLanguage() const = 0;
    virtual void SetGameLanguage(u8 language) = 0;
    virtual bool IsFileFavorite(const FileInfo& fileInfo) const = 0;
    virtual void ToggleFavorite(const FileInfo& fileInfo) = 0;
    virtual u32 GetFavoritesVersion() const = 0;
    virtual bool GetShowSplash() const = 0;
    virtual void SetShowSplash(bool showSplash) = 0;
    virtual bool GetUiSfxEnabled() const = 0;
    virtual void SetUiSfxEnabled(bool enabled) = 0;
    virtual bool GetShowStatusBar() const = 0;
    virtual void SetShowStatusBar(bool showStatusBar) = 0;

    virtual void Update() = 0;

    virtual const SdFolder& GetSdFolder() const = 0;

    virtual const RomBrowserStateMachine& GetStateMachine() const = 0;

    virtual const SharedPtr<RomBrowserViewModel>& GetRomBrowserViewModel() = 0;

    virtual TaskQueueBase* GetIoTaskQueue() const = 0;
    virtual TaskQueueBase* GetBgTaskQueue() const = 0;
    virtual const ICoverRepository& GetCoverRepository() const = 0;
    virtual const IIconRepository& GetIconRepository() const = 0;
    virtual const IBannerRepository& GetBannerRepository() const = 0;
    virtual const ICheatRepository& GetCheatRepository() const = 0;

    virtual const RomBrowserDisplaySettings& GetRomBrowserDisplaySettings() const = 0;

    virtual void SetRomBrowserDisplaySettings(
        const RomBrowserDisplaySettings& romBrowserDisplaySettings) = 0;

    virtual const FileInfo& GetTriggerFileInfo() const = 0;
};

inline IRomBrowserController::~IRomBrowserController() { }
