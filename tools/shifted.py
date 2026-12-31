"""A shifted build: links the objects of the last `python rebuild_merged.py` once more with filler in between and packs a
ROM. It is a script of its own so that the matching build keeps every comparison it has. This one compares nothing with the ROM; it
reads build/link and writes only build/shifted/<name>.

usage: python shifted.py [--fill none|front:<bytes>|every[:<seed>]|every4[:<seed>]] [--name <folder>] [--no-rom] [--no-check]
  none         no filler, only without dsd's padding objects: must still give the matching build's modules
  front:0x800  one filler behind the secure area (the first 2 KB of the ROM have to stay where they are); everything behind it moves
  every:0      a filler in front of EVERY section of every object (32 to 224 bytes, multiples of 32); the seed changes the sizes
  every4:0     the same with 4 to 28 bytes, so that only what the objects ask for keeps an alignment
  --break absolute|overlay|neighbour    negative tests of the check: one reference is bound wrongly on purpose; the run must fail

The check compares the shifted link with the matching one, word by word, and does not trust the linker's symbols: the word in
the matching build (= the ROM) says which section of which file it points into, and it has to move by exactly what that section moved.
What an address alone does not decide is decided from the NAME IN THE C (merged/refs.json, written before anything is bound): names of the SDK's
linker script get their value from the layout, references into the shared overlay range their overlay from the name.
The checksum in the header at 0x6C (secure area) is NOT valid in such a ROM: it needs an ARM7 BIOS, and the original's two bytes
would be wrong. Emulators do not test it as far as known; a console does."""
import bisect
import json
import re
import shutil
import struct
import subprocess
import sys
from collections import Counter, defaultdict
from pathlib import Path

sys.dont_write_bytecode = True
import rbelf
from paths import COMPILERS, CONFIG, EXTRACT, TOOLS
import rebuild as RB
import rebuild_merged as RM
from rbelf import Obj, Sym

B = RB.B
SECURE = "arm9__arm9_02000086"                      # first 2 KB: fixed place, encrypted on the cartridge
FLAGS = {".text": (1, 6), ".version": (1, 6), ".rodata": (1, 2), ".data": (1, 3), ".bss": (8, 3)}
MODS = {"arm9": "arm9.bin", "itcm": "itcm.bin", "dtcm": "dtcm.bin", **{f"ov{i:03d}": f"arm9_ov{i:03d}.bin" for i in range(18)}}
SLOT = {f"ov{i:03d}": k for k, s in enumerate(RM.SLOT) for i in s}      # modules without an entry are always there
UP32 = lambda x: (x + 31) & ~31


# ---------------------------------------------------------------------------------------------------------------- link
def filler(path, name, sec, n):
    ty, fl = FLAGS[sec]
    RM.write_elf(path, 0, [(sec, ty, fl, n if ty == 8 else b"\xA5" * n, 1)],
                 [Sym("", 0, 0, 0, 0, 0), Sym("", 0, 0, 3, 0, 1), Sym(name, 0, n, 0x11, 0, 1)], {})


def rename_target(src, dst, pick, new):
    """negative tests: a copy of an object in which the undefined symbol that `pick` accepts has another name"""
    o = Obj(src)
    keep = [k for k, s in enumerate(o.secs) if s["type"] in (1, 8) and s["flags"] & 2]
    idx = {k: i + 1 for i, k in enumerate(keep)}
    syms = [s.copy(shndx=idx.get(s.shndx, s.shndx)) for s in o.syms]
    hit = [s for s in syms if s.shndx == 0 and pick(s.name)]
    assert len(hit) == 1, (src, [s.name for s in hit])
    print(f"  NEGATIVE TEST: {Path(src).name}: {hit[0].name} bound to {new}")
    hit[0].name = new
    RM.write_elf(dst, o.eflags, [(o.secs[k]["name"], o.secs[k]["type"], o.secs[k]["flags"],
                                  o.secs[k]["size"] if o.secs[k]["type"] == 8 else o.secs[k]["data"], o.secs[k]["align"]) for k in keep],
                 syms, {idx[k]: v for k, v in o.relas.items() if k in idx})


