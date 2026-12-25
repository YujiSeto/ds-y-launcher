#pragma once

enum class RomBrowserStateTrigger
{
    None,
    Navigate,
    ChangeDisplayMode,
    ShowGameInfo,
    HideGameInfo,
    FolderLoadDone,
    Launch,
    LaunchPkmnChest,
    PkmnChestFound,
    PkmnChestNotFound,
    HidePkmnChestNotFound,
    ShowDisplaySettings,
    HideDisplaySettings,
    GotoSettingsScreen
};
