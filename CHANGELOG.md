# Changelog

## [v2.1.0] - Minimalist DS Dark / DS Light OS & Pico Loader Enhanced Integration

### Added
- **One-Tap Minimalist `Dark / Light` Appearance Toggle (`Settings → Appearance`):** Added a matching monochrome **`DS Light`** twin theme alongside **`DS Dark`** (both built directly into the ROM as well as in `/_pico/themes/`). Switch instantly between Dark and Light mode right from Settings without leaving the launcher, replaying the splash screen, or ever swapping `_picoboot.nds`.
- **Pico Loader Enhanced Integration (`API v4` & `PLE1`):**
  - **`In-Game Exit` Setting:** Choose your return-to-launcher button combo (`L+R+Right+SEL`, `L+R+Down+SEL`, `L+R+Up+SEL`, `L+R+Left+SEL`, `L+R+Down+STA`, `L+R+Right+STA`) directly in Settings when using [Pico Loader Enhanced](https://github.com/rasalopa/pico-loader/releases).
  - **`Game Language` Setting:** Force the language DS games boot in (`Auto`, `English`, `Spanish`, `French`, `German`, `Italian`, `Japanese`)—especially useful on Japanese New 3DS LL consoles.
- **Active App Bar Tab Highlighting:** The active hub icon (**Favorites**, **Recents**, or **Tools**) now highlights in the accent color so you always see which view is active.

### Changed
- **Minimalist Visual Refresh:** Bundled `_pico/themes/` now keeps only the clean monochrome **`DS Dark`** (default) and **`DS Light`** pair; Settings hides `< >` arrows on unselected rows for a calmer, modern look; and releases ship a **single unified `LAUNCHER.nds`** (no more separate light/dark ROM confusion).

## [v2.0.5] - Cleaner Settings & Top Status Bar Polish

### Changed
- **Removed Software Brightness Option & `L`/`R` Shortcuts:** Removed the `Brightness` row and `L`/`R` brightness shortcuts from Settings (along with unused ARM7 backlight polling), leaving 7 clean, reliable settings (`Layout`, `Sorting`, `Theme`, `Boot Splash`, `UI Sound FX`, `Top Status Bar`, `Startup Folder`).
- **Cleaner Top Status Bar:** Removed the technical `| DSi` / `| DS` mode suffix next to the console nickname so the top bar displays only your username, clock, and battery cleanly.

## [v2.0.4] - Games Folder Lock & Clean SD Root Filtering

### Fixed
- **Stay Inside Games Folder on Back (`B` / Back Arrow):** Pressing `B` or tapping the Back arrow now treats your games folder (e.g. `/roms` or your configured `defaultFolder`) as the library root, allowing subfolder navigation inside it without accidentally backing out into the SD card root (`photo`, `shared2`, `sys`, `sha`, `_picoboot.nds`).
- **Hide EmuNAND & Launcher System Entries:** Added `_picoboot.nds` and DSi EmuNAND / 3DS CFW system folders (`photo`, `shared1`, `shared2`, `sys`, `sha`, `ticket`, `title`, `import`, `tmp`, `3ds`, `luma`, `gm9`, `Nintendo 3DS`, `boot9strap`) to the browser's hidden system list.
- **Clean FatFs Drive Prefix Handling:** Stripped FatFs drive prefixes (`fat:`, `sd:`) when comparing folder paths and saving/displaying `Startup Folder`.

## [v2.0.3] - Dynamic Tools Hub (`/_pico/tools/`) & Streamlined UI

### Added
- **Dynamic Tools Hub on the App Bar:** Replaced the hardcoded Pokéball button with a clean **Tools** wrench button (`/_pico/tools/`). Any `.nds` / `.dsi` utility placed inside `/_pico/tools/` (such as `pkmn-chest.nds`, `TwilightBoxart.nds`, `GodMode9i.nds`, etc.) appears automatically with its real icon, title, and banner, launches cleanly without applying cheats or overwriting `lastUsedFilePath`/`Recents`, and displays a clean prompt if `/_pico/tools/` is empty.

### Changed
- **Cleaner Game Panel (`Y`) & Settings Menu:** Removed the redundant PKMN-Chest button and `SELECT` shortcut from the per-game `Y` panel (which now focuses purely on that game's **Cheats** and **Favorite** toggle) and removed duplicate tool launchers from Settings (now 8 focused, labeled settings).

## [v2.0.2] - DSi Cache Fix, Redesigned Settings UI & Wi-Fi Cover Downloader

### Fixed
- **DSi / New 3DS LL Shared Memory Cache Bug:** Updated `common/sharedMemory.h` to use `memUncached()` on ARM9 (`0x0CFFFFxx` in DSi mode, `0x02FFFFxx` in DS mode) for all ARM7↔ARM9 shared registers (`SHARED_KEY_XY`, touch coordinates, real-time battery, and backlight brightness). Previously, ARM9 write-back D-cache in DSi mode could trap backlight requests and stall `X`/`Y` button and battery updates.
- **Smart Startup Folder Auto-Detection:** Improved boot navigation to check `defaultFolder`, `/roms/nds`, `/roms`, `/nds`, `/ds`, `/games`, and `/jogos`, and automatically scan the SD root for the first non-system folder containing `.nds`/`.dsi`/`.gba` ROMs (while never trapping `B` / `..` navigation back to root `/`).

### Added
- **Redesigned Settings Menu (Clear List Layout):** Replaced the cryptic unlabeled icon grid with a clean, scrollable Material/DSi list menu showing explicit setting names, live values (`< Horiz. Grid >`, `ON`/`OFF`, `< 3 / 5 >`, active theme, startup folder), direct touch tapping, vertical swipe scrolling, header page switching, and contextual bottom hints.
- **Built-In Wi-Fi Cover Downloader Integration (`TwilightBoxart`):** Launch **[TwilightBoxart-DS-DSi.nds](https://github.com/KirovAir/TwilightBoxart/releases)** directly from **Settings → Download Covers (Wi-Fi)** to automatically download 128×96 8-bit BMP covers over WPA2 Wi-Fi straight into `/_pico/covers/user/` (with multi-path auto-detection and a clean missing-file prompt).
- **Startup Folder Setting (`Settings → Startup Folder`):** Pin the currently browsed folder as your default boot folder with one tap (or reset to `Auto` with `X`).
- **`START` Quick Settings Shortcut:** Press **`START`** anywhere in the ROM browser to open or close Settings immediately.

## [v2.0.1] - Hardware Fixes & DSi Polish

### Fixed
- **Real Battery Level on DSi & New 3DS LL:** Fixed ARM7 battery telemetry to read `MCU_REG_POWER_INFO` (`0x20`) instead of `MCU_REG_BATT_INFO` (`0x02`), which previously caused the battery icon to always show 1 bar.
- **PKMN-Chest Missing Dialog Lockup:** Fixed `PkmnChestNotFoundBottomSheetView` focusing itself (`parent == nullptr`), which caused `FocusManager` to ignore `A`/`B`/`Y` input; it now focuses its child label and also closes cleanly when tapped anywhere on the sheet.

### Added
- **Auto-Open into ROMs Folder & Clean System Folder Hiding:** Automatically boots into `defaultFolder` (or `/roms`, `/games`, `/nds` if found) when `lastUsedFilePath` is empty/missing, and hides `_pico`, `_nds`, `System Volume Information`, and `$RECYCLE.BIN` from the browser.
- **On-Screen Hardware Backlight Brightness Control:** Press `L` or `R` inside the Settings sheet to adjust real screen brightness via DSi MCU (`0x41`) / DS PMIC.

## [v2.0.0] - DS Y Launcher (Nintendo DSi / DS OS Edition)

Initial turbo-charged **DS Y Launcher** release forked from LNH Team's Pico Launcher.

### Added
- **Nintendo DSi-Style Top Status Bar (`DsiStatusBarView`):** Displays real DS/DSi/3DS console username (`PersonalData`), hardware mode badge (`DSi` / `DS`), live RTC date & 24-hour clock, and real-time ARM7 hardware battery status (1–4 bars + charging indicator via DSi MCU / DS PMIC).
- **Favorites & Recent Games Hubs:** Persistent cross-folder Favorites (`/_pico/favorites.json`, up to 32 titles) and MRU Recent Games (`/_pico/recents.json`, up to 16 titles) directly from the App Bar, plus Favorite toggle (`R` or Heart button) inside the `Y` Game Panel.
- **Hardware UI Sound Effects (`UiSfx`):** Synthesized Nintendo DSi-inspired cursor clicks, confirm chimes, back tones, and launch arpeggios played via ARM7 PCM channel 2 without interfering with `.bcstm` background music.
- **On-Screen System Settings:** Toggle **Boot Splash Screen**, **UI Sound Effects**, and **DSi Top Status Bar** directly inside the Settings bottom sheet with live focus hints.
- **Dynamic Dark Mode & Bundled Dark Themes:** Added `Material Dark` (`/_pico/themes/material_dark`) and monochrome `DS Dark` (`/_pico/themes/ds_dark`) with 4bpp theme selector icons; active dark themes automatically switch the boot splash screen and screen fade transitions to dark mode.
- **Built-In PKMN-Chest Integration:** Launch [PKMN-Chest](https://github.com/Universal-Team/pkmn-chest) from the App Bar Pokéball button or the `Y` Game Panel (Pokéball icon or `SELECT`), with multi-path auto-detection, configurable `pkmnChestPath`, and a clean missing-file prompt.
- **Minimalist Nintendo DS Icons & Splash:** New classic dual-screen minimalist icons (`icon.bmp` and `icon_dark.bmp`, selectable at build time via `DARK_ICON=1`) and opaque classic DS-inspired boot splash (`DS Y LAUNCHER`).
- **Complete English Documentation:** Rewritten `README.md`, `docs/Usage.md`, `docs/PkmnChest.md`, and `docs/Custom3DSIcon.md` (DSpico Hybrid firmware guide for modded 3DS / New 3DS LL).

### Included from Upstream Unreleased
- Support for custom BMP icons for games and folders - by @tasken
- Support for custom NDS banners (custom titles, subtitles and animated icons) for games and folders - by @tasken
- Theme selector
- Support for custom folder covers via a cover.bmp file placed inside the folder - by @tasken
- Top screen cover visibility clamping, DSi banner fallback, and game-code cover lookup fixes

## [v1.3.0] - 18 Apr 2026

### Added
- Ability to set the position of the top screen cover image in custom themes
- Support for fast scrolling with the L and R buttons in coverflow display mode
- Support for touch input

### Fixed
- Use after free bug with the texture load request in Label3DView. This occurred for example when spamming B in banner list mode.

## [v1.2.0] - 29 Mar 2026

### Added
- Support for cheats with Pico Loader API v3
- Hide files/dirs with hidden attribute, or with a name starting with a period
- New customization options for custom themes
    - Position of elements on the top screen
    - Text colors
    - Blend colors

### Changed
- File name on the top screen now uses marquee when too long

### Fixed
- Improve error handling for banners to better detect if a rom has a valid banner

## [v1.1.0] - 11 Jan 2026

### Added
- Support for Pico Loader API v2. This makes it possible to return to Pico Launcher from supported homebrew applications.

## [v1.0.0] - 25 Nov 2025
- Initial release