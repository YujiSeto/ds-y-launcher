# DS Y Launcher

**DS Y Launcher** is a **turbo-charged fork** of [Pico Launcher](https://github.com/LNH-team/pico-launcher) by the **LNH Team**, built as a fast, modern, native-feeling **Nintendo DSi / DS OS** front-end for [Pico Loader](https://github.com/LNH-team/pico-loader) and the **DSpico** flashcart (on Nintendo DS, DS Lite, DSi, and 3DS / New 3DS LL).

It keeps Pico Launcher's instant boot times, 60 fps fluidity, and Material Design 3 engine, while supercharging it with classic **Nintendo DSi OS** features, dynamic dark mode, Favorites & Recent Games hubs, synthesized UI sound effects, on-screen system settings, and built-in **PKMN-Chest** Pokémon save editor integration.

---

## What's New in DS Y Launcher (Turbo-Charged Over Pico Launcher)

### Native Nintendo DSi / DS OS Experience
- **DSi-Style Top Status Bar:** Displays your real Nintendo DS/DSi/3DS console username (from `PersonalData`), hardware mode badge (`DSi` or `DS`), live RTC date & 24-hour clock, and real-time hardware battery level (1–4 bars + charging indicator read directly from the DSi MCU / DS PMIC on ARM7).
- **Favorites & Recent Games Hubs:** Pin up to 32 favorite games across any subfolder (`/_pico/favorites.json`) and automatically track your last 16 played titles in most-recently-used order (`/_pico/recents.json`), accessible right from the App Bar (`♥` and `🕒` buttons) with full cover art, animated DSi icons, and cheat support.
- **Hardware UI Sound Effects (SFX):** Subtle Nintendo DSi-inspired cursor clicks, confirm chimes, back swooshes, and launch arpeggios synthesized on ARM9 and played over dedicated ARM7 PCM hardware channel 2 without interfering with `.bcstm` background music.
- **Redesigned List-Style Settings Menu (`START` or Gear):** Clean, labeled scrollable Settings sheet (no mystery icons!) to switch **Layout**, **Sorting**, **Theme**, **Boot Splash**, **UI Sound FX**, **Top Status Bar**, **Hardware Brightness** (`L`/`R` or `◄`/`►`), **Startup Folder**, **Download Covers (Wi-Fi)**, and **PKMN-Chest**—with direct touch support and live hints.
- **On-Console Wi-Fi Cover Downloader (`TwilightBoxart`):** Launch [TwilightBoxart-DS-DSi.nds](https://github.com/KirovAir/TwilightBoxart/releases/latest) right from **Settings → Download Covers (Wi-Fi)** to download all your game covers over WPA2 Wi-Fi directly into `/_pico/covers/user/` in DS Y Launcher's native 128×96 8-bit BMP format.
- **Smart Auto-Open ROMs Folder & Clean Browser:** Automatically opens your configured `defaultFolder`, common ROM folders (`/roms/nds`, `/roms`, `/nds`, `/ds`, `/games`, `/jogos`), or auto-scans root for your `.nds` folder on boot, while hiding internal system folders (`_pico`, `_nds`, `System Volume Information`, `$RECYCLE.BIN`).

### Minimalist Nintendo DS Look & Dynamic Dark Mode
- **Dynamic Dark Mode Themes Included:** Ships with **Material Dark** (`material_dark`) and a minimalist monochrome **DS Dark** (`ds_dark`) theme in `/_pico/themes/`, alongside light **Material Design 3** and **Raspberry**.
- **Automatic Dark Splash & Black Fades:** Whenever a theme with `"darkTheme": true` is active, the classic Nintendo DS boot splash automatically switches to a dark charcoal/silver palette and all screen transitions fade to/from black instead of flashing bright white.
- **Minimalist Nintendo DS Icons (`icon.bmp` & `icon_dark.bmp`):** Includes matching light and dark 32×32 minimalist dual-screen Nintendo DS icons (ready for both `LAUNCHER.nds` via `DARK_ICON=1` and custom `dspico-bootloader` Hybrid firmware on modded 3DS systems—see [Custom 3DS HOME Menu Icon Guide](docs/Custom3DSIcon.md)).

### Built-In PKMN-Chest Integration (On-Console Pokémon Save Editor)
- **One-Tap Launch:** Open [PKMN-Chest](https://github.com/Universal-Team/pkmn-chest) (Gen 3–5 Pokémon Bank & save editor) directly from the **Pokéball** button on the App Bar, or inside any NDS/GBA game's `Y` menu (Pokéball icon or **`SELECT`**).
- **Smart Auto-Detection & Safe Fallback:** Automatically searches `/_pico/tools/pkmn-chest.nds`, `/_nds/pkmn-chest/pkmn-chest.nds`, `/_nds/pkmn-chest.nds`, and `/pkmn-chest.nds` (or a custom `pkmnChestPath` in `settings.json`), preserves your `lastUsedFilePath`, skips game cheats, and shows a clean instructional prompt if the file is missing.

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
2. Copy `LAUNCHER.nds` (or `LAUNCHER_dark.nds` if you prefer the dark icon embedded in the ROM) to the root of your SD card and rename it to **`_picoboot.nds`** (for DSpico).
3. Copy the `_pico/` folder to the root of your SD card.
4. Make sure the [Pico Loader](https://github.com/LNH-team/pico-loader) binaries (`aplist.bin`, `savelist.bin`, `picoLoader7.bin`, and `picoLoader9.bin`) are also placed inside `/_pico/`.
5. *(Optional)* Download the latest **`git` Continuous Build** of `pkmn-chest.nds` from [Universal-Team/pkmn-chest (`git` tag)](https://github.com/Universal-Team/pkmn-chest/releases/tag/git) *(required on DSi / 3DS — see [PkmnChest.md](docs/PkmnChest.md))* and place it at `/_pico/tools/pkmn-chest.nds`.
6. *(Optional)* Download `TwilightBoxart-DS-DSi.nds` from [KirovAir/TwilightBoxart Releases](https://github.com/KirovAir/TwilightBoxart/releases/latest) and place it at `/_pico/tools/TwilightBoxart.nds` to download all game covers directly over Wi-Fi from **Settings → Download Covers**.
7. *(Optional — Modded 3DS / New 3DS LL)* Follow [docs/Custom3DSIcon.md](docs/Custom3DSIcon.md) to replace the default *"Nintendo DS Demonstration"* cartridge banner on your 3DS HOME Menu with the minimalist Nintendo DS icon (`icon.bmp` or `icon_dark.bmp`).

```text
.
├── _pico/
│   ├── themes/
│   │   ├── material/
│   │   ├── material_dark/
│   │   ├── ds_dark/
│   │   └── raspberry/
│   ├── tools/
│   │   ├── pkmn-chest.nds      (optional — use latest git build on DSi/3DS)
│   │   └── TwilightBoxart.nds  (optional — on-console Wi-Fi cover downloader)
│   ├── aplist.bin
│   ├── savelist.bin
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
| **Y / Long Press (Touch)** | Open Game Panel in the browser (Cheats, Favorite toggle `R`, PKMN-Chest `SELECT`) |
| **START / App Bar Gear** | Open **Settings** (Layout, Sorting, Theme, System, Brightness, Startup Folder, Wi-Fi Covers) |
| **App Bar `♥` / `🕒`** | Toggle **Favorites** or **Recent Games** view |
| **App Bar Pokéball** | Launch **PKMN-Chest** save editor |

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

# Standard build (light minimalist DS icon)
docker run --rm -v "$PWD":/work -w /work skylyrac/blocksds:slim-v1.16.0 make -j4

# Optional: build with the dark minimalist DS icon
docker run --rm -v "$PWD":/work -w /work skylyrac/blocksds:slim-v1.16.0 make DARK_ICON=1 -j4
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
