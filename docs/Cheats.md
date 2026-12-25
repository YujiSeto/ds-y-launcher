# Cheats

DS Y Launcher supports Action Replay cheats from a `usrcheat.dat` database placed at `/_pico/usrcheat.dat` (also auto-detected at `/usrcheat.dat` or `/_nds/TWiLightMenu/extras/usrcheat.dat`).

- If no `usrcheat.dat` is present on your microSD card, pressing **`Y`** stays cleanly inactive instead of opening an empty panel.
- **Translated / Patched ROM Support:** DS Y Launcher first looks up an exact `(GameCode, Header CRC32)` match for retail ROMs, and automatically falls back to matching by `GameCode` so translated (e.g. PT-BR) and patched ROMs still find cheats for their base game.

## Usage

Highlight any Nintendo DS game in the browser and press **`Y`** (or long-press with the stylus) to open the Cheats panel.

![Cheats panel](images/Cheats.png)

### Controls
- **D-Pad Up / Down:** Scroll through the list of cheats.
- **L / R:** Scroll quickly when there are many cheats.
- **A:** Toggle a cheat on/off, or enter a cheat category.
- **B:** Go up one category, or close the Cheats panel at the root.
- **Y:** Close the Cheats panel immediately.
- **X:** Disable all cheats for the current game.