def link(d, fill, brk):
    mode, _, arg = fill.partition(":")
    arg = int(arg or "0", 0)
    lcf = (B / "arm9.lcf").read_text()
    objs = [l.strip().strip('"') for l in (B / "objects_rb2.txt").read_text().splitlines() if l.strip()]
    if "rb2_abs_" in lcf or not json.loads((RB.LOGS / "rb2_result.json").read_text())["modules_identical"]:
        sys.exit("run rebuild_merged.py first: it must end with ALL MODULES IDENTICAL and without absolute symbols")
    pad = [o for o in objs if Path(o).name.startswith("_dsd_gap")]
    objs = [o for o in objs if o not in pad]
    for p in pad:
        lcf = re.sub(r"        " + re.escape(Path(p).name) + r"\(\.\w+\)\n", "", lcf)
    out, k, cur, fills = [], 0, "", []
    for l in lcf.splitlines(True):
        h = re.match(r"    \.(\w+) : \{", l)
        cur = h.group(1) if h else cur
        m = re.match(r"        (\S+)\.o\((\.\w+)\)\s*$", l)
        if m and m.group(1) != SECURE and mode in ("every", "every4") or m and mode == "front" and not k and m.group(1) != SECURE:
            k += 1
            n = arg if mode == "front" else (32 if mode == "every" else 4) * (1 + (k * 5 + arg) % 7)
            if cur == "dtcm":                           # the stacks stand behind it
                n = 32 if mode == "every" else 4
            f = f"zfill_{k:04d}"
            filler(d / f"{f}.o", f, m.group(2), n)
            objs.append(str(d / f"{f}.o"))
            out.append(f"        {f}.o({m.group(2)})\n")
            fills.append(n)
        out.append(l)
    lcf = "".join(out)
    if brk:
        def swap(name, pick, new):
            i = next(i for i, o in enumerate(objs) if Path(o).name == name + ".o")
            t = d / f"{name}.o"
            rename_target(objs[i], t, pick, new)
            objs[i] = str(t)
        if brk == "absolute":
            swap("arm9__arm9_020c2ba4", lambda n: n == "SNDi_DecibelTable", "wrong_abs")
            lcf = lcf.replace("SECTIONS {\n", "SECTIONS {\n    wrong_abs = 0x020ee560;\n", 1)
        elif brk == "overlay":
            swap("ov02__ov02_02227e20", lambda n: n == "func_ov01_021FA900", "func_ov00_021FA900")
        elif brk == "neighbour":
            swap("arm9__arm9_02000800", lambda n: n == "SDK_STATIC_BSS_START", "data_02130840")
        else:
            sys.exit("--break: absolute, overlay or neighbour")
    (d / "build").mkdir()
    (d / "arm9.lcf").write_text(lcf)
    (d / "objs.txt").write_text("".join(f'"{x}"\n' for x in objs))
    exe = COMPILERS / RB.arg("--linker", "2.0/sp1p2") / "mwldarm.exe"
    p = subprocess.run([str(exe), "-proc", "arm946e", "-nostdlib", "-interworking", "-msgstyle", "gcc", "-map", "closure,unused", "-m", "_start",
                        "@objs.txt", "arm9.lcf", "-o", "arm9.o"], cwd=d, capture_output=True, text=True, stdin=subprocess.DEVNULL)
    (d / "link.log").write_text(p.stdout + p.stderr)
    if p.returncode or not (d / "arm9.o").exists() or p.stdout + p.stderr:
        sys.exit(f"LINK FAILED OR WARNED:\n{(p.stdout + p.stderr)[:3000]}")
    print(f"  linked: {len(objs) - len(fills)} objects, {len(fills)} fillers with {sum(fills)} bytes; {len(pad)} padding objects left out")
    return objs


