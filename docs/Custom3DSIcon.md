# Custom Nintendo DS Icon & Title on the 3DS HOME Menu (DSpico)

When using a **DSpico** flashcart on a Nintendo 3DS / New 3DS LL, seeing **"Nintendo DS Demonstration"** on the 3DS HOME Menu comes from the **WRFUxxed firmware** flashed onto the DSpico's RP2040 chip (which spoofs a demo cartridge for stock/unmodded consoles)—not from `_picoboot.nds` (`DS Y Launcher`) on the SD card.

If your 3DS / New 3DS LL runs **Custom Firmware (Luma3DS)**, you can flash the **Hybrid** build of `dspico-firmware` with a custom `dspico-bootloader` to display the clean minimalist Nintendo DS icon (`icon.bmp` or `icon_dark.bmp`) and a custom title (such as **"Nintendo DS"** / **"DS Y Launcher"**) directly on the 3DS HOME Menu.

---

## Step 1: Build `dspico-bootloader` with the Minimalist Icon

1. Clone the official bootloader repository:
   ```bash
   git clone --recursive https://github.com/LNH-team/dspico-bootloader.git
   cd dspico-bootloader
   ```
2. Copy either `icon.bmp` (light minimalist DS icon) or `icon_dark.bmp` (dark minimalist DS icon, renamed to `icon.bmp`) from the root of **DS Y Launcher** into `dspico-bootloader/icon.bmp`.
   *(Note: the 3DS HOME Menu icon is baked into the flashcart bootloader ROM and does not dynamically change when switching themes inside DS Y Launcher, so pick whichever variant matches your 3DS HOME Menu theme.)*
3. Edit `dspico-bootloader/Makefile` to set the title shown on the 3DS HOME Menu:
   ```makefile
   GAME_TITLE    := Nintendo DS
   GAME_SUBTITLE := DS Y Launcher
   GAME_AUTHOR   := YujiSeto
   GAME_ICON     := icon.bmp
   ```
4. Compile `BOOTLOADER.nds` using BlocksDS or Docker:
   ```bash
   docker run --rm -v "$PWD":/work -w /work skylyrac/blocksds:slim-v1.16.0 make
   ```

---

## Step 2: DLDI Patch and Encrypt into `default.nds`

Follow the official [LNH-team/dspico-bootloader](https://github.com/LNH-team/dspico-bootloader) workflow:

1. Patch `BOOTLOADER.nds` with the official DSpico DLDI driver (`DSpico.dldi` from [LNH-team/dspico-dldi](https://github.com/LNH-team/dspico-dldi)):
   ```bash
   dlditool DSpico.dldi BOOTLOADER.nds
   ```
2. Encrypt the bootloader into `default.nds` with `DSRomEncryptor` (using your NTR/TWL blowfish keys):
   ```bash
   DSRomEncryptor BOOTLOADER.nds default.nds
   ```

---

## Step 3: Build & Flash Hybrid Firmware onto DSpico

1. Clone `LNH-team/dspico-firmware`:
   ```bash
   git clone --recursive https://github.com/LNH-team/dspico-firmware.git
   cd dspico-firmware
   ```
2. Place your generated `default.nds` into `dspico-firmware/roms/default.nds`.
3. Compile the **Hybrid** firmware (without `WRFUxxed`) using the Raspberry Pi Pico SDK as documented in `dspico-firmware`, producing a `.uf2` file.
4. Connect your **DSpico** via USB while holding **BOOTSEL** so the `RPI-RP2` drive mounts, then drag and drop the `.uf2` file onto it.

---

## Step 4: Clear the 3DS HOME Menu Icon Cache

The Nintendo 3DS aggressively caches Slot-1 cartridge icons and titles. To make your new icon appear immediately:

1. Install **[Cthulhu](https://github.com/Ryuzaki-MrL/Cthulhu/releases)** on your modded 3DS (`.cia` via FBI or `.3dsx` via Homebrew Launcher).
2. Open **Cthulhu** on your 3DS.
3. Go to **Home Menu icon cache management** → **Clear Home Menu icon cache**.
4. Reboot your 3DS with the DSpico inserted.

Your DSpico will now appear on the 3DS HOME Menu with the minimalist Nintendo DS icon and custom title. *(Note: if you use custom themes in Anemone3DS, you may need to re-apply your theme afterwards.)*
