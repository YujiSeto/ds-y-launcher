# DS Y Launcher

**DS Y Launcher** is a **turbo-charged fork** of [Pico Launcher](https://github.com/LNH-team/pico-launcher) by the **LNH Team**, built as a fast, modern, native-feeling **Nintendo DSi / DS OS** front-end for [Pico Loader](https://github.com/LNH-team/pico-loader) and the **DSpico** flashcart (on Nintendo DS, DS Lite, DSi, and 3DS / New 3DS LL).

It keeps Pico Launcher's instant boot times, 60 fps fluidity, and Material Design 3 engine, while supercharging it with classic **Nintendo DSi OS** features, dynamic dark mode, Favorites & Recent Games hubs, synthesized UI sound effects, on-screen system settings, and built-in **PKMN-Chest** Pokémon save editor integration.

---

## What's New in DS Y Launcher (Turbo-Charged Over Pico Launcher)

### Native Nintendo DSi / DS OS Experience
- **DSi-Style Top Status Bar:** Displays your real Nintendo DS/DSi/3DS console username (from `PersonalData`), live RTC date & 24-hour clock, and real-time hardware battery level (1–4 bars + charging indicator read directly from the DSi MCU / DS PMIC on ARM7).
- **Favorites & Recent Games Hubs:** Pin up to 32 favorite games across any subfolder (`/_pico/favorites.json`) and automatically track your last 16 played titles in most-recently-used order (`/_pico/recents.json`), accessible right from the App Bar (`♥` and `🕒` buttons) with full cover art, animated DSi icons, and cheat support.
- **Hardware UI Sound Effects (SFX):** Subtle Nintendo DSi-inspired cursor clicks, confirm chimes, back swooshes, and launch arpeggios synthesized on ARM9 and played over dedicated ARM7 PCM hardware channel 2 without interfering with `.bcstm` background music.
- **Minimalist Settings Menu (`START` or Gear):** Clean, labeled scrollable Settings sheet (9 options across 2 neat pages) to toggle **Appearance (`Dark / Light`)**, **Layout**, **Sorting**, **Status Bar**, **Boot Splash**, **UI Sound**, **Games Folder**, **In-Game Exit** combo, and **Game Language** (for [Pico Loader Enhanced](https://github.com/rasalopa/pico-loader/releases)).
- **Dynamic Tools Hub (`/_pico/tools/`):** Tap the **Tools** (wrench) button on the App Bar to view and launch any `.nds` homebrew utility placed in `/_pico/tools/` (e.g., `pkmn-chest.nds`, `TwilightBoxart-DS-DSi.nds` for Wi-Fi cover downloading, `GodMode9i.nds`, etc.) with real icons and banners—without overwriting `lastUsedFilePath` or polluting Recent Games.
- **Smart Games Folder Lock & Clean Browser:** Automatically opens your games folder (`/roms`, `/games`, `/nds`, or auto-detected) and keeps the Back button / `B` cleanly inside it while hiding internal system/EmuNAND folders (`_pico`, `_nds`, `photo`, `shared2`, `sys`, `sha`, `_picoboot.nds`, etc.).

### Minimalist DS Dark & DS Light Mode
- **One-Tap Dark / Light Switching:** Built-in minimalist monochrome **`DS Dark`** (default) and **`DS Light`** themes switch seamlessly right from **Settings → Appearance** in ~0.25s without replaying the boot splash or swapping `_picoboot.nds`.
- **Automatic Dark/Light Splash & Fades:** Boot splash and screen transitions automatically match your active Dark or Light appearance.
- **Single Unified ROM:** Ships one clean `LAUNCHER.nds` (with the minimalist dark Nintendo DS icon) plus both `icon.bmp` and `icon_dark.bmp` for optional custom 3DS HOME Menu Hybrid firmware ([docs/Custom3DSIcon.md](docs/Custom3DSIcon.md)).

### Dynamic Tools Hub (`/_pico/tools/`)
- **Drop-In Utility Folder:** Place any `.nds` utility inside `/_pico/tools/`—such as [PKMN-Chest (`git` build)](https://github.com/Universal-Team/pkmn-chest/releases/tag/git) or [TwilightBoxart-DS-DSi.nds](https://github.com/KirovAir/TwilightBoxart/releases/latest) (Wi-Fi cover downloader)—and access them anytime from the **Tools** button on the App Bar.
- **Clean Separation from Games:** Launching tools preserves your `lastUsedFilePath`, skips Recent Games tracking, and clears active game cheat buffers automatically.

---

## Core Inherited Features from Pico Launcher
- Fast booting of retail NDS games, DSiWare, and homebrew via [Pico Loader](https://github.com/LNH-team/pico-loader)
- Four display modes: Horizontal Icon Grid, Vertical Icon Grid, Banner List, and Coverflow
- [File associations](docs/FileAssociations.md) (launch GBA, GB/GBC, NES, SNES, etc. directly via emulators)
- [Custom Icons, Animated Banners & Covers](docs/Customization.md)
- [Material Design 3 & Custom Themes + `.bcstm` Background Music](docs/Themes.md)
- [Action Replay Cheats (`usrcheat.dat`)](docs/Cheats.md)

---

## SD Card Installation

1. Download the latest release zip from the [Releases](https://github.com/YujiSeto/ds-y-launcher/releases) page (or compile from source).
2. Copy `LAUNCHER.nds` to the root of your SD card and rename it to **`_picoboot.nds`** (for DSpico).
3. Copy the `_pico/` folder to the root of your SD card *(on macOS, merge rather than replacing so you keep existing covers/settings)*.
4. Place the [Pico Loader](https://github.com/LNH-team/pico-loader) or [Pico Loader Enhanced](https://github.com/rasalopa/pico-loader/releases) binaries (`aplist.bin`, `savelist.bin`, `patchlist.bin`, `picoLoader7.bin`, `picoLoader9.bin`) inside `/_pico/`.
5. *(Optional — Tools)* Copy any `.nds` utilities into `/_pico/tools/` so they appear under the **Tools** button on the App Bar, for example:
   - [PKMN-Chest (`git` Continuous Build)](https://github.com/Universal-Team/pkmn-chest/releases/tag/git) *(use the `git` build on DSi / 3DS — see [PkmnChest.md](docs/PkmnChest.md))*
   - [TwilightBoxart-DS-DSi.nds](https://github.com/KirovAir/TwilightBoxart/releases/latest) *(downloads all game covers over Wi-Fi straight into `/_pico/covers/user/`)*
6. *(Optional — Modded 3DS / New 3DS LL)* Follow [docs/Custom3DSIcon.md](docs/Custom3DSIcon.md) to replace the default *"Nintendo DS Demonstration"* cartridge banner on your 3DS HOME Menu with the minimalist Nintendo DS icon (`icon.bmp` or `icon_dark.bmp`).

```text
.
├── _pico/
│   ├── themes/
│   │   ├── ds_dark/
│   │   └── ds_light/
│   ├── tools/
│   │   ├── pkmn-chest.nds      (optional — use latest git build on DSi/3DS)
│   │   └── TwilightBoxart.nds  (optional — on-console Wi-Fi cover downloader)
│   ├── aplist.bin
│   ├── savelist.bin
│   ├── patchlist.bin
│   ├── picoLoader7.bin
│   ├── picoLoader9.bin
│   ├── settings.json           (auto-generated)
│   ├── favorites.json          (auto-generated)
│   └── recents.json            (auto-generated)
└── _picoboot.nds
```

---

## Controls & Documentation

| Input | Action |
|---|---|
| **D-Pad / Stylus** | Navigate games, folders, and toolbar buttons |
| **A / Tap** | Open folder or launch game / homebrew |
| **B / Back Icon** | Go to parent folder, exit Favorites/Recents, or close panel |
| **L / R** | Fast scroll in large folders |
| **Y / Long Press (Touch)** | Open Game Panel in the browser (Cheats & Favorite toggle `R`) |
| **START / App Bar Gear** | Open **Settings** (Appearance Dark/Light, Layout, Sorting, System, In-Game Exit, Game Language) |
| **App Bar `♥` / `🕒`** | Toggle **Favorites** or **Recent Games** view |
| **App Bar Wrench** | Open **Tools** hub (lists all `.nds` utilities installed in `/_pico/tools/`) |

> [!NOTE]
> - **Returning to DSpico from a running DS game:** [Pico Loader](https://github.com/LNH-team/pico-loader) does not yet support in-game soft reset / return-to-loader in retail DS games. On a **Nintendo 3DS / New 3DS LL**, press the **HOME** button to close DS mode and relaunch DSpico.
> - **3DS Screen Brightness:** On a 3DS / New 3DS LL, you can always change brightness inside any DS/DSi app using the native shortcut: press **HOME**, then hold **START** + **D-Pad Up / Down**.

Detailed guides:
- [Usage & Settings](docs/Usage.md)
- [PKMN-Chest Integration](docs/PkmnChest.md)
- [Custom 3DS HOME Menu Icon (DSpico Hybrid Firmware)](docs/Custom3DSIcon.md)
- [Themes & Background Music](docs/Themes.md)
- [Custom Icons, Banners & Covers](docs/Customization.md)
- [File Associations](docs/FileAssociations.md)
- [Cheats](docs/Cheats.md)

---

## Compiling from Source

### Using Docker (Recommended — Linux / macOS / Windows)
```bash
# Clone with submodules
git clone --recursive https://github.com/YujiSeto/ds-y-launcher.git
cd ds-y-launcher

# Standard build (minimalist dark DS icon)
docker run --rm -v "$PWD":/work -w /work skylyrac/blocksds:slim-v1.16.0 make -j4

# Optional: build with the light minimalist DS icon
docker run --rm -v "$PWD":/work -w /work skylyrac/blocksds:slim-v1.16.0 make LIGHT_ICON=1 -j4
```

### Using Local BlocksDS
1. Install [BlocksDS](https://blocksds.skylyrac.net/docs/setup/).
2. Run `make` (or `make DARK_ICON=1` for the dark icon).
3. Copy the resulting `LAUNCHER.nds` to your SD card as `_picoboot.nds`.

---

## Credits & License

DS Y Launcher is a fork of [LNH-team/pico-launcher](https://github.com/LNH-team/pico-launcher), licensed under the **Zlib License** (see [LICENSE.txt](LICENSE.txt) and the `licenses/` directory).

- **Original Pico Launcher & Pico Loader (LNH Team):** [@Gericom](https://github.com/Gericom), [@XLuma](https://github.com/XLuma), [@Dartz150](https://github.com/Dartz150), [@lifehackerhansol](https://github.com/lifehackerhansol)
- **DS Y Launcher Enhancements:** [@YujiSeto](https://github.com/YujiSeto)
- **PKMN-Chest:** [Universal-Team](https://github.com/Universal-Team/pkmn-chest)
- **Base Icons:** [icons8](https://icons8.com/)