# --------------------------------------------------------------------------------------------------------------- check
class Layout:
    """where every section of every object stands, from the linker's map"""
    def __init__(self, d, elf, objs):
        self.bin = {m: (d / "build" / f).read_bytes() for m, f in MODS.items()}
        self.glob = {s.name: s.value for s in Obj(elf).syms if s.bind and s.name}
        secs, cur = defaultdict(list), None
        for l in open(str(elf) + ".xMAP", encoding="latin-1"):
            if l.startswith("# .") or l.startswith("# Memory"):
                cur = l[3:].strip() if l[3:].strip() in MODS else None
            m = cur and re.match(r"  ([0-9A-F]{8}) 00000000 (\S+)\s+(\S+)\t\((\S+)\)", l)
            if m and m.group(2) == m.group(3):
                secs[m.group(4), m.group(2)].append((int(m.group(1), 16), cur))
        self.at, self.list, seen = {}, defaultdict(list), Counter()
        for n, o in objs.items():
            for k, s in enumerate(o.secs):
                if s["type"] in (1, 8) and s["flags"] & 2 and s["size"]:
                    pl = secs.get((n, s["name"]), [])
                    i = seen[n, s["name"]]
                    seen[n, s["name"]] += 1
                    if i >= len(pl):
                        sys.exit(f"map: {n} {s['name']} number {i} not found")
                    self.at[n, k] = (pl[i][1], pl[i][0])
                    self.list[pl[i][1]].append((pl[i][0], s["size"], n, k))
        for m in self.list:
            self.list[m].sort()
        self.base = {m: self.glob["ARM9_TEXT_START" if m == "arm9" else "ITCM_TEXT_START" if m == "itcm" else "DTCM_DATA_START"] if m[:2] != "ov"
                     else min(self.glob[x] for x in (f"{m.upper()}_{y}_START" for y in ("TEXT", "RODATA", "CTOR", "DATA", "BSS")) if x in self.glob) for m in MODS}

    def word(self, m, a):
        return self.bin[m][a - self.base[m]:a - self.base[m] + 4]

    def held(self, m, a):
        l = self.list[m]
        i = bisect.bisect_right(l, (a, 1 << 40)) - 1
        return l[i] if i >= 0 and l[i][0] <= a < l[i][0] + l[i][1] else None


def sdk_values(L, objs, numbers):
    """the names of the SDK's linker script, calculated from where the sections stand (not from the linker's symbols)"""
    end = lambda m, kinds: max((a + z for a, z, n, k in L.list[m] if objs[n].secs[k]["name"] in kinds), default=L.base[m])
    data = UP32(end("arm9", (".data",)))
    copies = len(L.bin["itcm"]) + len(L.bin["dtcm"])
    v = {"SDK_OVERLAY_DIGEST": data, "SDK_OVERLAY_DIGEST_END": data, "SDK_STATIC_BSS_START": data, "SDK_AUTOLOAD_START": data,
         "SDK_STATIC_BSS_END": UP32(end("arm9", (".bss",))), "SDK_AUTOLOAD_LIST": data + copies, "SDK_AUTOLOAD_LIST_END": data + copies + 24,
         "SDK_AUTOLOAD_DTCM_START": 0x027E0000, "SDK_SECTION_ARENA_ITCM_START": UP32(end("itcm", FLAGS)),
         "SDK_SECTION_ARENA_DTCM_START": UP32(UP32(end("dtcm", (".data",))) + sum(z for a, z, n, k in L.list["dtcm"] if objs[n].secs[k]["name"] == ".bss")),
         "SDK_MAIN_ARENA_LO": max(UP32(end(m, FLAGS)) for m in L.list if m[:2] == "ov"),
         "ARM9_CTOR_START": (end("arm9", (".rodata",)) + 3) & ~3}
    v.update(numbers)
    return v


