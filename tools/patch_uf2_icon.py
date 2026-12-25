#!/usr/bin/env python3
"""
DSpico Hybrid UF2 3DS/DSi Icon & Title Patcher (Zero-dependency CLI)

Patches the unencrypted Nintendo DS banner (32x32 4bpp icon, 16-color RGB555
palette, and multi-language UTF-16LE title) directly inside an existing
DSpico Hybrid firmware (.uf2), recomputing Banner CRC-16, DSi header
HMAC-SHA1 (hmac_icon_title), and the dummy no$gba header digest while keeping
all Blowfish keys, DLDI, RP2040 code, and ntrboot payloads untouched.

NOTE: Hybrid firmware requires a DS, DS Lite, or modded DSi/3DS (Luma3DS).
      Unmodded DSi/3DS consoles require WRFUxxed firmware whose icon is
      Nintendo RSA-signed ("Nintendo DS Demonstration") and cannot be altered.

Usage:
    python3 tools/patch_uf2_icon.py input.uf2 output.uf2 \
        --icon icon_dark.bmp \
        --title "Nintendo DS\nDS Y Launcher"
"""

import argparse
import hashlib
import hmac
import pathlib
import struct
import sys

UF2_MAGIC_START0 = 0x0A324655
UF2_MAGIC_START1 = 0x9E5D5157
UF2_MAGIC_END = 0x0AB16F30
NDS_LOGO_PREFIX = bytes.fromhex("24FFAE51699AA2213D84820A84E409AD")

# Public TWL/DSi HMAC-SHA1 key used by ndstool for DSi header section hashes.
TWL_HMAC_KEY = bytes([
    0x21, 0x06, 0xC0, 0xDE, 0xBA, 0x98, 0xCE, 0x3F, 0xA6, 0x92, 0xE3, 0x9D, 0x46, 0xF2, 0xED, 0x01,
    0x76, 0xE3, 0xCC, 0x08, 0x56, 0x23, 0x63, 0xFA, 0xCA, 0xD4, 0xEC, 0xDF, 0x9A, 0x62, 0x78, 0x34,
    0x8F, 0x6D, 0x63, 0x3C, 0xFE, 0x22, 0xCA, 0x92, 0x20, 0x88, 0x97, 0x23, 0xD2, 0xCF, 0xAE, 0xC2,
    0x32, 0x67, 0x8D, 0xFE, 0xCA, 0x83, 0x64, 0x98, 0xAC, 0xFD, 0x3E, 0x37, 0x87, 0x46, 0x58, 0x24,
])


def crc16_modbus(buf: bytes) -> int:
    crc = 0xFFFF
    for byte in buf:
        crc ^= byte
        for _ in range(8):
            crc = ((crc >> 1) ^ 0xA001) if (crc & 1) else (crc >> 1)
    return crc


