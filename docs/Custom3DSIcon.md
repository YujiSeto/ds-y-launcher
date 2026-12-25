# Custom Nintendo DS Icon & Title on the 3DS HOME Menu (DSpico)

When using a **DSpico** flashcart on a Nintendo 3DS / New 3DS LL, seeing **"Nintendo DS Demonstration"** on the 3DS HOME Menu comes from the **WRFUxxed firmware** flashed onto the DSpico's RP2040 chip (which spoofs a signed demo cartridge for stock/unmodded consoles)—not from `_picoboot.nds` (`DS Y Launcher`) on the SD card.

If your 3DS / New 3DS LL runs **Custom Firmware (Luma3DS)** (or you use an original DS / DS Lite), you can switch to **Hybrid firmware** with the minimalist **DS Dark / DS Light** icon (or any custom image) and custom title in **under 1 minute—no terminal, Docker, or compiling required**.

> [!IMPORTANT]
> **Modded 3DS (Luma3DS) required:** Hybrid firmware only boots on **original DS**, **DS Lite**, and **modded DSi / 3DS (Luma3DS)**. Stock, unmodded 3DS/DSi consoles must stay on WRFUxxed, whose Nintendo RSA-signed *"Nintendo DS Demonstration"* icon cannot be changed.

---

## Easiest Method: Browser 3DS Icon Patcher *(No Terminal, No Compiling)*

1. Open the **[DS Y Launcher 3DS Icon Patcher](https://yujiseto.github.io/ds-y-launcher/#icon-patcher)** in any browser (runs 100% locally on your device).
2. Download the community **DSpico Hybrid Firmware** (`DSpico_Hybrid_B9S-1.3_GCD.uf2`) linked in Step 1 of the page.
3. Drop the `.uf2` file onto the patcher, pick **DS Dark**, **DS Light**, or upload your own PNG/JPG/BMP image, edit the title (default: `Nintendo DS` / `DS Y Launcher`), and click **Download Patched `.uf2`**.
   - *How it works safely:* Only the unencrypted Nintendo DS banner (`32×32` 4bpp tiles, 16-color RGB555 palette, UTF-16LE titles) and its checksums (`Banner CRC-16`, `DSi Header HMAC-SHA1`, and dummy header digest) are updated inside the `.uf2`. All RP2040 code, Blowfish keys, DLDI, and ntrboot payloads stay completely untouched.
4. **Flash onto your DSpico:**
   - Remove the **microSD card** from your DSpico.
   - Connect your DSpico to your Mac/PC via USB — a drive named **`RPI-RP2`** will appear automatically.
   - Drag and drop your patched `.uf2` onto **`RPI-RP2`**. The drive ejects automatically once flashing completes (a few seconds).
5. Re-insert your microSD card and turn on your 3DS!

### Clearing the 3DS HOME Menu Icon Cache *(Only if Needed)*

If this is your first time switching from **WRFUxxed** (*"Nintendo DS Demonstration"*) to **Hybrid** (`DSPI`), the new icon usually appears **immediately** because `DSPI` wasn't cached yet.

Only if your 3DS still shows an old cached `DSpico LNH team` icon:
1. Install **[Cthulhu](https://github.com/Ryuzaki-MrL/Cthulhu/releases)** on your modded 3DS (`.cia` via FBI or `.3dsx` via Homebrew Launcher).
2. Open **Cthulhu** → **Home Menu icon cache management** → **Clear Home Menu icon cache**.
3. Reboot your 3DS with the DSpico inserted. *(If you use Anemone3DS custom themes, re-apply your theme afterwards.)*

---

## Alternative: Zero-Dependency Python CLI (`tools/patch_uf2_icon.py`)

If you prefer the command line (uses Python 3 standard library only—no `pip`, Docker, or SDK needed):

```bash
python3 tools/patch_uf2_icon.py DSpico_Hybrid_B9S-1.3_GCD.uf2 DSpico_Hybrid_DS_Y_Launcher_Dark.uf2 \
  --icon icon_dark.bmp \
  --title "Nintendo DS\nDS Y Launcher"
```

Use `--icon icon.bmp` for the light minimalist DS icon.

---

<details>
<summary><strong>Advanced: Compiling <code>dspico-bootloader</code> &amp; <code>dspico-firmware</code> from Source</strong></summary>

1. Clone `https://github.com/LNH-team/dspico-bootloader.git`, copy `icon_dark.bmp` (or `icon.bmp`) to `icon.bmp`, set `GAME_TITLE`, `GAME_SUBTITLE`, and `GAME_AUTHOR` in `Makefile`, and compile `BOOTLOADER.nds` with BlocksDS.
2. Patch with `DSpico.dldi` (`dlditool DSpico.dldi BOOTLOADER.nds`) and encrypt into `default.nds` with `DSRomEncryptor` (using your NTR/TWL blowfish keys).
3. Place `default.nds` into `LNH-team/dspico-firmware/roms/default.nds` and build the Hybrid firmware (with `DSPICO_ENABLE_WRFUXXED` disabled) using the Raspberry Pi Pico SDK.
4. Flash the generated `DSpico.uf2` to `RPI-RP2`.

</details>
