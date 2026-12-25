# PKMN-Chest Integration (On-Console Pokémon Save Editor)

**DS Y Launcher** includes built-in integration for **[PKMN-Chest](https://github.com/Universal-Team/pkmn-chest)**—a native Nintendo DS/DSi Pokémon Bank and save editor supporting **Generation 3, 4, and 5** Pokémon games (GBA and DS).

## SD Card Setup

1. Download the latest `pkmn-chest.nds` from the [Universal-Team/pkmn-chest Releases](https://github.com/Universal-Team/pkmn-chest/releases).
2. Copy `pkmn-chest.nds` to your SD card in any of the automatically detected locations:
   - `/_pico/tools/pkmn-chest.nds` *(default / recommended)*
   - `/_nds/pkmn-chest/pkmn-chest.nds`
   - `/_nds/pkmn-chest.nds`
   - `/pkmn-chest.nds`

### Custom Path (Optional)

You can override the default lookup path in `/_pico/settings.json` using the `pkmnChestPath` key:

```json
{
  "pkmnChestPath": "/_pico/tools/pkmn-chest.nds"
}
```

## Launching from DS Y Launcher

- **App Bar:** Tap or select the **Pokéball** button next to the Settings icon (available in all layouts and themes).
- **Game Menu (`Y` or long-press on any `.nds` or `.gba` game):** Tap the **Pokéball** button in the top-right corner of the sheet or press **`SELECT`**.

### Safe Behavior
- If `pkmn-chest.nds` is not present on the SD card, DS Y Launcher displays a clean prompt listing the expected path instead of crashing or hanging.
- Launching PKMN-Chest preserves your `lastUsedFilePath` (so exiting returns right back to your last game), saves any pending cheat toggles first, and clears active game cheat buffers so no cheats are accidentally applied to PKMN-Chest.
