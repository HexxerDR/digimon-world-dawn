"""Compare a rebuilt ROM with the original: size, SHA-1, differing byte ranges, and which ROM region each range is in.

usage: python romcmp.py <rebuilt.nds> [original.nds] [--max N]
Prints offsets and region names only (no ROM bytes).
"""
import hashlib
import struct
import sys
from pathlib import Path

from paths import rom as original_rom

ORIG = original_rom()


def regions(rom):
    u32 = lambda o: struct.unpack_from("<I", rom, o)[0]
    r = [("header", 0, 0x4000)]
    names = [("arm9", 0x20, 0x2C), ("arm7", 0x30, 0x3C), ("fnt", 0x40, 0x44), ("fat", 0x48, 0x4C),
             ("arm9_ovt", 0x50, 0x54), ("arm7_ovt", 0x58, 0x5C)]
    for n, oo, so in names:
        o, s = u32(oo), u32(so)
        if s:
            r.append((n, o, o + s))
    bo = u32(0x68)
    if bo:
        r.append(("banner", bo, bo + 0x840))
    # overlays: FAT entries named by the arm9 overlay table
    fat_o, fat_s = u32(0x48), u32(0x4C)
    ovt_o, ovt_s = u32(0x50), u32(0x54)
    ov_files = {}
    for k in range(ovt_s // 32):
        ov_id = u32(ovt_o + k * 32)
        fid = u32(ovt_o + k * 32 + 24)
        ov_files[fid] = ov_id
    for fid in range(fat_s // 8):
        s, e = struct.unpack_from("<II", rom, fat_o + fid * 8)
        if e > s:
            r.append((f"ov{ov_files[fid]:03d}" if fid in ov_files else f"file#{fid}", s, e))
    r.append(("rom_size_field_end", u32(0x80), u32(0x80)))
    return sorted(r, key=lambda x: x[1])


def where(regs, off):
    hits = [n for n, s, e in regs if s <= off < e]
    if hits:
        return ",".join(hits)
    prev = max((x for x in regs if x[2] <= off), key=lambda x: x[2], default=None)
    return f"padding after {prev[0]}" if prev else "?"


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    mx = int(sys.argv[sys.argv.index("--max") + 1]) if "--max" in sys.argv else 40
    a = Path(args[0]).read_bytes()
    b = Path(args[1] if len(args) > 1 else ORIG).read_bytes()
    print(f"rebuilt  {len(a):>10} bytes sha1 {hashlib.sha1(a).hexdigest()}")
    print(f"original {len(b):>10} bytes sha1 {hashlib.sha1(b).hexdigest()}")
    if a == b:
        print("IDENTICAL"); return 0
    n = min(len(a), len(b))
    ranges, i = [], 0
    # fast scan in 64 KiB blocks
    blk = 1 << 16
    while i < n:
        if a[i:i + blk] == b[i:i + blk]:
            i += blk; continue
        end = min(i + blk, n)
        j = i
        while j < end:
            if a[j] != b[j]:
                k = j
                while k < n and a[k] != b[k]:
                    k += 1
                if ranges and j - ranges[-1][1] <= 16:
                    ranges[-1][1] = k
                else:
                    ranges.append([j, k])
                j = k
            else:
                j += 1
        i = end
    total = sum(e - s for s, e in ranges)
    regs = regions(b)
    print(f"{len(ranges)} differing ranges (gaps <=16 merged), ~{total} bytes in them; size differs: {len(a) != len(b)}")
    by_reg = {}
    for s, e in ranges:
        by_reg.setdefault(where(regs, s), []).append((s, e))
    for reg, lst in sorted(by_reg.items(), key=lambda x: x[1][0][0]):
        print(f"  {reg}: {len(lst)} ranges, {sum(e - s for s, e in lst)} bytes")
    for s, e in ranges[:mx]:
        print(f"  {s:#010x}-{e:#010x} ({e - s} bytes) in {where(regs, s)}")
    return 1


if __name__ == "__main__":
    sys.exit(main())
