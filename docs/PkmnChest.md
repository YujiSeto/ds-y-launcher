# PKMN-Chest Integration (On-Console Pokémon Save Editor)

**DS Y Launcher** includes built-in integration for **[PKMN-Chest](https://github.com/Universal-Team/pkmn-chest)**—a native Nintendo DS/DSi Pokémon Bank and save editor supporting **Generation 3, 4, and 5** Pokémon games (GBA and DS).

## SD Card Setup

> [!IMPORTANT]
> **Nintendo DSi & 3DS / New 3DS LL users:** Download the **`git` Continuous Build** (`pkmn-chest.nds`) from [Universal-Team/pkmn-chest (`git` tag)](https://github.com/Universal-Team/pkmn-chest/releases/tag/git), **not** the old `v2.2` release (2020). Version `v2.2` crashes with `Guru Meditation Error! data abort! addr: 080000B2` in DSi mode because it probes GBA Slot-2; this was fixed in the continuous build (`commit 4f5df63`+).

1. Download `pkmn-chest.nds` from the [Universal-Team/pkmn-chest Continuous Build (`git`)](https://github.com/Universal-Team/pkmn-chest/releases/tag/git).
2. Copy `pkmn-chest.nds` into `/_pico/tools/` on your SD card (e.g. `/_pico/tools/pkmn-chest.nds`).

## Launching from DS Y Launcher

- Tap or select the **Tools** (wrench) button on the App Bar.
- Every `.nds` utility installed in `/_pico/tools/` (such as `pkmn-chest.nds`, `TwilightBoxart-DS-DSi.nds`, `GodMode9i.nds`, etc.) appears automatically with its real icon and banner.
- Launching any app from **Tools** preserves your `lastUsedFilePath`, skips Recent Games tracking, and clears active game cheat buffers automatically.