def check(d, listed):
    names = json.loads((RM.OUT / "refs.json").read_text())
    BIND = json.loads((CONFIG / "bindings.json").read_text(encoding="utf-8"))
    numbers = {n: int(v, 16) for n, (v, _) in BIND["constants"].items() if re.match(r"0x[0-9A-Fa-f]+$", v)}
    by_reading = {(f, n): e for f, l in BIND["overlays"].items() for n, e in l.items()}
    file_of = {f"{e['bin']}__{e['id']}.o": e["file"] for e in json.loads((CONFIG / "files.json").read_text())["files"]}
    objs = {Path(o).name: Obj(o) for o in listed if not Path(o).name.startswith("zfill_")}
    fills = {Path(o).name: Obj(o) for o in listed if Path(o).name.startswith("zfill_")}
    X, Y = Layout(B, B / "arm9.o", objs), Layout(d, d / "arm9.o", {**objs, **fills})
    vx, vy = sdk_values(X, objs, numbers), sdk_values(Y, {**objs, **fills}, numbers)
    bad, stat, moved, reading, ends, blind = [], Counter(), Counter(), set(), [], 0
    # where the linker finds each global name: the section must be the one the address means. That tells two overlays apart even
    # where both would give the same address in this link
    where = {s.name: (n, s.shndx) for n, o in objs.items() for s in o.syms if s.bind and s.shndx and s.name}
    still = Counter()
    # what the C of each overlay calls a place: the raw objects' own global names
    cdef = defaultdict(set)
    for u, m in ((f"{e['bin']}__{e['id']}", e["bin"]) for e in json.loads((CONFIG / "files.json").read_text())["files"]):
        for s in Obj(RM.OUT / "obj" / f"{u}.o").syms if m[:2] == "ov" else []:
            if s.bind and s.shndx and s.name:
                cdef[s.name].add(f"ov{int(m[2:]):03d}")

    def target(m, a, name, call, n):
        """(module, object, section, offset) an address of the matching build means for a reference from module m"""
        c = [(q, X.held(q, a)) for q in MODS if q == m or q not in SLOT or SLOT.get(q) != SLOT.get(m)]
        c = [(q, h) for q, h in c if h]
        if len({q for q, _ in c}) > 1:                  # several overlays: the name in the C, then what can be called at all
            stat["decided between overlays"] += 1
            num = re.match(r"(?:func|D|data)_ov0?(\d\d)_", name or "")
            dfn = cdef.get(name, set()) & {q for q, _ in c}
            start = {q for q, (s, z, o, k) in c if s == a & ~1 and objs[o].secs[k]["flags"] & 4}
            if q0 := (f"ov{int(num.group(1)):03d}" if num else next(iter(dfn)) if len(dfn) == 1 else next(iter(start)) if call and len(start) == 1 else None):
                c = [x for x in c if x[0] == q0]
                stat["  by " + ("the overlay number in the C name" if num else "the overlay whose C defines the name" if len(dfn) == 1 else "the only function that starts there")] += 1
            else:
                e = by_reading.get((file_of[n], name))
                c = [x for x in c if e and x[0] == e[0]]
                reading.add((file_of[n], name))
                stat["  by reading only (bindings.json)"] += 1
        if len(c) != 1:
            return None
        q, (s, z, o, k) = c[0]
        return q, o, k, a - s

    cover = defaultdict(list)
    for n, o in objs.items():
        for k, s in enumerate(o.secs):
            if (n, k) not in X.at:
                continue
            (m, a), (my, b) = X.at[n, k], Y.at[n, k]
            z = s["size"]
            stat["sections"] += 1
            if b % max(1, s["align"]):
                bad.append(f"{n} {s['name']}: {b:#x} has not the alignment {s['align']}")
            moved[b - a] += 1
            if s["type"] == 8:
                continue
            cover[m].append((b, b + z))
            rel = o.relas.get(k, [])
            i, j = a - X.base[m], b - Y.base[m]
            p, q = bytearray(X.bin[m][i:i + z]), bytearray(Y.bin[m][j:j + z])
            for off, *_ in rel:
                p[off:off + 4] = q[off:off + 4] = bytes(4)
            if p != q:
                bad.append(f"{n} {s['name']} at {a:#x}: bytes outside references differ")
            stat["bytes outside references, equal"] += z - 4 * len(rel)
            for off, t, si, ad in rel:
                P = a + off
                v, blx = rbelf.decode(t, X.word(m, P), P)
                w, blx2 = rbelf.decode(t, Y.word(m, b + off), b + off)
                name = names[m].get(f"{P:08x}")
                call = t != 2
                stat["references"] += 1
                if name in vx:
                    stat["  names of the linker script"] += 1
                    if v != vx[name] + ad:
                        bad.append(f"{n} {P:#x} {name}: {v:#x} in the matching build, the layout gives {vx[name] + ad:#x}")
                    want = vy[name] + ad
                else:
                    sy = o.syms[si]
                    own = X.at.get((n, sy.shndx))
                    if own and ad and not name and not own[1] <= v < own[1] + objs[n].secs[sy.shndx]["size"]:
                        # the C itself names an object of this file and goes past its end or in front of it: the end of a buffer,
                        # a table indexed from 1. The address alone would say the neighbour; it has to go with the object
                        ends.append(f"{n[:-2]} {P:#x}: {v - own[1]:+d} of {objs[n].secs[sy.shndx]['size']} bytes")
                        want = v + Y.at[n, sy.shndx][1] - own[1]
                    else:
                        g = target(m, v, name, call, n)
                        if g:
                            want = Y.at[g[1], g[2]][1] + g[3]
                            if (where.get(sy.name) if sy.shndx == 0 else (n, sy.shndx)) != g[1:3]:
                                bad.append(f"{n} {P:#x} {name or 'own file'}: means {g[1]}, is bound to {sy.name or 'its own file'}")
                            # would another overlay at the same address have given the same result? then this link proves nothing for it
                            if g[0] in SLOT and any(h and Y.at[h[2], h[3]][1] + v - h[0] == want for q in SLOT if q != g[0] and SLOT[q] == SLOT[g[0]]
                                                    for h in [X.held(q, v)]) and g[0] != m:
                                blind += 1
                        elif 0x027E0000 <= v < 0x02800000:
                            stat["  fixed places at the end of the DTCM and of the memory"] += 1
                            want = v
                        else:
                            bad.append(f"{n} {P:#x} {name}: {v:#x} belongs to nothing")
                            continue
                if (w & ~3) != (want & ~3) if call else w != want:
                    bad.append(f"{n} {P:#x} -> {name or 'own file'}: {v:#x} should become {want:#x}, is {w:#x}" + (" (NOT MOVED)" if w == v else ""))
                elif w != v:
                    stat["  now with another address"] += 1
                else:
                    still[f"{name or 'own file'} {v:#x}"] += 1
    for m in MODS:                                      # what no object of ours covers: zeros, or fillers
        g = bytearray(Y.bin[m])
        for a, e in cover[m] + [(a, a + z) for a, z, n, k in Y.list[m] if n in fills and fills[n].secs[k]["type"] != 8]:
            g[a - Y.base[m]:e - Y.base[m]] = bytes(e - a)
        if any(g):
            bad.append(f"{m}: bytes that come from no object")
    for x, c in stat.items():
        print(f"    {x}: {c}")
    print(f"    sections moved by {len(moved)} different amounts, {min(moved):#x} to {max(moved):#x}; not moved: {moved[0]}")
    print(f"    behind or in front of an object of the same file, has to go with it: {len(ends)}")
    print("\n".join("      " + x for x in ends))
    for f, n in sorted(reading):
        print(f"      only read, not decided by a rule: {f} {n} -> {by_reading.get((f, n), ['?'])[0]}")
    print(f"    references into overlays whose address alone cannot show the wrong overlay in this link: {blind} (the section they are bound to is checked too)")
    if len(still) < 40:
        print("    references with the same value as before: " + ", ".join(f"{x}" + (f" ({c})" if c > 1 else "") for x, c in sorted(still.items())))
    left = [s.name for o in objs.values() for s in o.syms if s.name.startswith("rb2_abs_")]
    if left:
        bad.append(f"absolute symbols: {left[:5]}")
    lo, hi = vy["SDK_MAIN_ARENA_LO"], vy["SDK_SECTION_ARENA_EX_START"]
    print(f"    main heap: {lo:#x} to {hi:#x}, {hi - lo} bytes ({(hi - lo) - (vx['SDK_SECTION_ARENA_EX_START'] - vx['SDK_MAIN_ARENA_LO']):+d})")
    if hi - lo < 0x100000:
        print("    WARNING: less than 1 MB of heap left; such a ROM links, but may not run")
    if bad:
        print("\n".join("    " + x for x in bad[:40]))
        print(f"  CHECK FAILED: {len(bad)} places")
        return False
    print("  CHECK PASSED: every reference follows its target")
    return True


