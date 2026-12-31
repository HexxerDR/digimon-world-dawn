"""Compare every linked module (build/link/build/*.bin) with the original module (extract/modules/*.bin).
Prints per module: size, differing bytes, first differing address, and the delinks unit that holds it.
Writes logs/modcmp_<tag>.json with the differing ranges (addresses only, no bytes).

usage: python modcmp.py [tag]
"""
import bisect
import json
import re
import sys
from pathlib import Path

from paths import EXTRACT, MODULES, WORK as HERE

CFGDIR = HERE / "config/usa/arm9"


def bases():
    out = {"arm9.bin": 0x02000000, "itcm.bin": 0x01FF8000, "dtcm.bin": 0x027E0000}
    cur = None
    for line in (EXTRACT / "arm9_overlays/overlays.yaml").read_text().splitlines():
        m = re.match(r"\s+- id: (\d+)", line)
        if m:
            cur = int(m.group(1))
        m = re.match(r"\s+base_address: (\d+)", line)
        if m and cur is not None:
            out[f"arm9_ov{cur:03d}.bin"] = int(m.group(1))
    return out


def module_cfg(name):
    if name == "arm9.bin":
        return CFGDIR
    if name in ("itcm.bin", "dtcm.bin"):
        return CFGDIR / name[:4]
    return CFGDIR / "overlays" / name[5:10]


def units(mdir):
    """(start, end, unit name, complete) from delinks.txt, all sections; gaps are reported as 'gap'."""
    out, cur, comp = [], None, False
    for line in (mdir / "delinks.txt").read_text().splitlines():
        if line and not line.startswith(" ") and line.endswith(":"):
            cur, comp = line[:-1], False
        elif line.strip() == "complete":
            comp = True
        else:
            m = re.match(r"\s+(\.\w+)\s+start:(0x[0-9a-f]+) end:(0x[0-9a-f]+)", line)
            if m and cur:
                out.append((int(m.group(2), 16), int(m.group(3), 16), cur, comp, m.group(1)))
    out.sort()
    return out


def unit_at(us, a):
    keys = [u[0] for u in us]
    i = bisect.bisect_right(keys, a) - 1
    if i >= 0 and us[i][0] <= a < us[i][1]:
        u = us[i]
        return f"{u[2]}{' (complete)' if u[3] else ''} {u[4]}"
    return "gap"


def diff_ranges(a, b):
    n = min(len(a), len(b))
    r, i = [], 0
    while i < n:
        if a[i] != b[i]:
            j = i
            while j < n and a[j] != b[j]:
                j += 1
            if r and i - r[-1][1] <= 8:
                r[-1][1] = j
            else:
                r.append([i, j])
            i = j
        else:
            i += 1
    return r


def main():
    tag = sys.argv[1] if len(sys.argv) > 1 else "run"
    bs = bases()
    report, all_ok = {}, True
    for orig in sorted(MODULES.glob("*.bin")):
        built = HERE / "link/build" / orig.name
        if not built.exists():
            print(f"{orig.name:16} NOT BUILT"); all_ok = False; continue
        a, b = built.read_bytes(), orig.read_bytes()
        if a == b:
            print(f"{orig.name:16} OK ({len(a)} bytes)")
            report[orig.name] = {"ok": True}
            continue
        all_ok = False
        r = diff_ranges(a, b)
        base = bs.get(orig.name, 0)
        us = units(module_cfg(orig.name))
        nbytes = sum(sum(1 for k in range(s, e) if a[k] != b[k]) for s, e in r)
        first = r[0][0] + base if r else base + min(len(a), len(b))
        print(f"{orig.name:16} DIFF size {len(a)} vs {len(b)} ({len(a) - len(b):+d}); {nbytes} bytes differ in "
              f"{len(r)} ranges; first at {first:#010x} in {unit_at(us, first)}")
        report[orig.name] = {"ok": False, "size_built": len(a), "size_orig": len(b),
                             "ranges": [[s + base, e + base, unit_at(us, s + base)] for s, e in r]}
    (HERE / "logs").mkdir(exist_ok=True)
    (HERE / "logs" / f"modcmp_{tag}.json").write_text(json.dumps(report, indent=1))
    print("ALL MODULES IDENTICAL" if all_ok else "MODULES DIFFER")
    return 0 if all_ok else 1


if __name__ == "__main__":
    sys.exit(main())
