# Using DS Y Launcher

This document outlines the controls, hubs, and configuration options of **DS Y Launcher** (the turbo-charged fork of Pico Launcher).

## Interface & Controls

From the main screen you can browse your SD card, switch to **Favorites**, **Recent Games**, or **Tools**, and adjust system and display settings.

- **D-Pad:** Move the selector.
- **A:** Open a folder, or launch a game / homebrew.
- **B:** Go to the parent folder, exit Favorites/Recents/Tools, or close a bottom sheet.
- **L and R:** Scroll quickly through long lists.
- **X:** Add or remove the highlighted game from **Favorites** (a rose-red `♥` badge appears in the top-right corner of the top-screen game card).
- **Y (or Long Press with Touch on a DS game):** Open the [Cheats](Cheats.md) panel (`/_pico/usrcheat.dat`).
- **START:** Open or close the **Settings** menu from anywhere in the browser.
- **App Bar Buttons:**
  - **Back Arrow:** Navigate to parent folder (or return from Favorites/Recents/Tools).
  - **Heart (`♥`):** Toggle the **Favorites** hub (`/_pico/favorites.json`).
  - **Clock (`🕒`):** Toggle the **Recent Games** hub (`/_pico/recents.json`).
  - **Wrench:** Toggle the **Tools** hub (lists all `.nds` utilities installed in `/_pico/tools/`, such as `pkmn-chest.nds` and `TwilightBoxart-DS-DSi.nds`).
  - **Gear:** Open the **Settings** menu.

Touch input is supported throughout the interface.

## DSi Top Status Bar

When enabled (on by default), the top screen displays a classic Nintendo DSi-inspired status bar showing:
- Your DS/DSi/3DS profile username, or the active hub name (`Favorites` / `Recent Games` / `Tools`)
- Live RTC date and 24-hour clock
- Real-time hardware battery level (1–4 bars or charging indicator)

## Settings Menu

Open **Settings** by pressing **`START`** or tapping the gear icon on the App Bar. Use **D-Pad Up/Down** (or swipe vertically / tap the top-right page indicator) to move through all 9 minimalist options, and press **`A`**, **`Left`/`Right`**, or tap any row directly:

- **Appearance:** Switch instantly between minimalist **`Dark`** (`DS Dark`) and **`Light`** (`DS Light`) mode (both built directly into `_picoboot.nds`—no need for `_pico/themes/`).
- **Layout:** Cycle between Horizontal Icon Grid, Vertical Icon Grid, Banner List, and Cover Flow.
- **Sorting:** Switch between Name (`A - Z`) and Name (`Z - A`).
- **Status Bar:** Toggle the top-screen profile name, clock, and battery bar on or off.
- **Boot Splash:** Toggle the minimalist Nintendo DS startup splash on or off.
- **UI Sound:** Toggle synthesized menu sound effects on or off.
- **Games Folder:** Pin the currently browsed folder as your library root (press `X` or tap again to reset to `Auto`).
- **In-Game Exit:** Pick your return-to-launcher hotkey (`L+R+Right+SEL`, `L+R+Down+SEL`, `L+R+Up+SEL`, `L+R+Left+SEL`, `L+R+Down+STA`, `L+R+Right+STA`) when using [Pico Loader Enhanced](https://github.com/rasalopa/pico-loader/releases).
- **Game Lang:** Force DS game language (`Auto`, `English`, `Spanish`, `French`, `German`, `Italian`, `Japanese`) when using Pico Loader Enhanced.

> [!NOTE]
> **Returning to DSpico from a running DS game:** With [Pico Loader Enhanced](https://github.com/rasalopa/pico-loader/releases), hold your **In-Game Exit** combo (~1 second) in standard DS games to return directly to DS Y Launcher. For DSi-Enhanced games running in DSi mode or homebrew apps on a **3DS / New 3DS LL**, press the **HOME** button to exit DS mode and reopen DSpico.

## Settings File (`/_pico/settings.json`)

Settings are automatically persisted to `/_pico/settings.json` and can also be edited manually:
- `language` — Display language (`english`).
- `romBrowserLayout` — Layout mode (`HorizontalIconGrid`, `VerticalIconGrid`, `BannerList`, `CoverFlow`).
- `romBrowserSortMode` — Sort order (`NameAscending`, `NameDescending`).
- `theme` — Active theme (`ds_dark` or `ds_light` built-in, or any custom theme folder in `/_pico/themes/`).
- `lastUsedFilePath` — Full path of the most recently launched game (automatically updated).
- `defaultFolder` — Optional pinned games folder (e.g., `/roms`). When unset (`Auto`), DS Y Launcher automatically detects your ROM folder and locks Back navigation cleanly inside it.
- `showSplash` — Show (`true`) or skip (`false`) the startup boot splash screen (default: `true`).
- `uiSfxEnabled` — Enable (`true`) or mute (`false`) synthesized UI sound effects (default: `true`).
- `showStatusBar` — Show (`true`) or hide (`false`) the top status bar (default: `true`).
- `exitComboKeys` — Bitmask for Pico Loader Enhanced in-game exit combo (default: `788` / `0x0314` = `L+R+Right+SELECT`).
- `gameLanguage` — Pico Loader Enhanced game language code (`255` = Auto, `0` = JP, `1` = EN, `2` = FR, `3` = DE, `4` = IT, `5` = ES).
- `fileAssociations` — Custom file extension associations; see [FileAssociations.md](FileAssociations.md).
