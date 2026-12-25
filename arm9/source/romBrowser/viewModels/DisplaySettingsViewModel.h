#pragma once
#include "../IRomBrowserController.h"
#include "services/settings/RomBrowserDisplaySettings.h"

/// @brief View model for the settings bottom sheet.
class DisplaySettingsViewModel
{
public:
    explicit DisplaySettingsViewModel(IRomBrowserController* romBrowserController)
        : _romBrowserController(romBrowserController)
        , _romBrowserDisplaySettings(_romBrowserController->GetRomBrowserDisplaySettings()) { }

    constexpr RomBrowserLayout GetRomBrowserDisplayMode() const
    {
        return _romBrowserDisplaySettings.layout;
    }

    void SetRomBrowserDisplayMode(RomBrowserLayout romBrowserDisplayMode)
    {
        if (_romBrowserDisplaySettings.layout != romBrowserDisplayMode)
        {
            _romBrowserDisplaySettings.layout = romBrowserDisplayMode;
            _romBrowserController->SetRomBrowserDisplaySettings(_romBrowserDisplaySettings);
        }
    }

    constexpr RomBrowserSortMode GetRomBrowserSortMode() const
    {
        return _romBrowserDisplaySettings.sortMode;
    }

    void SetRomBrowserSortMode(RomBrowserSortMode romBrowserSortMode)
    {
        if (_romBrowserDisplaySettings.sortMode != romBrowserSortMode)
        {
            _romBrowserDisplaySettings.sortMode = romBrowserSortMode;
            _romBrowserController->SetRomBrowserDisplaySettings(_romBrowserDisplaySettings);
        }
    }

    void Close()
    {
        _romBrowserController->HideDisplaySettings();
    }

    void GotoSettingsScreen()
    {
        _romBrowserController->GotoSettingsScreen();
    }

    const char* GetThemeName() const { return _romBrowserController->GetActiveThemeName(); }

    bool GetShowSplash() const { return _romBrowserController->GetShowSplash(); }
    void ToggleShowSplash() { _romBrowserController->SetShowSplash(!GetShowSplash()); }

    bool GetUiSfxEnabled() const { return _romBrowserController->GetUiSfxEnabled(); }
    void ToggleUiSfxEnabled() { _romBrowserController->SetUiSfxEnabled(!GetUiSfxEnabled()); }

    bool GetShowStatusBar() const { return _romBrowserController->GetShowStatusBar(); }
    void ToggleShowStatusBar() { _romBrowserController->SetShowStatusBar(!GetShowStatusBar()); }

    const char* GetCurrentFolderPath() const { return _romBrowserController->GetCurrentFolderPath(); }
    const char* GetDefaultFolder() const { return _romBrowserController->GetDefaultFolder(); }

    void SetCurrentFolderAsDefault()
    {
        const char* current = _romBrowserController->GetCurrentFolderPath();
        _romBrowserController->SetDefaultFolder(current);
    }

    void ClearDefaultFolder()
    {
        _romBrowserController->SetDefaultFolder("");
    }

    void LaunchCoverDownloader()
    {
        _romBrowserController->LaunchCoverDownloader();
    }

    void LaunchPkmnChest()
    {
        _romBrowserController->LaunchPkmnChest();
    }

private:
    IRomBrowserController* _romBrowserController;
    RomBrowserDisplaySettings _romBrowserDisplaySettings;
};