def load_4bpp_bmp(path: pathlib.Path) -> tuple[bytes, bytes]:
    data = path.read_bytes()
    if len(data) < 118 or data[:2] != b"BM":
        raise ValueError(f"{path} is not a valid BMP file.")
    bf_off_bits = struct.unpack_from("<I", data, 10)[0]
    width, height = struct.unpack_from("<ii", data, 18)
    bpp = struct.unpack_from("<H", data, 28)[0]
    if width != 32 or abs(height) != 32 or bpp != 4:
        raise ValueError(
            f"{path} must be a 32x32 4-bit (16-color) BMP (got {width}x{abs(height)} {bpp}bpp)."
        )

    pal = bytearray(32)
    for i in range(16):
        b, g, r, _ = data[54 + i * 4 : 54 + (i + 1) * 4]
        rgb15 = ((r >> 3) & 0x1F) | (((g >> 3) & 0x1F) << 5) | (((b >> 3) & 0x1F) << 10)
        struct.pack_into("<H", pal, i * 2, 0 if i == 0 else rgb15)

    px = [[0] * 32 for _ in range(32)]
    top_down = height < 0
    for row in range(32):
        y = row if top_down else (31 - row)
        row_bytes = data[bf_off_bits + row * 16 : bf_off_bits + (row + 1) * 16]
        for x in range(0, 32, 2):
            byte = row_bytes[x // 2]
            px[y][x] = (byte >> 4) & 0xF
            px[y][x + 1] = byte & 0xF

    tiles = bytearray(512)
    out = 0
    for tr in range(4):
        for tc in range(4):
            for ty in range(8):
                for tx in range(0, 8, 2):
                    p0 = px[tr * 8 + ty][tc * 8 + tx]
                    p1 = px[tr * 8 + ty][tc * 8 + tx + 1]
                    tiles[out] = (p1 << 4) | p0
                    out += 1
    return bytes(tiles), bytes(pal)


def patch_uf2(uf2_bytes: bytes, tiles: bytes, pal: bytes, title_text: str) -> tuple[bytes, int]:
    if len(uf2_bytes) < 512 or len(uf2_bytes) % 512 != 0:
        raise ValueError("Input file is not a valid UF2 image (size must be a multiple of 512 bytes).")

    uf2 = bytearray(uf2_bytes)
    nblocks = len(uf2) // 512
    chunks = {}
    block_map = {}
    base_addr = None

    for i in range(nblocks):
        off = i * 512
        m0, m1, _flags, target_addr, payload_size, _bno, _nblk, _fam = struct.unpack_from("<8I", uf2, off)
        m2 = struct.unpack_from("<I", uf2, off + 508)[0]
        if m0 != UF2_MAGIC_START0 or m1 != UF2_MAGIC_START1 or m2 != UF2_MAGIC_END:
            raise ValueError(f"Invalid UF2 magic at block {i}.")
        if base_addr is None or target_addr < base_addr:
            base_addr = target_addr
        chunks[target_addr] = bytes(uf2[off + 32 : off + 32 + payload_size])
        block_map[target_addr] = (i, payload_size)

    max_end = max(a + len(c) for a, c in chunks.items())
    img = bytearray(max_end - base_addr)
    for a, c in chunks.items():
        img[a - base_addr : a - base_addr + len(c)] = c

    # Locate embedded NDS ROM headers
    roms = []
    pos = 0
    while True:
        idx = img.find(NDS_LOGO_PREFIX, pos)
        if idx == -1:
            break
        hdr_off = idx - 0xC0
        if hdr_off >= 0 and struct.unpack_from("<H", img, hdr_off + 0x15C)[0] == 0xCF56:
            roms.append(hdr_off)
        pos = idx + 1

    if not roms:
        raise ValueError("No Nintendo DS bootloader ROM found inside this UF2 file.")
    if len(roms) > 1:
        raise ValueError(
            "Multiple NDS ROMs detected (likely WRFUxxed firmware). "
            "WRFUxxed cannot have its 3DS icon changed; please use a Hybrid UF2 on modded (Luma3DS) consoles."
        )

    hdr_off = roms[0]
    unitcode = img[hdr_off + 0x12]
    banner_off = struct.unpack_from("<I", img, hdr_off + 0x68)[0]
    if banner_off == 0:
        raise ValueError("Embedded NDS ROM has no banner offset.")

    b_abs = hdr_off + banner_off
    b_ver = struct.unpack_from("<H", img, b_abs)[0]
    lang_count = 8 if b_ver in (0x0003, 0x0103) else (7 if b_ver == 0x0002 else 6)
    default_b_size = 0x23C0 if b_ver == 0x0103 else (0x840 + 0x100 * max(0, min(b_ver, 3) - 1))
    b_size = struct.unpack_from("<I", img, hdr_off + 0x208)[0] if (unitcode & 2) else default_b_size
    if b_size < 0x840:
        b_size = default_b_size

    ban = bytearray(img[b_abs : b_abs + b_size])
    ban[0x20:0x220] = tiles
    ban[0x220:0x240] = pal

    enc = title_text.replace("\r\n", "\n").encode("utf-16le")[:0xFE]
    for lang in range(lang_count):
        off = 0x240 + lang * 0x100
        ban[off : off + 0x100] = b"\x00" * 0x100
        ban[off : off + len(enc)] = enc

    # Update CRC16 slots
    struct.pack_into("<H", ban, 0x02, crc16_modbus(ban[0x20:0x840]))
    if b_ver >= 0x0002 and len(ban) >= 0x940:
        struct.pack_into("<H", ban, 0x04, crc16_modbus(ban[0x20:0x940]))
    if b_ver >= 0x0003 and len(ban) >= 0xA40:
        struct.pack_into("<H", ban, 0x06, crc16_modbus(ban[0x20:0xA40]))
    if b_ver == 0x0103 and len(ban) >= 0x23C0:
        struct.pack_into("<H", ban, 0x08, crc16_modbus(ban[0x1240:0x23C0]))

    img[b_abs : b_abs + len(ban)] = ban

    # Update DSi header hashes if hybrid/TWL ROM
    if unitcode & 2:
        img[hdr_off + 0x33C : hdr_off + 0x350] = hmac.new(TWL_HMAC_KEY, bytes(ban), hashlib.sha1).digest()
        if img[hdr_off + 0xF80 : hdr_off + 0xF82] == b"\x00\x01" and img[hdr_off + 0xFEB] == 0:
            img[hdr_off + 0xFEC : hdr_off + 0x1000] = hashlib.sha1(bytes(img[hdr_off : hdr_off + 0xE00])).digest()

    changed = 0
    for addr, (bi, psz) in block_map.items():
        new_chunk = bytes(img[addr - base_addr : addr - base_addr + psz])
        old_chunk = bytes(uf2[bi * 512 + 32 : bi * 512 + 32 + psz])
        if new_chunk != old_chunk:
            uf2[bi * 512 + 32 : bi * 512 + 32 + psz] = new_chunk
            changed += 1

    return bytes(uf2), changed


def main() -> int:
    ap = argparse.ArgumentParser(description="Patch 3DS/DSi cartridge icon & title directly inside a DSpico Hybrid UF2.")
    ap.add_argument("input_uf2", type=pathlib.Path, help="Input DSpico Hybrid .uf2 file")
    ap.add_argument("output_uf2", type=pathlib.Path, help="Output patched .uf2 file")
    ap.add_argument("--icon", type=pathlib.Path, required=True, help="32x32 4-bit (16-color) BMP icon (e.g. icon_dark.bmp)")
    ap.add_argument("--title", default="Nintendo DS\\nDS Y Launcher", help="Banner title (use \\n for new lines, up to 3 lines)")
    args = ap.parse_args()

    title_text = args.title.replace("\\n", "\n")
    tiles, pal = load_4bpp_bmp(args.icon)
    patched, changed = patch_uf2(args.input_uf2.read_bytes(), tiles, pal, title_text)
    args.output_uf2.write_bytes(patched)
    print(f"Patched {args.output_uf2} ({len(patched)} bytes, {changed} UF2 blocks updated).")
    return 0


if __name__ == "__main__":
    sys.exit(main())
