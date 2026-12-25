#pragma once
#include "../IRomBrowserController.h"

/// @brief View model for the rom browser app bar
class RomBrowserAppBarViewModel
{
public:
    explicit RomBrowserAppBarViewModel(IRomBrowserController* romBrowserController)
        : _romBrowserController(romBrowserController) { }

    void NavigateUp()
    {
        _romBrowserController->NavigateUp();
    }

    void ShowFavorites()
    {
        _romBrowserController->ShowFavorites();
    }

    void ShowRecents()
    {
        _romBrowserController->ShowRecents();
    }

    void ShowDisplaySettings()
    {
        _romBrowserController->ShowDisplaySettings();
    }

    void LaunchPkmnChest()
    {
        _romBrowserController->LaunchPkmnChest();
    }

    RomBrowserBrowseMode GetBrowseMode() const
    {
        return _romBrowserController->GetBrowseMode();
    }

    constexpr RomBrowserLayout GetRomBrowserLayout() const
    {
        return _romBrowserController->GetRomBrowserDisplaySettings().layout;
    }

private:
    IRomBrowserController* _romBrowserController;
};
