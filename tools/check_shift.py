"""check_shift.py BASE SHIFTED: two folders of link_by_name.py (without and with --shift). Compares them word by word (sh3).
Every byte outside relocations must be equal; every relocated word must move by exactly the amount of the section its target lies in.
The target's section is found from the ADDRESS in the unshifted link (which equals the ROM), not from the symbol: so a name bound to
the wrong object shows up even where two objects touch."""
import bisect
import re
import sys
from collections import Counter, defaultdict
from pathlib import Path
from link_by_name import R                               # puts the paths of the rebuild in sys.path
import rbelf
from rbelf import Obj

MODS = {"arm9": "arm9.bin", "itcm": "itcm.bin", "dtcm": "dtcm.bin", **{f"ov{i:03d}": f"arm9_ov{i:03d}.bin" for i in range(18)}}
START = {"arm9": "ARM9_TEXT_START", "itcm": "ITCM_TEXT_START", "dtcm": "DTCM_DATA_START"}


def load(d):
    secs, cur = defaultdict(list), None                 # (object, section name) -> [(address, module)] in object order
    for l in open(d / "arm9.o.xMAP", encoding="latin-1"):
        if l.startswith("# ."):
            cur = l[3:].strip()
        m = re.match(r"  ([0-9A-F]{8}) ([0-9A-F]{8}) (\S+)\s+(\S+)\t\((\S+)\)", l)
        if m and cur in MODS and m.group(3) == m.group(4) and int(m.group(2), 16) == 0:
            secs[m.group(5), m.group(3)].append((int(m.group(1), 16), cur))
    g = {s.name: s.value for s in Obj(d / "arm9.o").syms if s.bind}
    lo = {m: g[START.get(m, f"OV{m[2:]}_TEXT_START")] if START.get(m, f"OV{m[2:]}_TEXT_START") in g else
          min(v for n, v in g.items() if re.match(rf"OV{m[2:]}_\w+_START$", n)) for m in MODS}
    return secs, lo, {m: (d / "build" / f).read_bytes() for m, f in MODS.items()}, g


def main():
    a, b = Path(sys.argv[1]), Path(sys.argv[2])
    A, B = load(a), load(b)
    place, objs, st, bad, out = {}, {}, Counter(), [], []
    for p in sorted(a.glob("*.o")):
        if p.name.startswith("arm9.o"):
            continue
        o = objs[p.name] = Obj(p)
        n = Counter()
        for k, s in enumerate(o.secs):
            if s["type"] in (1, 8) and s["flags"] & 2 and s["size"]:
                key = (p.name, s["name"])
                place[p.name, k] = (A[0][key][n[key]], B[0][key][n[key]], s["size"])
                n[key] += 1
        for (ob, sn), l in A[0].items():
            if ob == p.name and len(l) != n[ob, sn]:
                sys.exit(f"{ob} {sn}: {len(l)} places, {n[ob, sn]} sections")
    by = defaultdict(list)
    for (ob, k), ((x, m), (y, m2), z) in place.items():
        assert m == m2
        by[m].append((x, z, y - x, ob, k))
    for l in by.values():
        l.sort()
    glob = {s.name: (n, s) for n, o in objs.items() for s in o.syms if s.bind and s.shndx}

    def owner(m, v):
        l = by[m]
        i = bisect.bisect_right(l, (v, 1 << 40)) - 1
        return l[i] if i >= 0 and l[i][0] <= v < l[i][0] + l[i][1] else None
    for (ob, k), ((x, m), (y, _), z) in place.items():
        o = objs[ob]
        if o.secs[k]["type"] == 8:
            continue
        i, j = x - A[1][m], y - B[1][m]
        p, q = bytearray(A[2][m][i:i + z]), bytearray(B[2][m][j:j + z])
        rel = o.relas.get(k, [])
        for off, t, si, ad in rel:
            v0, blx = rbelf.decode(t, p[off:off + 4], x + off)
            v1, _ = rbelf.decode(t, q[off:off + 4], y + off)
            s = o.syms[si]
            d = (ob, s) if s.shndx else glob.get(s.name)
            st["references"] += 1
            if d is None:
                w = B[3][s.name] - A[3][s.name]            # 0 for a number; the way of the area for a name of the linker script
                st["to names of the linker script that move" if w else "to plain numbers"] += 1
                if v1 - v0 != w:
                    bad.append((ob, hex(x + off), s.name, "not moved like its name"))
                continue
            (sx, sm), (sy, _), sz = place[d[0], d[1].shndx]
            w = owner(sm, v0 & ~1 if t != 2 else v0)
            if w is None or w[3:] != (d[0], d[1].shndx):
                if not s.shndx:                             # into another file: never right. In its own file C may point past an
                    bad.append((ob, hex(x + off), s.name, hex(v0), "is not in the object of that name"))    # array (ends of stacks)
                out.append((ob, hex(x + off), s.name, hex(v0), "bound to", d[0], hex(sx), hex(sz), "address lies in", w and w[3]))
                w = (sx, sz, sy - sx)
            if (v1 - v0) & ~3 != w[2] & ~3 if blx else v1 - v0 != w[2]:
                bad.append((ob, hex(x + off), s.name, hex(v0), hex(v1), w[2]))
            st["moved"] += v0 != v1
        for off, *_ in rel:
            p[off:off + 4] = q[off:off + 4] = bytes(4)
        st["bytes outside references"] += z - 4 * len(rel)
        if p != q:
            bad.append((ob, k, "bytes differ"))
    print(dict(st), "sections that moved:", sum(1 for (x, m), (y, _), z in place.values() if x != y), "of", len(place))
    print("references whose address is not inside the object they are bound to:", len(out))
    for r in out:
        print("  ", *r)
    print("wrong:", len(bad), bad[:10])
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