# ----------------------------------------------------------------------------------------------------------------- ROM
def rom(d, extract=EXTRACT):
    """dsd packs the ROM from the linked modules; then header, module parameters, autoload list and overlay table are read back"""
    cfg = d / "config"
    shutil.copytree(RB.HERE / "config/usa", cfg)
    f = cfg / "arm9/config_check.yaml"
    t = f.read_text()
    P = d.as_posix()
    for a, b in ((r"rom_config: .*", "rom_config: " + (Path(extract) / "config.yaml").as_posix()), (r"build_path: .*", "build_path: " + P),
                 (r"delinks_path: .*", f"delinks_path: {P}/none"), (r"object: \S*/(\S+\.bin)", rf"object: {P}/build/\1")):
        t = re.sub(a, lambda m: m.expand(b), t)
    f.write_text(t)
    out = d / "dawn_shifted.nds"
    for c in ([sys.executable, TOOLS / "elf_alias.py", d / "arm9.o", d / "arm9_rc.o", "AutoloadCallback=_start_AutoloadDoneCallback",
               "BuildInfo=_start_ModuleParams"],
              [RB.DSD, "rom", "config", "--elf", d / "arm9_rc.o", "--config", f],
              [RB.DSD, "rom", "build", "--config", d / "build/rom_config.yaml", "--rom", out]
              + (["--arm7-bios", RB.ARM7_BIOS] if RB.ARM7_BIOS.exists() else [])):
        p = subprocess.run([str(x) for x in c], capture_output=True, text=True, stdin=subprocess.DEVNULL)
        if p.returncode:
            sys.exit(f"FAILED: {c[0]}\n{(p.stdout + p.stderr)[-2000:]}")
    G = {s.name: s.value for s in Obj(d / "arm9.o").syms if s.bind and s.name}
    U = lambda b, o, n=1: struct.unpack_from(f"<{n}I", b, o)
    r = out.read_bytes()
    B2 = {m: (d / "build" / x).read_bytes() for m, x in MODS.items()}
    ok = []

    def same(what, got, want):
        ok.append(got == want)
        sh = lambda v: "[" + ", ".join(f"{x:#x}" for x in v) + "]" if isinstance(v, (tuple, list)) else f"{v:#x}" if isinstance(v, int) else v
        print(f"    {'ok   ' if got == want else 'WRONG'} {what}: {sh(got)}" + ("" if got == want else f", the link says {sh(want)}"))
    a9, entry, ram, size = U(r, 0x20, 4)
    arm9 = r[a9:a9 + size + 12]
    n9, ni, nd = len(B2["arm9"]), len(B2["itcm"]), len(B2["dtcm"])
    same("header: entry, load address, size of the program", (entry, ram, size), (G["_start"], G["ARM9_TEXT_START"], n9 + ni + nd + 24))
    same("header: end of the autoload (0x70)", U(r, 0x70)[0], G["_start_AutoloadDoneCallback"])
    same("header: checksum of the header (0x15E)", struct.unpack_from("<H", r, 0x15E)[0], crc16(r[:0x15E]))
    mp = G["_start_ModuleParams"] if "_start_ModuleParams" in G else G["BuildInfo"]
    pr = U(arm9, mp - ram, 5)
    start = G["ARM9_DATA_END"]
    same("module parameters: autoload list, its end, autoload start, .bss", pr, (start + ni + nd, start + ni + nd + 24, start, G["ARM9_BSS_START"], G["ARM9_BSS_END"]))
    same("the linker's own module parameters", U(B2["arm9"], mp - ram, 5), pr)
    same("autoload list (ITCM, DTCM: address, size, .bss)", U(arm9, pr[0] - ram, 6),
         (G["ITCM_TEXT_START"], ni, G["ITCM_BSS_END"] - G["ITCM_BSS_START"], G["DTCM_DATA_START"], nd, G["DTCM_BSS_END"] - G["DTCM_BSS_START"]))
    same("behind the program: mark, place of the parameters", U(arm9, size, 2), (0xDEC00621, mp - ram))
    info = G.get("BuildInfo", mp)                       # linked by name (link_by_name.py) it has only the name of our C
    skip = set(range(mp - ram, mp - ram + 28)) | set(range(info - ram, info - ram + 28))
    whole = B2["arm9"] + B2["itcm"] + B2["dtcm"]
    dif = [i for i in range(len(whole)) if whole[i] != arm9[i] and i not in skip] if whole != arm9[:len(whole)] else []
    same("program, ITCM and DTCM in the ROM: bytes unlike the link", len([i for i in dif if i >= 0x800]), 0)
    print(f"    note  first 2 KB: {len([i for i in dif if i < 0x800])} bytes unlike the link")
    fat, = U(r, 0x48)
    ot, otn = U(r, 0x50, 2)
    same("overlay table: bytes", otn, 18 * 32)
    for i in range(18):
        q, m = U(r, ot + 32 * i, 8), f"ov{i:03d}"
        V = lambda x: G[f"OV{i:03d}_{x}"]
        base = min(G[x] for x in G if re.fullmatch(rf"OV{i:03d}_\w+_START", x))
        fs, fe = U(r, fat + 8 * q[6], 2)
        same(f"overlay {i}: number, address, size, .bss, initialisers", q[:6], (i, base, len(B2[m]), V("BSS_END") - V("BSS_START"), V("CTOR_START"), V("CTOR_END")))
        if r[fs:fe] != B2[m]:
            same(f"overlay {i}: file {q[6]}", "contents differ", "equal")
    if not RB.ARM7_BIOS.exists():
        print(f"    NOTE  checksum of the secure area (header 0x6C) is {r[0x6C:0x6E].hex()}: NOT VALID, there is no ARM7 BIOS here to calculate it")
    print(f"  ROM: {out} ({len(r)} bytes)" if all(ok) else "  ROM DOES NOT AGREE WITH THE LINK")
    return all(ok)


