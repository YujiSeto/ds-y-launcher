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

    bool IsDarkAppearance() const { return _romBrowserController->IsDarkAppearance(); }
    void ToggleAppearance() { _romBrowserController->ToggleAppearance(); }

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
        _romBrowserController->SetDefaultFolder(_romBrowserController->GetCurrentFolderPath());
    }

    void ClearDefaultFolder()
    {
        _romBrowserController->SetDefaultFolder("");
    }

    u16 GetExitComboKeys() const { return _romBrowserController->GetExitComboKeys(); }
    void SetExitComboKeys(u16 keys) { _romBrowserController->SetExitComboKeys(keys); }

    u8 GetGameLanguage() const { return _romBrowserController->GetGameLanguage(); }
    void SetGameLanguage(u8 language) { _romBrowserController->SetGameLanguage(language); }

private:
    IRomBrowserController* _romBrowserController;
    RomBrowserDisplaySettings _romBrowserDisplaySettings;
};
