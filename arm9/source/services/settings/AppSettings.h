#pragma once
#include <memory>
#include "core/String.h"
#include "RomBrowserDisplaySettings.h"
#include "FileAssociation.h"

class AppSettings
{
public:
    String<char, 16> language = "english";
    String<char, 64> theme = "ds_dark";
    String<char, 256> lastUsedFilePath = "";
    String<char, 256> defaultFolder = "";
    String<char, 256> pkmnChestPath = "/_pico/tools/pkmn-chest.nds";
    String<char, 256> coverDownloaderPath = "/_pico/tools/TwilightBoxart.nds";
    bool showSplash = true;
    bool uiSfxEnabled = true;
    bool showStatusBar = true;
    u16 exitComboKeys = 0x0314;
    u8 gameLanguage = 0xFF;
    RomBrowserDisplaySettings romBrowserDisplaySettings;

    std::unique_ptr<FileAssociation[]> fileAssociations;
    u32 numberOfFileAssociations = 0;
};