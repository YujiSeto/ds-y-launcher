# DS Y Launcher

[![Website](https://img.shields.io/badge/Website-ds--y--launcher-18191c?style=for-the-badge&logo=nintendods&logoColor=white)](https://yujiseto.github.io/ds-y-launcher/)
[![Latest Release](https://img.shields.io/github/v/release/YujiSeto/ds-y-launcher?style=for-the-badge&color=4c566a)](https://github.com/YujiSeto/ds-y-launcher/releases/latest)
[![GitHub Sponsors](https://img.shields.io/badge/Sponsor-GitHub-ea4aaa?style=for-the-badge&logo=githubsponsors&logoColor=white)](https://github.com/sponsors/YujiSeto)
[![Buy Me a Coffee](https://img.shields.io/badge/Buy%20Me%20a%20Coffee-yujiseto-FFDD00?style=for-the-badge&logo=buymeacoffee&logoColor=black)](https://buymeacoffee.com/yujiseto)

**DS Y Launcher** is a minimalist, modern **Nintendo DSi / DS OS** front-end for **DSpico** flashcards (on Nintendo DS, DS Lite, DSi, and 3DS / New 3DS LL), forked from [Pico Launcher](https://github.com/LNH-team/pico-launcher) by the **LNH Team**.

🌐 **Official Website & Interactive Preview:** https://yujiseto.github.io/ds-y-launcher/

---

## Highlights

### Minimalist DS Dark & DS Light OS
- **One-Tap `Dark / Light` Mode (`Settings → Appearance`):** Built-in monochrome **`DS Dark`** (default) and **`DS Light`** themes live right inside `_picoboot.nds`—switch instantly in ~0.25s without replaying the boot splash, without needing `_pico/themes/` on your SD card, and without ever swapping ROM files.
- **Clean Top Status Bar:** Displays your console profile name (from `PersonalData`), live RTC date & 24-hour clock, and real-time hardware battery level (1–4 bars + charging indicator via ARM7).
- **Minimalist Settings Menu (`START` or Gear):** Clean 2-page labeled list (no mystery icons) to toggle **Appearance (`Dark / Light`)**, **Layout**, **Sorting**, **Status Bar**, **Boot Splash**, **UI Sound**, **Games Folder**, **In-Game Exit** combo, and **Game Language**.
- **Active App Bar Highlights & Hardware UI SFX:** Tactile synthesized cursor clicks, confirm chimes, back swooshes, and launch arpeggios played over ARM7 PCM channel 2 alongside active tab highlighting.

### Smart Library, Hubs & Tools
- **Favorites & Recent Games Hubs:** Pin up to 32 favorite games (`/_pico/favorites.json`) and track your last 16 played games (`/_pico/recents.json`) right from the App Bar (`♥` and `🕒`).
- **Dynamic Tools Hub (`/_pico/tools/`):** Tap the **Wrench (`Tools`)** button on the App Bar to view and launch any `.nds` utility placed in `/_pico/tools/` (e.g. **[DS Y Checkpoint](https://github.com/YujiSeto/ds-y-checkpoint)** save manager & Mario Kart DS editor, **[DS Y Updater](https://github.com/YujiSeto/ds-y-updater)** Wi-Fi OTA updater, built-in box art downloader & browser file drop, and **[DS Y PKLab](https://github.com/YujiSeto/ds-y-pklab)** Gen I–V save editor & SD Bank) with real icons and banners—without overwriting your last game or polluting Recent Games.
- **Games Folder Lock & Clean Browser:** Automatically opens your games folder (`/roms`, `/games`, `/nds`, or auto-detected) and keeps the Back arrow / `B` cleanly inside your library while hiding internal system/EmuNAND entries (`_pico`, `_nds`, `_picoboot.nds`, `photo`, `shared2`, `sys`, `sha`, etc.).
- **Pico Loader Enhanced Support:** Configure your **In-Game Exit** return-to-launcher combo (e.g. `L+R+Right+SELECT`) and force **Game Language** (great for Japanese New 3DS LL systems) directly in Settings when using [Pico Loader Enhanced](https://github.com/rasalopa/pico-loader/releases).

---

## SD Card Installation (DSpico)

### Option A — All-in-One DSpico SD Pack *(Recommended for First-Time Setup)*
1. Download **`DS_Y_Launcher_DSpico_SD_Pack_v2.1.2.zip`** from the [Latest Release](https://github.com/YujiSeto/ds-y-launcher/releases/latest) (or via the [website](https://yujiseto.github.io/ds-y-launcher/)).
2. Extract everything directly to the root of your FAT32 microSD card.
   *(Already includes `_picoboot.nds`, Pico Loader Enhanced `v1.1.0` + `aplist.bin` / `savelist.bin`, **[DS Y Checkpoint](https://github.com/YujiSeto/ds-y-checkpoint)** save manager & Mario Kart DS editor, **[DS Y Updater](https://github.com/YujiSeto/ds-y-updater)** Wi-Fi OTA updater, built-in cover downloader & `dsy.local` drop, **[DS Y PKLab](https://github.com/YujiSeto/ds-y-pklab)** Gen I–V save editor & SD Bank, and an empty `roms/` folder!)*
3. Copy your `.nds` games into `roms/`, insert the microSD into your DSpico, and play!

### Option B — Quick Launcher Update *(Already Have `_pico/` Configured)*
1. Download **`_picoboot.nds`** directly from the [Latest Release](https://github.com/YujiSeto/ds-y-launcher/releases/latest).
2. Copy `_picoboot.nds` to the root of your microSD card, replacing the old one.
   *(Because `DS Dark` and `DS Light` are built into `_picoboot.nds`, your existing covers, favorites, recents, and tools stay untouched—you can even delete `_pico/themes/` if you don't use custom third-party themes!)*

```text
.
├── _pico/
│   ├── aplist.bin              (included in SD Pack)
│   ├── savelist.bin            (included in SD Pack)
│   ├── patchlist.bin           (included in SD Pack — Pico Loader Enhanced)
│   ├── picoLoader7.bin         (included in SD Pack — Pico Loader Enhanced)
│   ├── picoLoader9.bin         (included in SD Pack — Pico Loader Enhanced)
│   ├── tools/
│   │   ├── DSYCheckpoint.nds   (included in SD Pack — DS Save Manager & MKDS Editor)
│   │   ├── DSYUpdater.nds      (included in SD Pack — Wi-Fi OTA Updater, Box Art & Drop)
│   │   └── DSYPKLab.nds        (included in SD Pack — Gen I–V Save Lab & SD Bank)
│   ├── covers/nds/             (auto-filled by DS Y Updater over Wi-Fi)
│   ├── settings.json           (auto-generated)
│   ├── favorites.json          (auto-generated)
│   └── recents.json            (auto-generated)
├── roms/                       (put your .nds games here)
└── _picoboot.nds               (DS Y Launcher — ready to boot!)
```

> [!TIP]
> **Updating on macOS:** When copying `_pico/` in Finder, always hold **Option** and choose **Merge** (never **Replace**) so you don't wipe existing covers or settings—or simply update `_picoboot.nds` alone.

---

## Controls & Documentation

| Input | Action |
|---|---|
| **D-Pad / Stylus** | Navigate games, folders, and toolbar buttons |
| **A / Tap** | Open folder or launch game / tool |
| **B / Back Arrow** | Go up inside your games folder, exit Favorites/Recents/Tools, or close panels |
| **L / R** | Fast scroll in large game lists |
| **X** | Add / remove the selected game from **Favorites** (displays a `♥` badge on the top-screen game card) |
| **Y / Long Press (Touch)** | Open **Cheats** (`/_pico/usrcheat.dat`) for the selected Nintendo DS game |
| **START / Gear** | Open **Settings** (`Appearance`, `Layout`, `Sorting`, `Status Bar`, `Splash`, `UI Sound`, `Games Folder`, `In-Game Exit`, `Game Lang`) |
| **App Bar `♥` / `🕒` / `🔧`** | Toggle **Favorites**, **Recent Games**, or **Tools** (`/_pico/tools/`) |
| **In-Game (`L+R+Right+SEL`)** | Hold ~1s inside DS games to return to DS Y Launcher *(requires Pico Loader Enhanced, included in SD Pack; customizable in Settings)* |

> [!NOTE]
> - **DSi-Enhanced Games & Homebrew on 3DS / New 3DS LL:** In-Game Exit applies to standard DS games; for DSi-Enhanced games in DSi mode (e.g. Pokémon Black/White/B2/W2) or homebrew (`pkmn-chest`), press the **HOME** button on 3DS to exit and reopen DSpico.
> - **3DS Screen Brightness:** Inside any DS/DSi app on 3DS / New 3DS LL, press **HOME** → hold **START** + **D-Pad Up / Down**.

Detailed guides:
- [Usage & Settings](docs/Usage.md)
- [Tools & PKMN-Chest Guide](docs/PkmnChest.md)
- [3DS Cartridge Icon Patcher (1-Click Browser Tool — No Terminal)](https://yujiseto.github.io/ds-y-launcher/#icon-patcher) · ([Guide](docs/Custom3DSIcon.md))
- [Custom Themes & Background Music](docs/Themes.md)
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

# Build _picoboot.nds (minimalist dark DS icon)
docker run --rm -v "$PWD":/work -w /work skylyrac/blocksds:slim-v1.16.0 make -j4

# Optional: build with the light minimalist DS icon
docker run --rm -v "$PWD":/work -w /work skylyrac/blocksds:slim-v1.16.0 make LIGHT_ICON=1 -j4
```

### Using Local BlocksDS
1. Install [BlocksDS](https://blocksds.skylyrac.net/docs/setup/).
2. Run `make` to produce `_picoboot.nds`.

---

## Support the Project

If **DS Y Launcher** made your Nintendo DS / DSi / 3DS experience cleaner and faster, consider supporting ongoing development:

- 💖 **[GitHub Sponsors — @YujiSeto](https://github.com/sponsors/YujiSeto)**
- ☕ **[Buy Me a Coffee — buymeacoffee.com/yujiseto](https://buymeacoffee.com/yujiseto)**

---

## Credits & License

DS Y Launcher is a fork of [LNH-team/pico-launcher](https://github.com/LNH-team/pico-launcher), licensed under the **Zlib License** (see [LICENSE.txt](LICENSE.txt) and the `licenses/` directory).

- **Original Pico Launcher & Pico Loader (LNH Team):** [@Gericom](https://github.com/Gericom), [@XLuma](https://github.com/XLuma), [@Dartz150](https://github.com/Dartz150), [@lifehackerhansol](https://github.com/lifehackerhansol)
- **DS Y Launcher:** [@YujiSeto](https://github.com/YujiSeto)
- **Pico Loader Enhanced (In-Game Exit & API v4):** [@rasalopa](https://github.com/rasalopa/pico-loader) *(Zlib)*
- **DS Y Checkpoint (Save Manager & Mario Kart DS Editor):** [@YujiSeto](https://github.com/YujiSeto/ds-y-checkpoint) *(MIT)*
- **DS Y Updater (OTA Updater, Box Art Covers & Wi-Fi Drop):** [@YujiSeto](https://github.com/YujiSeto/ds-y-updater) *(MIT)*
- **DS Y PKLab (Gen I–V Save Lab & SD Bank — DS Y fork of [PKTool](https://github.com/pioacosta/PKTool) by [@pioacosta](https://github.com/pioacosta)):** [@YujiSeto](https://github.com/YujiSeto/ds-y-pklab) *(GPL-3.0)*
- **Base Icons:** [icons8](https://icons8.com/)
