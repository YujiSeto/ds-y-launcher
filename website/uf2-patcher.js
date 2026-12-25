/*
 * DSpico Hybrid UF2 — 3DS / DSi Cartridge Icon & Title Patcher
 * 100% client-side, zero dependencies, pure JavaScript (works in browsers & Node.js).
 *
 * Patches the unencrypted Nintendo DS banner inside a DSpico Hybrid .uf2:
 *   - 32x32 4bpp tiled icon (512 bytes) + 16-color RGB555 palette (32 bytes)
 *   - Multi-language UTF-16LE title slots (up to 3 lines)
 *   - Banner CRC-16/MODBUS (all version slots)
 *   - DSi Extended Header HMAC-SHA1 (hmac_icon_title @ 0x33C)
 *   - Dummy no$gba SHA-1 header digest (@ 0xFEC) when present
 *
 * Leaves ARM9/ARM7 code, Blowfish keys, DLDI, RP2040 firmware, and ntrboot untouched.
 */
(function (root, factory) {
  if (typeof module === "object" && module.exports) {
    module.exports = factory();
  } else {
    root.DSpicoUF2Patcher = factory();
  }
})(typeof self !== "undefined" ? self : this, function () {
  "use strict";

  const UF2_MAGIC_START0 = 0x0a324655;
  const UF2_MAGIC_START1 = 0x9e5d5157;
  const UF2_MAGIC_END = 0x0ab16f30;
  const NDS_LOGO_PREFIX = new Uint8Array([
    0x24, 0xff, 0xae, 0x51, 0x69, 0x9a, 0xa2, 0x21,
    0x3d, 0x84, 0x82, 0x0a, 0x84, 0xe4, 0x09, 0xad,
  ]);

  // Public TWL/DSi HMAC-SHA1 key used by ndstool for DSi header section hashes.
  const TWL_HMAC_KEY = new Uint8Array([
    0x21, 0x06, 0xc0, 0xde, 0xba, 0x98, 0xce, 0x3f, 0xa6, 0x92, 0xe3, 0x9d, 0x46, 0xf2, 0xed, 0x01,
    0x76, 0xe3, 0xcc, 0x08, 0x56, 0x23, 0x63, 0xfa, 0xca, 0xd4, 0xec, 0xdf, 0x9a, 0x62, 0x78, 0x34,
    0x8f, 0x6d, 0x63, 0x3c, 0xfe, 0x22, 0xca, 0x92, 0x20, 0x88, 0x97, 0x23, 0xd2, 0xcf, 0xae, 0xc2,
    0x32, 0x67, 0x8d, 0xfe, 0xca, 0x83, 0x64, 0x98, 0xac, 0xfd, 0x3e, 0x37, 0x87, 0x46, 0x58, 0x24,
  ]);

  // Exact 544-byte (512 tile bytes + 32 RGB555 palette bytes) presets from icon_dark.bmp & icon.bmp
  const PRESET_B64 = {
    dark:
      "IiIiIhIRERESEREREhERERIRERESERF2EhERdxIREXciIiIiEREREREREREREREREREREXd3d3d3d3d3ERERESIiIiIRERERERERERERERERERERd2cREXd3ERERdxERIiIiMhERETERERExERERMRERETERERExERERMRERETESERF3EhERdxIREXcSERF3EhERdxIREXcSERF2EhERERERERERERERERERERERERERERERd3d3d3d3d3cREREREXcRERF3ERERdxEREXcRERF3ERF3dxERd2cRERERERERERExERERMRERETERERExERERMRERETERERExERERMRIRERESEREREhERERIRERESEREREhERERIRERESERERERERERERursREbu7ERG7ERERuxEREbsRERG7ERERuxERERERu7u7u7u7u7sRERERERERERERERERERERERERERERETGrERExuxERMbsRETG7ERExuxERMbsRETG7ERExEhERERIRERESEREREhERERIRERESEREREhERETIzMzMREbsRERG7uxERursRERERERERERERERERERERMzMzMxERERG7u7u7u7u7uxEREREREREREREREREREREzMzMzuxERMbsRETGrERExERERMRERETERERExERERMTMzMzMAAEIMpBghCIQUByWLNQ9KxhytPdVevXtCDEIMQgxCDA==",
    light:
      "IiIiIhIRERESEREREhERERIRERESERF2EhERdxIREXciIiIiEREREREREREREREREREREXd3d3d3d3d3ERERESIiIiIRERERERERERERERERERERd2cREXd3ERERdxERIiIiMhERETERERExERERMRERETERERExERERMRERETESERF3EhERdxIREXcSERF3EhERdxIREXcSERF2EhERERERERERERERERERERERERERERERd3d3d3d3d3cREREREXcRERF3ERERdxEREXcRERF3ERF3dxERd2cRERERERERERExERERMRERETERERExERERMRERETERERExERERMRIRERESEREREhERERIRERESEREREhERERIRERESERERERERERERursREbu7ERG7ERERuxEREbsRERG7ERERuxERERERu7u7u7u7u7sRERERERERERERERERERERERERERERETGrERExuxERMbsRETG7ERExuxERMbsRETG7ERExEhERERIRERESEREREhERERIRERESEREREhERETIzMzMREbsRERG7uxERursRERERERERERERERERERERMzMzMxERERG7u7u7u7u7uxEREREREREREREREREREREzMzMzuxERMbsRETGrERExERERMRERETERERExERERMTMzMzMAAP9/3nucd917enP3ZpNWm3fVXs5B5yD/f/9//3//fw==",
  };

  function b64ToBytes(b64) {
    if (typeof Buffer !== "undefined") {
      return new Uint8Array(Buffer.from(b64, "base64"));
    }
    const bin = atob(b64);
    const out = new Uint8Array(bin.length);
    for (let i = 0; i < bin.length; i++) out[i] = bin.charCodeAt(i);
    return out;
  }

  function getPresetIcon(name) {
    const b64 = PRESET_B64[name];
    if (!b64) throw new Error("Unknown icon preset: " + name);
    const raw = b64ToBytes(b64);
    return {
      tiles: raw.slice(0, 512),
      palette: raw.slice(512, 544),
    };
  }

  // CRC-16/MODBUS (polynomial 0xA001, init 0xFFFF)
  function crc16Modbus(bytes, start, end) {
    let crc = 0xffff;
    const s = start || 0;
    const e = end !== undefined ? end : bytes.length;
    for (let i = s; i < e; i++) {
      crc ^= bytes[i];
      for (let b = 0; b < 8; b++) {
        crc = (crc & 1) ? ((crc >>> 1) ^ 0xa001) : (crc >>> 1);
      }
    }
    return crc & 0xffff;
  }

  // Pure synchronous SHA-1 (FIPS 180-4) — works everywhere including file:// and Node.js
  function sha1(bytes) {
    const len = bytes.length;
    const bitLenHi = Math.floor((len * 8) / 0x100000000);
    const bitLenLo = (len * 8) >>> 0;
    const paddedLen = ((len + 9 + 63) >> 6) << 6;
    const buf = new Uint8Array(paddedLen);
    buf.set(bytes);
    buf[len] = 0x80;
    const dv = new DataView(buf.buffer);
    dv.setUint32(paddedLen - 8, bitLenHi, false);
    dv.setUint32(paddedLen - 4, bitLenLo, false);

    let h0 = 0x67452301;
    let h1 = 0xefcdab89;
    let h2 = 0x98badcfe;
    let h3 = 0x10325476;
    let h4 = 0xc3d2e1f0;
    const w = new Uint32Array(80);

    for (let off = 0; off < paddedLen; off += 64) {
      for (let i = 0; i < 16; i++) w[i] = dv.getUint32(off + i * 4, false);
      for (let i = 16; i < 80; i++) {
        const v = w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16];
        w[i] = ((v << 1) | (v >>> 31)) >>> 0;
      }

      let a = h0, b = h1, c = h2, d = h3, e = h4;
      for (let i = 0; i < 80; i++) {
        let f, k;
        if (i < 20) {
          f = (b & c) | (~b & d);
          k = 0x5a827999;
        } else if (i < 40) {
          f = b ^ c ^ d;
          k = 0x6ed9eba1;
        } else if (i < 60) {
          f = (b & c) | (b & d) | (c & d);
          k = 0x8f1bbcdc;
        } else {
          f = b ^ c ^ d;
          k = 0xca62c1d6;
        }
        const temp = ((((a << 5) | (a >>> 27)) >>> 0) + f + e + k + w[i]) >>> 0;
        e = d;
        d = c;
        c = ((b << 30) | (b >>> 2)) >>> 0;
        b = a;
        a = temp;
      }
      h0 = (h0 + a) >>> 0;
      h1 = (h1 + b) >>> 0;
      h2 = (h2 + c) >>> 0;
      h3 = (h3 + d) >>> 0;
      h4 = (h4 + e) >>> 0;
    }

    const out = new Uint8Array(20);
    const odv = new DataView(out.buffer);
    odv.setUint32(0, h0, false);
    odv.setUint32(4, h1, false);
    odv.setUint32(8, h2, false);
    odv.setUint32(12, h3, false);
    odv.setUint32(16, h4, false);
    return out;
  }

  function hmacSha1(key, msg) {
    let k = key;
    if (k.length > 64) k = sha1(k);
    const block = new Uint8Array(64);
    block.set(k);
    const ipad = new Uint8Array(64 + msg.length);
    for (let i = 0; i < 64; i++) ipad[i] = block[i] ^ 0x36;
    ipad.set(msg, 64);
    const inner = sha1(ipad);
    const opad = new Uint8Array(64 + 20);
    for (let i = 0; i < 64; i++) opad[i] = block[i] ^ 0x5c;
    opad.set(inner, 64);
    return sha1(opad);
  }

  function readU16(buf, off) {
    return buf[off] | (buf[off + 1] << 8);
  }
  function writeU16(buf, off, v) {
    buf[off] = v & 0xff;
    buf[off + 1] = (v >>> 8) & 0xff;
  }
  function readU32(buf, off) {
    return (buf[off] | (buf[off + 1] << 8) | (buf[off + 2] << 16) | (buf[off + 3] << 24)) >>> 0;
  }

  function decodeUtf16Le(buf, off, byteLen) {
    let s = "";
    for (let i = 0; i < byteLen; i += 2) {
      const ch = readU16(buf, off + i);
      if (ch === 0) break;
      s += String.fromCharCode(ch);
    }
    return s;
  }

  function encodeUtf16Le(str, maxBytes) {
    const clean = String(str || "").replace(/\r\n/g, "\n");
    const maxChars = Math.floor(maxBytes / 2) - 1;
    const n = Math.min(clean.length, maxChars);
    const out = new Uint8Array(maxBytes);
    for (let i = 0; i < n; i++) {
      writeU16(out, i * 2, clean.charCodeAt(i));
    }
    return out;
  }

  function parseUf2ToFlash(uf2Bytes) {
    if (!(uf2Bytes instanceof Uint8Array)) uf2Bytes = new Uint8Array(uf2Bytes);
    if (uf2Bytes.length < 512 || uf2Bytes.length % 512 !== 0) {
      throw new Error("INVALID_UF2_SIZE");
    }
    const nblocks = uf2Bytes.length / 512;
    let baseAddr = 0xffffffff;
    let maxEnd = 0;
    const blocks = [];

    for (let i = 0; i < nblocks; i++) {
      const off = i * 512;
      const m0 = readU32(uf2Bytes, off);
      const m1 = readU32(uf2Bytes, off + 4);
      const targetAddr = readU32(uf2Bytes, off + 12);
      const payloadSize = readU32(uf2Bytes, off + 16);
      const m2 = readU32(uf2Bytes, off + 508);
      if (m0 !== UF2_MAGIC_START0 || m1 !== UF2_MAGIC_START1 || m2 !== UF2_MAGIC_END) {
        throw new Error("INVALID_UF2_MAGIC");
      }
      if (payloadSize > 476) throw new Error("INVALID_UF2_PAYLOAD");
      if (targetAddr < baseAddr) baseAddr = targetAddr;
      if (targetAddr + payloadSize > maxEnd) maxEnd = targetAddr + payloadSize;
      blocks.push({ index: i, off, targetAddr, payloadSize });
    }

    const img = new Uint8Array(maxEnd - baseAddr);
    for (let i = 0; i < blocks.length; i++) {
      const b = blocks[i];
      img.set(uf2Bytes.subarray(b.off + 32, b.off + 32 + b.payloadSize), b.targetAddr - baseAddr);
    }

    // Find all embedded Nintendo DS ROMs via Nintendo logo + logo CRC (0xCF56)
    const roms = [];
    const limit = img.length - 0x200;
    for (let pos = 0xc0; pos <= limit; pos++) {
      if (img[pos] !== NDS_LOGO_PREFIX[0]) continue;
      let match = true;
      for (let j = 1; j < NDS_LOGO_PREFIX.length; j++) {
        if (img[pos + j] !== NDS_LOGO_PREFIX[j]) {
          match = false;
          break;
        }
      }
      if (!match) continue;
      const hdrOff = pos - 0xc0;
      if (readU16(img, hdrOff + 0x15c) === 0xcf56) {
        let code = "";
        for (let k = 0; k < 4; k++) code += String.fromCharCode(img[hdrOff + 12 + k]);
        let title = "";
        for (let k = 0; k < 12; k++) {
          const c = img[hdrOff + k];
          if (c === 0) break;
          title += String.fromCharCode(c);
        }
        roms.push({
          hdrOff,
          code,
          title,
          unitcode: img[hdrOff + 0x12],
          bannerOff: readU32(img, hdrOff + 0x68),
        });
      }
    }

    return { uf2Bytes, blocks, baseAddr, img, roms };
  }

  function inspectUf2(uf2Bytes) {
    const parsed = parseUf2ToFlash(uf2Bytes);
    if (parsed.roms.length === 0) {
      return { ok: false, reason: "NO_NDS_ROM" };
    }
    const hasWrfu =
      parsed.roms.length > 1 ||
      parsed.roms.some((r) => /wrfu/i.test(r.title) || /^wrf/i.test(r.code));
    if (hasWrfu) {
      return { ok: false, reason: "WRFUXXED_DETECTED", romCount: parsed.roms.length };
    }

    const rom = parsed.roms[0];
    if (!rom.bannerOff || rom.hdrOff + rom.bannerOff + 0x840 > parsed.img.length) {
      return { ok: false, reason: "NO_BANNER" };
    }
    const bAbs = rom.hdrOff + rom.bannerOff;
    const bannerVer = readU16(parsed.img, bAbs);
    const currentTitle = decodeUtf16Le(parsed.img, bAbs + 0x340, 0x100);
    const tiles = parsed.img.slice(bAbs + 0x20, bAbs + 0x220);
    const palette = parsed.img.slice(bAbs + 0x220, bAbs + 0x240);

    return {
      ok: true,
      code: rom.code,
      unitcode: rom.unitcode,
      isDsiHybrid: (rom.unitcode & 2) !== 0,
      bannerVer,
      currentTitle,
      tiles,
      palette,
      blockCount: parsed.blocks.length,
    };
  }

  function patchUf2Banner(uf2Bytes, opts) {
    const parsed = parseUf2ToFlash(uf2Bytes);
    if (parsed.roms.length === 0) throw new Error("NO_NDS_ROM");
    const hasWrfu =
      parsed.roms.length > 1 ||
      parsed.roms.some((r) => /wrfu/i.test(r.title) || /^wrf/i.test(r.code));
    if (hasWrfu) throw new Error("WRFUXXED_DETECTED");

    const rom = parsed.roms[0];
    const hdrOff = rom.hdrOff;
    const bAbs = hdrOff + rom.bannerOff;
    const img = parsed.img;

    const bVer = readU16(img, bAbs);
    const langCount = bVer === 0x0003 || bVer === 0x0103 ? 8 : bVer === 0x0002 ? 7 : 6;
    const defaultSize =
      bVer === 0x0103 ? 0x23c0 : 0x840 + 0x100 * Math.max(0, Math.min(bVer, 3) - 1);
    let bSize = (rom.unitcode & 2) !== 0 ? readU32(img, hdrOff + 0x208) : defaultSize;
    if (bSize < 0x840) bSize = defaultSize;

    const ban = img.slice(bAbs, bAbs + bSize);
    if (opts.tiles.length !== 512 || opts.palette.length !== 32) {
      throw new Error("INVALID_ICON_DATA");
    }

    ban.set(opts.tiles, 0x20);
    ban.set(opts.palette, 0x220);

    const encTitle = encodeUtf16Le(opts.title, 0x100);
    for (let lang = 0; lang < langCount; lang++) {
      ban.set(encTitle, 0x240 + lang * 0x100);
    }

    writeU16(ban, 0x02, crc16Modbus(ban, 0x20, 0x840));
    if (bVer >= 0x0002 && ban.length >= 0x940) {
      writeU16(ban, 0x04, crc16Modbus(ban, 0x20, 0x940));
    }
    if (bVer >= 0x0003 && ban.length >= 0x0a40) {
      writeU16(ban, 0x06, crc16Modbus(ban, 0x20, 0x0a40));
    }
    if (bVer === 0x0103 && ban.length >= 0x23c0) {
      writeU16(ban, 0x08, crc16Modbus(ban, 0x1240, 0x23c0));
    }

    img.set(ban, bAbs);

    // Update DSi Extended Header hashes if TWL/Hybrid ROM
    if ((rom.unitcode & 2) !== 0) {
      const hmacDigest = hmacSha1(TWL_HMAC_KEY, ban);
      img.set(hmacDigest, hdrOff + 0x33c);
      if (img[hdrOff + 0xf80] === 0x00 && img[hdrOff + 0xf81] === 0x01 && img[hdrOff + 0xfeb] === 0x00) {
        const hdrDigest = sha1(img.subarray(hdrOff, hdrOff + 0x0e00));
        img.set(hdrDigest, hdrOff + 0xfec);
      }
    }

    // Write back ONLY modified bytes into a copy of the original UF2 blocks
    const out = new Uint8Array(parsed.uf2Bytes);
    let patchedBlocks = 0;
    for (let i = 0; i < parsed.blocks.length; i++) {
      const b = parsed.blocks[i];
      const srcStart = b.targetAddr - parsed.baseAddr;
      const dstStart = b.off + 32;
      let diff = false;
      for (let j = 0; j < b.payloadSize; j++) {
        if (out[dstStart + j] !== img[srcStart + j]) {
          out[dstStart + j] = img[srcStart + j];
          diff = true;
        }
      }
      if (diff) patchedBlocks++;
    }

    return {
      uf2: out,
      patchedBlocks,
      bannerCrc: readU16(ban, 0x02),
    };
  }

  // Decode 4bpp NDS icon + RGB555 palette into 32x32 RGBA Uint8ClampedArray (for canvas preview)
  function ndsIconToRgba(tiles, palette) {
    const palRgb = [];
    for (let i = 0; i < 16; i++) {
      const c = readU16(palette, i * 2);
      const r5 = c & 0x1f;
      const g5 = (c >>> 5) & 0x1f;
      const b5 = (c >>> 10) & 0x1f;
      palRgb.push([
        (r5 << 3) | (r5 >>> 2),
        (g5 << 3) | (g5 >>> 2),
        (b5 << 3) | (b5 >>> 2),
        i === 0 ? 0 : 255,
      ]);
    }
    const rgba = new Uint8ClampedArray(32 * 32 * 4);
    let idx = 0;
    for (let tr = 0; tr < 4; tr++) {
      for (let tc = 0; tc < 4; tc++) {
        for (let ty = 0; ty < 8; ty++) {
          for (let tx = 0; tx < 8; tx += 2) {
            const byte = tiles[idx++];
            const p0 = byte & 0x0f;
            const p1 = (byte >>> 4) & 0x0f;
            const y = tr * 8 + ty;
            const x0 = tc * 8 + tx;
            const o0 = (y * 32 + x0) * 4;
            const o1 = (y * 32 + x0 + 1) * 4;
            const c0 = palRgb[p0];
            const c1 = palRgb[p1];
            rgba[o0] = c0[0]; rgba[o0 + 1] = c0[1]; rgba[o0 + 2] = c0[2]; rgba[o0 + 3] = c0[3];
            rgba[o1] = c1[0]; rgba[o1 + 1] = c1[1]; rgba[o1 + 2] = c1[2]; rgba[o1 + 3] = c1[3];
          }
        }
      }
    }
    return rgba;
  }

  // Convert 32x32 RGBA pixel buffer into NDS 4bpp tiles + 16-color RGB555 palette
  // Index 0 is strictly reserved for transparent pixels (alpha < 128).
  // Opaque pixels are quantized into at most 15 RGB555 colors via median-cut.
  function rgbaToNdsIcon(rgba) {
    const pixels = new Array(1024);
    const uniqueMap = new Map();

    for (let i = 0; i < 1024; i++) {
      const r = rgba[i * 4];
      const g = rgba[i * 4 + 1];
      const b = rgba[i * 4 + 2];
      const a = rgba[i * 4 + 3];
      if (a < 128) {
        pixels[i] = null;
        continue;
      }
      const r5 = r >>> 3;
      const g5 = g >>> 3;
      const b5 = b >>> 3;
      const rgb15 = r5 | (g5 << 5) | (b5 << 10);
      pixels[i] = [r5, g5, b5, rgb15];
      const entry = uniqueMap.get(rgb15);
      if (entry) entry.count++;
      else uniqueMap.set(rgb15, { r: r5, g: g5, b: b5, rgb15, count: 1 });
    }

    let chosen = [];
    const uniqueColors = Array.from(uniqueMap.values());
    if (uniqueColors.length <= 15) {
      chosen = uniqueColors.map((c) => [c.r, c.g, c.b, c.rgb15]);
    } else {
      // Weighted median-cut in 5-bit RGB space down to 15 boxes
      const boxes = [uniqueColors];
      while (boxes.length < 15) {
        let bestIdx = -1;
        let bestScore = -1;
        let bestAxis = "r";
        for (let i = 0; i < boxes.length; i++) {
          const box = boxes[i];
          if (box.length <= 1) continue;
          let rMin = 31, rMax = 0, gMin = 31, gMax = 0, bMin = 31, bMax = 0, total = 0;
          for (let j = 0; j < box.length; j++) {
            const c = box[j];
            if (c.r < rMin) rMin = c.r;
            if (c.r > rMax) rMax = c.r;
            if (c.g < gMin) gMin = c.g;
            if (c.g > gMax) gMax = c.g;
            if (c.b < bMin) bMin = c.b;
            if (c.b > bMax) bMax = c.b;
            total += c.count;
          }
          const rSpan = rMax - rMin;
          const gSpan = gMax - gMin;
          const bSpan = bMax - bMin;
          const span = Math.max(rSpan, gSpan, bSpan);
          const score = span * Math.sqrt(total);
          if (score > bestScore) {
            bestScore = score;
            bestIdx = i;
            bestAxis = gSpan >= rSpan && gSpan >= bSpan ? "g" : rSpan >= bSpan ? "r" : "b";
          }
        }
        if (bestIdx === -1) break;
        const box = boxes.splice(bestIdx, 1)[0];
        box.sort((a, c) => a[bestAxis] - c[bestAxis]);
        let half = 0;
        for (let j = 0; j < box.length; j++) half += box[j].count;
        half /= 2;
        let acc = 0;
        let split = 1;
        for (let j = 0; j < box.length - 1; j++) {
          acc += box[j].count;
          if (acc >= half) {
            split = j + 1;
            break;
          }
        }
        boxes.push(box.slice(0, split), box.slice(split));
      }

      for (let i = 0; i < boxes.length; i++) {
        const box = boxes[i];
        let sr = 0, sg = 0, sb = 0, sc = 0;
        for (let j = 0; j < box.length; j++) {
          sr += box[j].r * box[j].count;
          sg += box[j].g * box[j].count;
          sb += box[j].b * box[j].count;
          sc += box[j].count;
        }
        const r5 = Math.round(sr / sc) & 0x1f;
        const g5 = Math.round(sg / sc) & 0x1f;
        const b5 = Math.round(sb / sc) & 0x1f;
        chosen.push([r5, g5, b5, r5 | (g5 << 5) | (b5 << 10)]);
      }
    }

    const palette = new Uint8Array(32);
    writeU16(palette, 0, 0x0000);
    for (let i = 0; i < chosen.length && i < 15; i++) {
      writeU16(palette, (i + 1) * 2, chosen[i][3]);
    }

    // Map each pixel to nearest palette entry (1..15) or 0 for transparent
    const indexed = new Uint8Array(1024);
    for (let i = 0; i < 1024; i++) {
      const p = pixels[i];
      if (!p) {
        indexed[i] = 0;
        continue;
      }
      let bestI = 1;
      let bestDist = 1e9;
      for (let j = 0; j < chosen.length; j++) {
        const c = chosen[j];
        const dr = p[0] - c[0];
        const dg = p[1] - c[1];
        const db = p[2] - c[2];
        const dist = dr * dr * 2 + dg * dg * 4 + db * db;
        if (dist < bestDist) {
          bestDist = dist;
          bestI = j + 1;
        }
      }
      indexed[i] = bestI;
    }

    // Pack into 4x4 NDS 4bpp tiles
    const tiles = new Uint8Array(512);
    let out = 0;
    for (let tr = 0; tr < 4; tr++) {
      for (let tc = 0; tc < 4; tc++) {
        for (let ty = 0; ty < 8; ty++) {
          for (let tx = 0; tx < 8; tx += 2) {
            const p0 = indexed[(tr * 8 + ty) * 32 + (tc * 8 + tx)];
            const p1 = indexed[(tr * 8 + ty) * 32 + (tc * 8 + tx + 1)];
            tiles[out++] = ((p1 & 0x0f) << 4) | (p0 & 0x0f);
          }
        }
      }
    }
    return { tiles, palette };
  }

  return {
    getPresetIcon,
    inspectUf2,
    patchUf2Banner,
    ndsIconToRgba,
    rgbaToNdsIcon,
    crc16Modbus,
    sha1,
    hmacSha1,
  };
});
