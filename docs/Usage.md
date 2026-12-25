# Using DS Y Launcher

This document outlines the controls, hubs, and configuration options of **DS Y Launcher** (the turbo-charged fork of Pico Launcher).

## Interface & Controls

From the main screen you can browse your SD card, switch to **Favorites** or **Recent Games**, open **PKMN-Chest**, or adjust system and display settings.

- **D-Pad:** Move the selector.
- **A:** Open a folder, or launch a game / homebrew.
- **B:** Go to the parent folder, exit Favorites/Recents, or close a bottom sheet.
- **L and R:** Scroll quickly through long lists.
- **Y (or Long Press with Touch on a game):** Open the Game Panel in the browser ([Cheats](Cheats.md), Favorite toggle via **R** or Heart icon, and [PKMN-Chest](PkmnChest.md) via **SELECT** or Pokéball icon).
- **START:** Open or close the **Settings** menu from anywhere in the browser.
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

## Settings Menu

Open **Settings** by pressing **`START`** or tapping the gear icon on the App Bar. Use **D-Pad Up/Down** (or swipe vertically / tap the top-right page counter) to scroll through all 10 labeled options, and press **`A`**, **`Left`/`Right`**, or tap any row directly:

- **Layout:** Cycle between Horizontal Icon Grid, Vertical Icon Grid, Banner List, and Cover Flow.
- **Sorting:** Switch between Name (`A - Z`) and Name (`Z - A`).
- **Theme:** Open the full-screen Theme Selector (`material`, `material_dark`, `ds_dark`, `raspberry`, or custom themes).
- **Boot Splash:** Toggle the minimalist Nintendo DS startup splash on or off.
- **UI Sound FX:** Toggle synthesized Nintendo DSi-style UI clicks and chimes on or off.
- **Top Status Bar:** Toggle the top-screen username, clock, and battery status bar on or off.
- **Brightness:** Adjust hardware backlight brightness via DSi MCU (`0x41`, 5 levels) / DS PMIC (4 levels) using `Left`/`Right`, `L`/`R`, or tap. *(On Nintendo 3DS / New 3DS LL, the guaranteed native shortcut is **HOME** → hold **START** + **D-Pad Up / Down**.)*
- **Startup Folder:** Pin the currently browsed folder as your default boot folder (press `X` or tap again to reset to `Auto`).
- **Download Covers:** Launch `TwilightBoxart-DS-DSi.nds` to download all game covers over Wi-Fi straight into `/_pico/covers/user/`.
- **PKMN-Chest:** Launch `pkmn-chest.nds` directly from Settings.

> [!NOTE]
> **Returning to DSpico from a running DS game:** Pico Loader does not yet support in-game soft reset (`Return to loader`) in retail DS games. On a **3DS / New 3DS LL**, press the **HOME** button to exit DS mode and reopen DSpico.

## Settings File (`/_pico/settings.json`)

Settings are automatically persisted to `/_pico/settings.json` and can also be edited manually:
- `language` — Display language (`english`).
- `romBrowserLayout` — Layout mode (`HorizontalIconGrid`, `VerticalIconGrid`, `BannerList`, `CoverFlow`).
- `romBrowserSortMode` — Sort order (`NameAscending`, `NameDescending`).
- `theme` — Folder name of the active theme inside `/_pico/themes/` (e.g., `material`, `material_dark`, `ds_dark`, `raspberry`). Any theme with `"darkTheme": true` automatically switches the boot splash screen and fades to dark mode.
- `lastUsedFilePath` — Full path of the most recently launched game or homebrew (automatically updated).
- `defaultFolder` — Optional default startup folder (e.g., `/roms`). When unset (`Auto`), DS Y Launcher automatically opens `/roms/nds`, `/roms`, `/nds`, `/ds`, `/games`, `/jogos`, or scans root for the first non-system folder containing `.nds`/`.dsi`/`.gba` ROMs.
- `pkmnChestPath` — Path to `pkmn-chest.nds` on the SD card (default: `/_pico/tools/pkmn-chest.nds`). See [PkmnChest.md](PkmnChest.md).
- `coverDownloaderPath` — Path to `TwilightBoxart-DS-DSi.nds` on the SD card (default: `/_pico/tools/TwilightBoxart.nds`).
- `showSplash` — Show (`true`) or skip (`false`) the startup boot splash screen (default: `true`).
- `uiSfxEnabled` — Enable (`true`) or mute (`false`) synthesized UI sound effects (default: `true`).
- `showStatusBar` — Show (`true`) or hide (`false`) the DSi top status bar (default: `true`).
- `fileAssociations` — Custom file extension associations; see [FileAssociations.md](FileAssociations.md).