def crc16(b):
    c = 0xFFFF
    for x in b:
        c ^= x
        for _ in range(8):
            c = c >> 1 ^ (0xA001 if c & 1 else 0)
    return c


def main():
    fill = RB.arg("--fill", "every:0")
    if fill.partition(":")[0] not in ("none", "front", "every", "every4"):
        sys.exit(__doc__)
    brk = RB.arg("--break")
    name = RB.arg("--name", re.sub(r"\W", "_", fill) + (f"_break_{brk}" if brk else ""))
    if not re.fullmatch(r"\w+", name):
        sys.exit("--name: letters, digits and _ only")
    d = RB.HERE / "shifted" / name
    if d.exists():
        shutil.rmtree(d)
    d.mkdir(parents=True)
    print(f"shifted build {name}: filler {fill}; NOT compared with the ROM")
    objs = link(d, fill, brk)
    ok = "--no-check" in sys.argv or check(d, objs)
    if fill == "none" and not brk:
        same = all((d / "build" / f).read_bytes() == (B / "build" / f).read_bytes() for f in MODS.values())
        print(f"  without filler: modules {'equal to the matching build' if same else 'DIFFER from the matching build'}")
        ok = ok and same
    if ok and "--no-rom" not in sys.argv:
        ok = rom(d)
    if not ok:
        print("FAILED")
        sys.exit(1)
    print("DONE")


if __name__ == "__main__":
    main()
