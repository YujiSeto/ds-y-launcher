#pragma once
#include <memory>
#include "ThemeInfo.h"

class ThemeInfoFactory
{
public:
    std::unique_ptr<ThemeInfo> CreateFromThemeFolder(const TCHAR* folderName) const;

    std::unique_ptr<ThemeInfo> CreateFallbackTheme() const
    {
        return std::make_unique<ThemeInfo>("ds_dark", ThemeType::Material, "DS Dark",
            "Minimalist Nintendo DS dark theme.", "YujiSeto", Rgb<8, 8, 8>(185, 190, 200), true);
    }

    std::unique_ptr<ThemeInfo> CreateLightTheme() const
    {
        return std::make_unique<ThemeInfo>("ds_light", ThemeType::Material, "DS Light",
            "Minimalist Nintendo DS light theme.", "YujiSeto", Rgb<8, 8, 8>(185, 190, 200), false);
    }
};
