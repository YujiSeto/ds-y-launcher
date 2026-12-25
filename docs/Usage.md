# Using DS Y Launcher

This document outlines the controls, hubs, and configuration options of **DS Y Launcher** (the turbo-charged fork of Pico Launcher).

## Interface & Controls

From the main screen you can browse your SD card, switch to **Favorites** or **Recent Games**, open **PKMN-Chest**, or adjust system and display settings.

- **D-Pad:** Move the selector.
- **A:** Open a folder, or launch a game / homebrew.
- **B:** Go to the parent folder, exit Favorites/Recents, or close a bottom sheet.
- **L and R:** Scroll quickly through long lists.
- **Y (or Long Press on a game):** Open the Game Panel ([Cheats](Cheats.md), Favorite toggle via **R** or Heart icon, and [PKMN-Chest](PkmnChest.md) via **SELECT** or Pokéball icon).
- **App Bar Buttons:**
  - **Back Arrow:** Navigate to parent folder (or return from Favorites/Recents).
  - **Heart (`♥`):** Toggle the **Favorites** hub (`/_pico/favorites.json`).
  - **Clock (`🕒`):** Toggle the **Recent Games** hub (`/_pico/recents.json`).
  - **Pokéball:** Launch **PKMN-Chest** Pokémon save editor.
  - **Gear:** Open the **Settings** sheet.

Touch input is supported throughout the interface.

## DSi Top Status Bar

When enabled (on by default), the top screen displays a classic Nintendo DSi-inspired status bar showing:
- Your DS/DSi/3DS profile username and hardware mode (`DSi` or `DS`), or the active hub name (`Favorites` / `Recent Games`)
- Live RTC date and 24-hour clock
- Real-time hardware battery level (1–4 bars or charging indicator)

## Settings Sheet

Open the **Settings** sheet by selecting the gear icon on the App Bar:
- **Themes (top-right palette icon):** Switch between built-in light and dark themes (`Material Design 3`, `Material Dark`, `DS Dark`, `Raspberry`) or custom themes in `/_pico/themes/`.
- **Layout:** Horizontal Icon Grid, Vertical Icon Grid, Banner List, or Cover Flow.
- **Sorting:** Name Ascending (A–Z) or Name Descending (Z–A).
- **System:**
  - **Boot Splash Screen:** Toggle the minimalist Nintendo DS startup splash on or off.
  - **UI Sound Effects:** Toggle synthesized Nintendo DSi-style UI clicks and chimes on or off.
  - **DSi Top Status Bar:** Toggle the top-screen clock, user profile, and battery status bar on or off.
  - **Screen Brightness (`L` / `R`):** Press **L** or **R** while in the Settings sheet to adjust hardware backlight brightness (5 levels on DSi / 3DS, 4 levels on DS Lite).

## Settings File (`/_pico/settings.json`)

Settings are automatically persisted to `/_pico/settings.json` and can also be edited manually:
- `language` — Display language (`english`).
- `romBrowserLayout` — Layout mode (`HorizontalIconGrid`, `VerticalIconGrid`, `BannerList`, `CoverFlow`).
- `romBrowserSortMode` — Sort order (`NameAscending`, `NameDescending`).
- `theme` — Folder name of the active theme inside `/_pico/themes/` (e.g., `material`, `material_dark`, `ds_dark`, `raspberry`). Any theme with `"darkTheme": true` automatically switches the boot splash screen and fades to dark mode.
- `lastUsedFilePath` — Full path of the most recently launched game or homebrew (automatically updated).
- `defaultFolder` — Optional default startup folder (e.g., `/roms`). When unset and `lastUsedFilePath` is empty, DS Y Launcher automatically opens `/roms`, `/games`, or `/nds` if present.
- `pkmnChestPath` — Path to `pkmn-chest.nds` on the SD card (default: `/_pico/tools/pkmn-chest.nds`). See [PkmnChest.md](PkmnChest.md).
- `showSplash` — Show (`true`) or skip (`false`) the startup boot splash screen (default: `true`).
- `uiSfxEnabled` — Enable (`true`) or mute (`false`) synthesized UI sound effects (default: `true`).
- `showStatusBar` — Show (`true`) or hide (`false`) the DSi top status bar (default: `true`).
- `fileAssociations` — Custom file extension associations; see [FileAssociations.md](FileAssociations.md).
