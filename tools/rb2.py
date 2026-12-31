"""rb2: the whole rebuild in one command (called by `python rebuild.py`).

Takes the objects compile.py left in build/obj (compiles nothing), and:
 1. copies the dsd config into build/config (setup_config.py: flattened unit names, BuildInfo, lib_align duplicate
    names) and applies the rebuild-only config fixes (unit ends, see fix_unit_ends);
 2. wipes build/delinks, dsd delink, lowers cut-section alignment, dsd lcf, patches the lcf (KEEP_SECTION, ALIGNALL);
 3. prepares one object per complete unit (ours: the compiled object; library: only the code sections of the library
    object that tile the unit's range, found by matching bytes against the ROM) and checks it statically against the
    ROM: every code byte outside relocations, and every relocation's target (decoded from the ROM bytes);
 4. derives the name mapping (C name -> dsd symbol) from those checks, writes it to mapping/<module>.json plus
    mapping/report.txt (not one-to-one names, call/data-target errors, raw addresses), and applies it in a
    post-compile pass that writes the objects the linker reads (build/link/src|lib/...);
 5. links with mwldarm, compares every module byte for byte, runs dsd check modules, builds and compares the ROM.
Any module difference makes it exit 1 (`--allow-fallback` instead lets the units holding differing bytes fall back
to their cut objects and relinks, rb1's loop).

options: --linker 2.0/sp1p2  --no-rom  --skip-delink  --allow-fallback  --break-test (negative test: corrupts one
         swapped object's code in the rebuild copy and expects the run to fail)
"""
import json
import re
import shutil
import struct
import sys
import time
from collections import Counter, defaultdict
from pathlib import Path

import modcmp
import rbelf
import rebuild as RB
from rbelf import (Obj, Sym, R_ARM_ABS32, R_ARM_PC24, R_ARM_THM_CALL, SHN_UNDEF, SHN_ABS, SHN_COMMON, STB_LOCAL,
                   STB_GLOBAL, STT_NOTYPE, STT_FUNC, STT_SECTION)
from paths import MODULES, ROOT, TOOLS
from rebuild import B, HERE, LOGS, CFG, DSD, arg, run

MAPDIR = HERE / "mapping"
ADDR_RE = re.compile(r"([0-9A-Fa-f]{8})$")
CALL = {R_ARM_PC24, R_ARM_THM_CALL}


def plausible(a):
    return 0x01FF8000 <= a < 0x02400000 or 0x027E0000 <= a < 0x02800000


def say(*a):
    print(*a, flush=True)


# ---------------------------------------------------------------------------------------------------------------- data
def modules():
    """config dir name (arm9, itcm, dtcm, ov003) -> dict(bin, base, cfg, data=original module bytes)"""
    out = {}
    for binf, base in modcmp.bases().items():
        cfg = modcmp.module_cfg(binf)
        orig = MODULES / binf
        if orig.exists() and (cfg / "delinks.txt").exists():
            out[cfg.name] = dict(bin=binf, base=base, cfg=cfg, data=orig.read_bytes())
    return out


def rom_bytes(mods, key, a, n):
    m = mods[key]
    o = a - m["base"]
    if o < 0 or o + n > len(m["data"]):
        return None
    return m["data"][o:o + n]


def unit_ranges(mods):
    """flattened object name (src__arm9__func_X.o) -> (module key, start, end, complete) for .text units"""
    out = {}
    for key, m in mods.items():
        for s, e, un, comp, sec in modcmp.units(m["cfg"]):
            if sec == ".text":
                out[Path(un).stem + ".o"] = (key, s, e, comp)
    return out


def load_symbols(mods):
    """name -> [(module key, addr, kind)] from the copied symbols.txt files"""
    out = defaultdict(list)
    for key, m in mods.items():
        for l in (m["cfg"] / "symbols.txt").read_text().splitlines():
            mm = re.match(r"(\S+) kind:(\w+)(\([^)]*\))?.*addr:(0x[0-9a-f]+)", l)
            if mm:
                out[mm.group(1)].append((key, int(mm.group(4), 16), mm.group(2) + (mm.group(3) or "")))
    return out


def pick(entries, key):
    """choose one (module, addr, ...) entry for a reference made from module `key`"""
    if not entries:
        return None
    for want in (key, "arm9", "itcm", "dtcm"):
        for e in entries:
            if e[0] == want:
                return e
    return entries[0] if len({e[1] for e in entries}) == 1 else None


def elf_symbols(path):
    """global symbols of the last linked ELF (gives the values of lcf-defined names such as ARM9_CTOR_START)"""
    if not path.exists():
        return {}
    try:
        o = Obj(path)
    except Exception:
        return {}
    return {s.name: s.value for s in o.syms if s.bind != STB_LOCAL and s.shndx != SHN_UNDEF and s.name}


# ----------------------------------------------------------------------------------------------------- config fixes
def fix_unit_ends(mods):
    """L8: an object of ours shorter than its unit by less than 4 bytes, the rest of the range being zero padding in
    the ROM (a Thumb function ending on a halfword): end the unit at the object's size in the rebuild's delinks copy;
    dsd then cuts the padding as a gap object. The progress board's delinks.txt is not touched."""
    names = json.loads((HERE / "flat_names.json").read_text())
    fixes = []
    for key, m in mods.items():
        dl = m["cfg"] / "delinks.txt"
        lines = dl.read_text().splitlines()
        cur, comp, changed = None, False, False
        for i, line in enumerate(lines):
            if line and not line.startswith(" ") and line.endswith(":"):
                cur, comp = line[:-1], False
            elif line.strip() == "complete":
                comp = True
            else:
                mm = re.match(r"(\s+\.text\s+start:)(0x[0-9a-f]+) end:(0x[0-9a-f]+)$", line)
                if not (mm and comp and cur):
                    continue
                unit = names.get(Path(cur).stem + ".o")
                if not unit or not unit.startswith("src/"):
                    continue
                src = RB.board_object(unit)
                if not src.exists():
                    continue
                s, e = int(mm.group(2), 16), int(mm.group(3), 16)
                try:
                    o = Obj(src)
                except Exception:
                    continue
                cs = o.code_sections()
                if len(cs) != 1:
                    continue
                n = o.secs[cs[0]]["size"]
                pad = rom_bytes(mods, key, s + n, e - s - n) if n < e - s else None
                if pad is not None and 0 < e - s - n < 4 and not any(pad):
                    lines[i] = f"{mm.group(1)}{s:#010x} end:{s + n:#010x}"
                    fixes.append({"unit": unit, "start": f"{s:#010x}", "end_was": f"{e:#010x}",
                                  "end_now": f"{s + n:#010x}"})
                    changed = True
        if changed:
            dl.write_text("\n".join(lines) + "\n")
            # the function symbol at the unit's start must end with the unit too (dsd checks containment)
            sf = m["cfg"] / "symbols.txt"
            sl = sf.read_text().splitlines()
            for f in fixes:
                if f.get("module") is None:
                    f["module"] = key
                    s, e = int(f["start"], 16), int(f["end_now"], 16)
                    for i, l in enumerate(sl):
                        mm = re.match(r"(\S+ kind:function\(\w+,size=)(0x[0-9a-f]+)(\).*addr:)(0x[0-9a-f]+)$", l)
                        if mm and int(mm.group(4), 16) == s:
                            sl[i] = f"{mm.group(1)}{e - s:#x}{mm.group(3)}{mm.group(4)}"
            sf.write_text("\n".join(sl) + "\n")
    (LOGS / "rb2_unit_end_fixes.json").write_text(json.dumps(fixes, indent=1))
    say(f"  unit ends fixed in the rebuild's delinks copy: {len(fixes)}")
    return fixes


# ------------------------------------------------------------------------------------------------------- preparation
def masked(data, relocs, base=0):
    b = bytearray(data)
    for off, t, si, a in relocs:
        o = off - base
        if 0 <= o < len(b):
            b[o:o + 4] = b"\0\0\0\0"[:max(0, min(4, len(b) - o))]
    return b


def select_sections(o, codes, rom, start, end):
    """Find code sections of a library object that tile [start, end) of the ROM: each placed section's bytes equal
    the ROM bytes outside its relocations. Sections may be used in any order (the rebuild writes them in ROM order).
    Padding up to the next 4-byte boundary is allowed where the ROM holds zeros. Returns [(section, address)]."""
    sec = {k: o.secs[k] for k in codes}
    rel = {k: o.relas.get(k, []) for k in codes}
    msk = {k: masked(sec[k]["data"], rel[k]) for k in codes}
    sys.setrecursionlimit(10000)

    def fits(k, pos):
        n = sec[k]["size"]
        if pos + n > end:
            return False
        seg = masked(rom[pos - start:pos - start + n], rel[k])
        return seg == msk[k]

    def dfs(pos, used):
        """every tiling, first found first (byte-identical sections give several; the caller keeps the first whose
        internal references also reach what the ROM reaches)"""
        if pos == end:
            yield []
            return
        for k in codes:
            if k not in used and fits(k, pos):
                for r in dfs(pos + sec[k]["size"], used | {k}):
                    yield [(k, pos)] + r
        if pos % 4:
            nxt = (pos + 3) & ~3
            if nxt <= end and not any(rom[pos - start:nxt - start]):
                yield from dfs(nxt, used)
    return dfs(start, frozenset())


def mode_at(o, k, off):
    """'thumb' or 'arm' for byte offset `off` of section k, from the $a/$t mapping symbols"""
    best, mode = -1, "arm"
    for s in o.syms:
        if s.shndx == k and s.name in ("$a", "$t") and best <= s.value <= off:
            best, mode = s.value, ("thumb" if s.name == "$t" else "arm")
    return mode


class Unit:
    pass


def prepare(u, listed, cut, rng, mods, syms, our_defs, elf_syms, resolver=None):
    """Static analysis of one complete unit. Returns a Unit with .fate (None = can be swapped in)."""
    U = Unit()
    U.unit, U.listed, U.cut, U.fate, U.notes = u, listed, cut, None, []
    U.key, U.start, U.end, _ = rng
    U.lib = u.startswith("lib/")
    U.obs = defaultdict(list)            # external name -> [(unit offset, type, addend, rom base, blx, cut reloc)]
    U.errors, U.raw = [], []
    src = RB.board_object(u)
    o = U.obj = Obj(src)
    c = U.cutobj = Obj(cut)
    rom = rom_bytes(mods, U.key, U.start, U.end - U.start)
    codes = o.code_sections()
    U.split = False
    if not U.lib and "--split-ours" in sys.argv and (len(codes) != 1 or o.data_sections()
                                                       or any(s.shndx == SHN_COMMON for s in o.syms)):
        # opt-in (owner's decision, see README): treat our multi-function / own-variable objects like library
        # objects: link only the code section(s) that tile the unit; references to the dropped functions and
        # variables bind to dsd's symbols, checked against the ROM like every other reference
        U.split = True
    if not U.lib and not U.split:
        commons = [s.name for s in o.syms if s.shndx == SHN_COMMON]
        if len(codes) != 1:
            U.fate = f"L2 our file defines several functions ({len(codes)} code sections)"
            return U
        if o.data_sections() or commons:
            U.fate = "L3 our file defines its own variables (" + ",".join(
                sorted({o.secs[k]["name"] for k in o.data_sections()} | ({"COMMON"} if commons else set()))) + ")"
            return U
        if o.secs[codes[0]]["size"] != U.end - U.start:
            U.fate = f"L8 code size {o.secs[codes[0]]['size']} vs unit range {U.end - U.start}"
            return U
        tilings = iter([[(codes[0], U.start)]])
        if masked(o.secs[codes[0]]["data"], o.relas.get(codes[0], [])) != masked(rom, o.relas.get(codes[0], [])):
            U.fate = "B code bytes differ from the ROM"
            return U
    else:
        tilings = select_sections(o, codes, rom, U.start, U.end)
    # cut object: its relocations by unit offset, its global definitions
    ctext = next(k for k in c.code_sections()) if c.code_sections() else None
    U.cutrel = {}
    for off, t, si, a in c.relas.get(ctext, []):
        U.cutrel[off] = (t, c.syms[si].name, a, c.syms[si])
    U.cutdefs = [s for s in c.syms if s.bind != STB_LOCAL and s.shndx == ctext and s.name]
    stem = Path(src).stem

    def scan(place):
        pos = dict(place)
        obs, our_offsets = defaultdict(list), set()
        for k, p in place:
            for off, t, si, a in o.relas.get(k, []):
                uoff = p - U.start + off
                our_offsets.add(uoff)
                s = o.syms[si]
                P = U.start + uoff
                val, blx = rbelf.decode(t, rom_bytes(mods, U.key, P, 4), P)
                base = (val - a - rbelf.kbias(t)) & 0xFFFFFFFF
                if s.shndx in pos:                   # defined in a kept section: must reach the same place
                    ours = pos[s.shndx] + (s.value if s.type != STT_SECTION else 0)
                    if not same(ours, base, blx):
                        return f"X internal reference differs: +{uoff:#x} -> {ours:#x}, ROM {base:#x}", None, None
                    continue
                if s.shndx == SHN_UNDEF or (s.bind != STB_LOCAL and s.name):
                    n = s.name
                elif s.shndx == SHN_ABS:
                    return f"U reference to an absolute symbol {s.name}", None, None
                elif s.type == STT_SECTION or not s.name:
                    n = f"@{stem}:{o.secs[s.shndx]['name']}#{s.shndx}"
                else:
                    n = f"@{stem}:{s.name}#{s.shndx}"
                obs[n].append((uoff, t, a, base, blx, U.cutrel.get(uoff)))
        return None, obs, our_offsets
    # byte-identical sections (stubs that differ only in what their pool words point at) give several tilings: keep
    # the first whose internal references AND external references (resolve) reach what the ROM reaches
    first, tried, f, place, good = None, 0, None, None, False
    for place in tilings:
        tried += 1
        f, obs, our_offsets = scan(place)
        if f is None:
            U.place, U.obs, U.errors, U.notes, U.fate = place, obs, [], [], None
            if resolver:
                resolver(U)
            if U.fate is None:
                good = True
                break
            f = U.fate
        if first is None:
            first = (f, place, obs, list(U.errors), list(U.notes))
        if tried >= 256:
            break
    if place is None:
        U.fate = "L1 library object: no set of its code sections tiles the unit's range"
        return U
    if not good:
        U.fate, U.place, U.obs, U.errors, U.notes = first
        return U
    U.tilings_tried = tried
    if not U.lib:
        # dsd's own relocation list before compile.py dropped the words our objects compile as plain numbers
        for frm, kind, to in BASE_RELOCS.get(U.key, {}).get("in", lambda s, e: [])(U.start, U.end):
            if frm - U.start not in our_offsets:
                U.raw.append((frm - U.start, kind, to))
    return U


BASE_RELOCS = {}
GLOBALS_AT = defaultdict(list)
def load_base_relocs(mods):
    import bisect
    for key, m in mods.items():
        f = m["cfg"] / "relocs.base.txt"
        if not f.exists():
            f = m["cfg"] / "relocs.txt"
        if not f.exists():
            continue
        lst = []
        for l in f.read_text().splitlines():
            mm = re.match(r"from:(0x[0-9a-f]+) kind:(\w+) to:(0x[0-9a-f]+)", l)
            if mm:
                lst.append((int(mm.group(1), 16), mm.group(2), int(mm.group(3), 16)))
        lst.sort()
        keys = [x[0] for x in lst]
        BASE_RELOCS[key] = {"in": (lambda L, K: lambda s, e: L[bisect.bisect_left(K, s):bisect.bisect_left(K, e)])(
            lst, keys)}


def same(a, b, blx=False):
    return (a & ~1) == (b & ~1) or (blx and (a & ~3) == (b & ~3))


# runtime helpers that newer mwccarm builds call by their ARM EABI names; the ROM's runtime has the older names
# (signed stays signed, unsigned stays unsigned: a call reaching the other one is still an error)
HELPER_ALIAS = {"__aeabi_idivmod": "_s32_div_f", "__aeabi_idiv": "_s32_div_f",
                "__aeabi_uidivmod": "_u32_div_f", "__aeabi_uidiv": "_u32_div_f"}
AUTO = re.compile(r"^(func_|data_|sub_|g_|D_|DAT_|FUN_|PTR_|\.L|@|_?0[0-9a-fA-F]{7}|rb2_)")


def expected(n, key, syms, our_defs, elf_syms, lib=False):
    """what our name means, from every independent source: [(source, address)]. Library objects come from other
    games' builds, so an address inside a library object's name says nothing about this ROM and is not used."""
    out = []
    if n.startswith("@"):
        return out
    d = pick(our_defs.get(n, []), key)
    if d:
        out.append(("our definition " + d[2], d[1]))
    m = ADDR_RE.search(n)
    if m and plausible(int(m.group(1), 16)) and not lib:
        out.append(("address in the name", int(m.group(1), 16)))
    e = pick(syms.get(n, []), key)
    if e:
        out.append(("dsd symbol", e[1]))
    elif n in HELPER_ALIAS and pick(syms.get(HELPER_ALIAS[n], []), key):
        out.append((f"compiler helper alias of {HELPER_ALIAS[n]}", pick(syms.get(HELPER_ALIAS[n], []), key)[1]))
    elif n in elf_syms and not d:
        out.append(("lcf symbol", elf_syms[n]))
    return out


def resolve(U, syms, globals_at, global_names, our_defs, elf_syms):
    """per external name of the unit: check what our object means against what the ROM reaches, and pick the dsd
    symbol (+delta) the post-compile pass will use. Errors are recorded, never mapped."""
    U.map = {}
    for n, obs in U.obs.items():
        exp = expected(n, U.key, syms, our_defs, elf_syms, U.lib)
        bases = {b for _, _, _, b, _, _ in obs}
        bad = []
        for (uoff, t, a, base, blx, cr) in obs:
            wrong = [(src, ea) for src, ea in exp if not same(ea, base, blx)]
            # lib_align named two byte-identical copies alike; setup_config renamed the second <name>__<addr>
            if wrong and cr and cr[1].startswith(n + "__"):
                wrong = [w for w in wrong if w[0] != "dsd symbol"]
            # dsd moved a function's start onto the constant pool in front of it (or a name was given before the
            # start was known): the dsd symbol of that name is where the ROM goes, only the digits in the name are
            # stale. Not an error: the link binds the name, not the digits.
            if wrong and all(w[0] == "address in the name" for w in wrong) and \
                    any(s == "dsd symbol" and same(ea, base, blx) for s, ea in exp):
                U.notes.append(("stale address in name", uoff, n, wrong[0][1], base))
                wrong = []
            if not exp and not n.startswith("@") and not AUTO.match(n):
                # a real name no other source knows: the ROM target must not carry a different real name. In OUR
                # objects that is an error. In library objects it is only reported: lib_align gives byte-identical
                # functions one name, so a library name unknown to dsd often lands on a function dsd calls otherwise.
                tn = at_name(globals_at, U.key, base)
                if tn and not AUTO.match(tn) and tn != n and not tn.startswith(n + "__"):
                    if U.lib:
                        U.notes.append(("library name conflict", uoff, n, tn, base))
                    else:
                        wrong = [("name conflict: dsd names the target " + tn, None)]
            if wrong:
                bad.append((uoff, t, a, base, wrong, cr))
        if bad:
            for (uoff, t, a, base, wrong, cr) in bad:
                U.errors.append(dict(kind="call" if t in CALL else "data", offset=uoff, name=n, addend=a,
                                     ours=wrong[0][1], source="; ".join(
                                         f"{s} {ea:#x}" if ea is not None else s for s, ea in wrong),
                                     rom=base, rom_name=at_name(globals_at, U.key, base) or (cr[1] if cr else None)))
            continue
        if len({b & ~1 for b in bases}) > 1:
            U.errors.append(dict(kind="ambiguous", name=n, bases=sorted(bases)))
            continue
        base = obs[0][3]
        cr = next((x[5] for x in obs if x[5]), None)
        how = "verified: " + exp[0][0] if exp else ("library-internal" if n.startswith("@") else "derived from ROM")
        if exp and exp[0][0] == "dsd symbol" and not any(x[0] != "dsd symbol" for x in exp):
            how = "dsd name (checked)"
        if U.start <= base < U.end:
            U.map[n] = ("@self", base - U.start, how)
            continue
        if cr and cr[1] in global_names and addr_of(cr[1], U, syms) is not None and \
                same(addr_of(cr[1], U, syms), base):
            U.map[n] = (cr[1], 0, how)
            continue
        if cr and cr[1] not in global_names and cr[1] in elf_syms and same(elf_syms[cr[1]], base):
            U.map[n] = (cr[1], 0, how + "; lcf symbol")             # e.g. ARM9_CTOR_START
            continue
        g = at_global(globals_at, U.key, base)
        if g:
            U.map[n] = (g, 0, how)
            continue
        if cr and cr[1] in global_names and addr_of(cr[1], U, syms) is not None:
            U.map[n] = (cr[1], base - addr_of(cr[1], U, syms), how)
            continue
        U.map[n] = (f"rb2_abs_{base:08x}", 0, how + "; absolute (no dsd symbol at the address)")
    errs = [e for e in U.errors if e["kind"] != "ambiguous"]
    if errs:
        e = errs[0]
        U.fate = (f"E {e['kind']}-target error: +{e['offset']:#x} {e['name']} ({e['source']}), ROM reaches "
                  f"{e['rom']:#x} {e['rom_name'] or ''}")
    elif U.errors:
        U.fate = f"A one name, several targets in one object: {U.errors[0]['name']}"


def addr_of(name, U, syms):
    e = pick(syms.get(name, []), U.key)
    if e:
        return e[1]
    return None


def at_name(globals_at, key, a):
    g = at_global(globals_at, key, a)
    return g


def at_global(globals_at, key, a):
    # the exact address first: data may stand at an odd address (021699E9); only Thumb code carries a 1 that is no part of it
    cands = globals_at.get(a) or globals_at.get(a & ~1, [])
    for want in (key, "arm9", "itcm", "dtcm"):
        for k, n, kind in cands:
            if k == want and not kind.startswith("label"):
                return n
        for k, n, kind in cands:
            if k == want:
                return n
    return None


# ------------------------------------------------------------------------------------------------------- apply pass
def apply_unit(U, umap, extra_defs):
    """post-compile pass: write the object the linker reads, from the prepared unit and its mapping entry"""
    o = U.obj
    newidx = {k: i + 1 for i, (k, p) in enumerate(U.place)}
    pos = dict(U.place)
    sections = []
    for k, p in U.place:
        al = max(1, o.secs[k]["align"])
        while al > 1 and p % al:
            al //= 2
        sections.append((".text", o.secs[k]["data"], al))
    syms = [Sym("", 0, 0, 0, 0, 0)]
    secsym = {}
    for k, p in U.place:
        secsym[k] = len(syms)
        syms.append(Sym("", 0, 0, (STB_LOCAL << 4) | STT_SECTION, 0, newidx[k]))
    symmap = {}
    for i, s in enumerate(o.syms):
        if s.shndx in pos and s.type != STT_SECTION and s.name and s.type != 4:
            symmap[i] = len(syms)
            # size 0: the cut object's definitions (added below) carry the sizes; mwldarm refuses a section whose
            # symbol sizes add up to more than the section
            syms.append(s.copy(info=(STB_LOCAL << 4) | s.type, shndx=newidx[s.shndx], size=0))
    selfsym = {}
    for n, (tgt, delta, how) in umap.items():
        if tgt == "@self":
            off = delta
            k, p = next(((k, p) for k, p in U.place if p - U.start <= off < p - U.start + o.secs[k]["size"]))
            v = off - (p - U.start)
            th = mode_at(o, k, v) == "thumb"
            selfsym[n] = len(syms)
            syms.append(Sym(f"rb2_self_{U.start + off:08x}", v | (1 if th else 0), 0,
                            (STB_LOCAL << 4) | (STT_FUNC if th else STT_NOTYPE), 0, newidx[k]))
    nloc = len(syms)
    defined = set()
    for s in U.cutdefs + extra_defs:
        off = s.value & ~1
        hit = next(((k, p) for k, p in U.place if p - U.start <= off < p - U.start + o.secs[k]["size"]), None)
        if hit is None and off == U.end - U.start:
            hit = U.place[-1]
        if hit is None:
            raise RuntimeError(f"{U.unit}: definition {s.name} at +{off:#x} outside the placed sections")
        k, p = hit
        syms.append(s.copy(value=s.value - (p - U.start), shndx=newidx[k], info=(STB_GLOBAL << 4) | s.type))
        defined.add(s.name)
    undef = {}
    defidx = {s.name: i for i, s in enumerate(syms) if i >= nloc}

    def ext(name):
        if name in defidx:
            return defidx[name]
        if name not in undef:
            undef[name] = len(syms)
            syms.append(Sym(name, 0, 0, (STB_GLOBAL << 4) | STT_NOTYPE, 0, SHN_UNDEF))
        return undef[name]
    relas = {}
    stem = U.obj.path.stem
    for k, p in U.place:
        lst = relas.setdefault(newidx[k], [])
        for off, t, si, a in o.relas.get(k, []):
            s = o.syms[si]
            if s.shndx in pos:
                ni = secsym[s.shndx] if s.type == STT_SECTION else symmap[si]
                lst.append((off, t, ni, a))
                continue
            if s.shndx == SHN_ABS:
                raise RuntimeError(f"{U.unit}: absolute symbol reference {s.name}")
            if s.shndx == SHN_UNDEF or (s.bind != STB_LOCAL and s.name):
                n = s.name
            elif s.type == STT_SECTION or not s.name:
                n = f"@{stem}:{o.secs[s.shndx]['name']}#{s.shndx}"
            else:
                n = f"@{stem}:{s.name}#{s.shndx}"
            tgt, delta, how = umap[n]
            if tgt == "@self":
                lst.append((off, t, selfsym[n], a))
            else:
                lst.append((off, t, ext(tgt), a + delta))
    # undefined names must come after the definitions only for readability; ELF allows any order of globals
    rbelf.write(U.listed, o.eflags, sections, syms, relas)
    return [n for n in undef]


# ---------------------------------------------------------------------------------------------------------- reports
def write_mapping(units, mods, syms):
    MAPDIR.mkdir(exist_ok=True)
    old = {}
    for f in MAPDIR.glob("*.json"):
        try:
            old[f.stem] = json.loads(f.read_text())
        except Exception:
            pass
    per_mod = defaultdict(lambda: {"by_unit": {}, "by_name": defaultdict(dict)})
    for U in units:
        if U.fate or not U.map:
            continue
        ent = {}
        for n, (tgt, delta, how) in sorted(U.map.items()):
            if n == tgt and delta == 0:
                continue                                   # already the dsd name: nothing to rename
            ent[n] = [tgt, delta, how]
            key = f"{tgt}{delta:+#x}" if delta else tgt
            per_mod[U.key]["by_name"][n].setdefault(key, []).append(U.unit)
        if ent:
            per_mod[U.key]["by_unit"][U.unit] = ent
    changes = Counter()
    for key, d in per_mod.items():
        out = {"module": key,
               "note": "C name -> [dsd symbol, addend delta, how it was checked]; '@self' = inside the unit itself "
                       "(delta = offset); rb2_abs_XXXXXXXX = absolute symbol defined in the lcf; '@obj:sym#n' = a "
                       "library object's reference into one of its own sections that the unit does not contain",
               "by_unit": d["by_unit"],
               "by_name": {n: v for n, v in sorted(d["by_name"].items())}}
        prev = old.get(key, {}).get("by_unit", {})
        for u, e in out["by_unit"].items():
            pe = prev.get(u, {})
            changes["added"] += sum(1 for n in e if n not in pe)
            changes["changed"] += sum(1 for n in e if n in pe and pe[n][:2] != e[n][:2])
        for u, pe in prev.items():
            changes["removed"] += sum(1 for n in pe if n not in out["by_unit"].get(u, {}))
        (MAPDIR / f"{key}.json").write_text(json.dumps(out, indent=1))
    for f in MAPDIR.glob("*.json"):
        if f.stem not in per_mod:
            f.unlink()
    return per_mod, changes


def write_report(units, per_mod, mods, syms):
    L = []
    P = L.append
    total_refs = sum(len(U.map) for U in units if not U.fate)
    renamed = sum(len(d["by_unit"][u]) for d in per_mod.values() for u in d["by_unit"])
    names = {(k, n) for k, d in per_mod.items() for n in d["by_name"]}
    P("rb2 name-mapping report (generated by rb2.py; do not edit)")
    P(f"swapped units: {sum(1 for U in units if not U.fate)}; external names checked: {total_refs}; "
      f"renamed (name differs from dsd or addend shifted): {renamed} name uses in "
      f"{sum(len(d['by_unit']) for d in per_mod.values())} objects; distinct (module, C name): {len(names)}")
    hows = Counter(v[2].split(";")[0] for d in per_mod.values() for e in d["by_unit"].values() for v in e.values())
    P("how the renamed names were checked: " + ", ".join(f"{k}: {v}" for k, v in hows.most_common()))
    # 1. not one-to-one within a module
    P("\n== 1. C names that map to more than one dsd symbol within one module ==")
    P("(each line: module, C name, then every target with the units using it; a target written NAME+0xN means the "
      "C name's address is N bytes after NAME)")
    n1 = 0
    for key, d in sorted(per_mod.items()):
        for n, tg in sorted(d["by_name"].items()):
            if len(tg) > 1:
                n1 += 1
                P(f"  {key} {n}: " + "; ".join(f"{t} <- {', '.join(sorted(us)[:4])}{' ...' if len(us) > 4 else ''}"
                                              f" ({len(us)})" for t, us in sorted(tg.items())))
    P(f"  total: {n1}")
    # 2. one C name, different addresses in different modules
    P("\n== 2. C names that mean different addresses in different modules (overlapping overlays) ==")
    where = defaultdict(set)
    for U in units:
        if U.fate:
            continue
        for n, (tgt, delta, how) in U.map.items():
            if not n.startswith("@") and tgt != "@self":
                a = addr_of(tgt, U, syms)
                where[n].add((U.key, (a + delta) if a is not None else tgt))
    n2 = 0
    for n, s in sorted(where.items()):
        if len({a for _, a in s}) > 1:
            n2 += 1
            P(f"  {n}: " + ", ".join(f"{k} {a:#x}" if isinstance(a, int) else f"{k} {a}" for k, a in sorted(s, key=str)))
    P(f"  total: {n2}")
    # 3. target errors
    P("\n== 3. call-target and data-target errors (our object means one address, the ROM reaches another) ==")
    P("(never mapped: these units keep dsd's cut object until the C (or the library choice) is fixed)")
    ne = 0
    for U in sorted(units, key=lambda x: x.unit):
        for e in U.errors:
            if e["kind"] == "ambiguous":
                continue
            ne += 1
            P(f"  {e['kind']:4} {U.unit} +{e['offset']:#x}: {e['name']} means {e['source']}; the ROM reaches "
              f"{e['rom']:#x} ({e['rom_name'] or 'no global symbol there'})")
    P(f"  total: {ne} references in {sum(1 for U in units if any(e['kind'] != 'ambiguous' for e in U.errors))} units")
    st = [(U.unit, x) for U in units for x in U.notes if x[0] == "stale address in name"]
    P(f"\n== 3b. stale digits in a name (the dsd symbol of that name is where the ROM goes; not an error): {len(st)} ==")
    for u, (_, off, n, ea, base) in st:
        P(f"  {u} +{off:#x}: {n} is at {base:#x}")
    lc = [(U.unit, x) for U in units for x in U.notes if x[0] == "library name conflict" and not U.fate]
    P(f"\n== 3c. library objects calling a name dsd does not know, landing on a function dsd names otherwise "
      f"(mapped from the ROM; lib_align names byte-identical functions alike, so this is naming, not proven wrong): "
      f"{len(lc)} references ==")
    for u, (_, off, n, tn, base) in lc:
        P(f"  {u} +{off:#x}: {n} -> {tn} ({base:#x})")
    der = Counter()
    for U in units:
        if not U.fate and not U.lib:
            for n, (tgt, delta, how) in U.map.items():
                if how.startswith("derived"):
                    der[(n, tgt if not delta else f"{tgt}{delta:+#x}")] += 1
    P(f"\n== 3d. names in OUR objects checked only against the ROM (no dsd symbol, no digits, not defined by our "
      f"sources): {len(der)} names ==")
    for (n, t), v in sorted(der.items()):
        P(f"  {n} -> {t} ({v} objects)")
    amb = [(U.unit, e) for U in units for e in U.errors if e["kind"] == "ambiguous"]
    P(f"\n== 4. one name, several targets inside one object (unverifiable names): {len(amb)} ==")
    for u, e in amb:
        P(f"  {u}: {e['name']} -> " + ", ".join(f"{b:#x}" for b in e["bases"]))
    # 5. raw addresses in our C
    P("\n== 5. our objects that hold an address as a plain number where dsd has a relocation (links identical now, "
      "breaks if anything moves; C fix: use the symbol) ==")
    nr = 0
    for U in sorted(units, key=lambda x: x.unit):
        for off, kind, to in getattr(U, "raw", []):
            nr += 1
            P(f"  {U.unit} +{off:#x}: {kind} to {to:#010x} ({at_name(GLOBALS_AT, U.key, to) or 'no global symbol'})")
    P(f"  total: {nr}")
    (MAPDIR / "report.txt").write_text("\n".join(L) + "\n")
    return dict(non_one_to_one=n1, cross_module=n2, target_errors=ne, ambiguous=len(amb), raw=nr)


def write_cfix(units, syms, our_defs, abs_syms, mods):
    """mapping/cfix_list.txt: every unit that keeps its cut object, with exactly what is needed; and
    mapping/symbols_proposed.txt: the dsd symbols whose absence forced an absolute symbol in the rebuild."""
    L = []
    P = L.append
    cut = [U for U in units if U.fate]
    P("rb2: units that still link from dsd's cut objects, and what each needs (generated; do not edit)")
    P(f"total {len(cut)}: " + ", ".join(f"{k} {v}" for k, v in sorted(Counter(
        (re.sub(r'[:(].*', '', U.fate).strip(), 'lib' if U.lib else 'ours') for U in cut).items())))
    def addr_owner(name, key):
        d = pick(our_defs.get(name, []), key)
        if d:
            return f"defined at {d[1]:#010x} by {d[2]}"
        e = pick(syms.get(name, []), key)
        return f"dsd symbol at {e[1]:#010x}" if e else "no other definition"

    P("\n== C1. our file defines more than one function (L2) — C fix: keep only the unit's function in the file; "
      "turn the others into extern declarations (they are their own units) ==")
    for U in sorted((U for U in cut if U.fate.startswith("L2")), key=lambda x: x.unit):
        o = U.obj
        f = ROOT / U.unit
        parts = []
        for k in o.code_sections():
            ds = [s for s in o.syms if s.shndx == k and s.bind != STB_LOCAL and s.name]
            for s in ds:
                own = (s.value & ~1) == 0 and pick(our_defs.get(s.name, []), U.key) and \
                    pick(our_defs.get(s.name, []), U.key)[2] == U.unit
                parts.append(f"{s.name} ({o.secs[k]['size']} bytes{', the unit itself' if own else ''}; "
                             f"{addr_owner(s.name, U.key) if not own else 'unit ' + hex(U.start)})")
        P(f"  {U.unit} [{U.start:#010x}-{U.end:#010x}] source {U.unit}"
          f"{'' if f.exists() else ' (not found)'}: " + "; ".join(parts))
    P("\n== C2. our file defines its own variables (L3) — C fix: declare them extern (dsd's data objects already hold "
      "those bytes and the unit places only .text) ==")
    for U in sorted((U for U in cut if U.fate.startswith("L3")), key=lambda x: x.unit):
        o = U.obj
        vs = [f"{s.name or o.secs[s.shndx]['name']} in {o.secs[s.shndx]['name']} ({s.size} bytes)"
              for s in o.syms if s.shndx in o.data_sections() and s.type in (1, 0) and s.name and
              not s.name.startswith(("$", "@", "."))]
        vs += [f"{s.name} COMMON ({s.size} bytes)" for s in o.syms if s.shndx == SHN_COMMON]
        if not vs:
            vs = [f"{o.secs[k]['name']} {o.secs[k]['size']} bytes (unnamed: string literals or constants)"
                  for k in o.data_sections()]
        P(f"  {U.unit} [{U.start:#010x}] source {U.unit}: " + "; ".join(vs))
    P("\n== C3. call-target / data-target errors in OUR objects — C fix (the deferred call-target audit) ==")
    for U in sorted((U for U in cut if U.fate.startswith("E") and not U.lib), key=lambda x: x.unit):
        for e in U.errors:
            P(f"  {U.unit} +{e['offset']:#x} ({U.start + e['offset']:#010x}): {e['kind']} {e['name']} "
              f"[{e['source']}] but the ROM reaches {e['rom']:#010x} {e['rom_name'] or ''}")
    P("\n== C4. raw addresses in OUR C (links identical today; a relocatable build needs the symbol) ==")
    for U in sorted(units, key=lambda x: x.unit):
        for off, kind, to in U.raw:
            P(f"  {U.unit} +{off:#x} ({U.start + off:#010x}): {kind} to {to:#010x} "
              f"({at_name(GLOBALS_AT, U.key, to) or 'no global symbol'}){'  [unit swapped in]' if not U.fate else ''}")
    P("\n== N1. library units whose object references disagree with dsd/lib_align names (not C: library pairing or "
      "naming in tools/lib_align.py / lib_rename.py; or a different library build) ==")
    for U in sorted((U for U in cut if U.lib), key=lambda x: x.unit):
        P(f"  {U.unit} [{U.start:#010x}-{U.end:#010x}]: {U.fate}")
    (MAPDIR / "cfix_list.txt").write_text("\n".join(L) + "\n")
    # proposed dsd symbols
    S = ["# rb2: symbols the project's symbols.txt lacks; the rebuild defines them as absolute symbols in the lcf",
         "# (fine while nothing moves). In range of a module: add as label/data to that module's symbols.txt.",
         "# Outside every module (hardware/shared RAM, SDK linker constants): keep as absolute (lcf) symbols."]
    users = defaultdict(set)
    for U in units:
        if U.fate:
            continue
        for n, (tgt, delta, how) in U.map.items():
            if tgt.startswith("rb2_abs_"):
                users[int(tgt[8:], 16)].add((n, U.unit, U.key))
    for a in sorted(users):
        inmod = [k for k, m in mods.items() if m["base"] <= a < m["base"] + len(m["data"])]
        names = sorted({n for n, _, _ in users[a] if not n.startswith("@")}) or sorted({n for n, _, _ in users[a]})
        us = sorted({u for _, u, _ in users[a]})
        where = (f"module {','.join(inmod)}" if inmod else "absolute")
        S.append(f"{names[0]} addr:{a:#010x}  # {where}; used by {', '.join(us[:3])}{' ...' if len(us) > 3 else ''}"
                 + (f"; other names: {', '.join(names[1:])}" if len(names) > 1 else ""))
    (MAPDIR / "symbols_proposed.txt").write_text("\n".join(S) + "\n")


# ------------------------------------------------------------------------------------------------------------- main
def main():
    t0 = time.time()
    linker = arg("--linker", "2.0/sp1p2")
    LOGS.mkdir(exist_ok=True)
    (HERE / "out").mkdir(exist_ok=True)
    say(f"rb2 full rebuild, linker {linker}")
    run([sys.executable, TOOLS / "setup_config.py"], "setup_config.log")
    mods = modules()
    fix_unit_ends(mods)
    if "--skip-delink" not in sys.argv:
        if (B / "delinks").exists():
            shutil.rmtree(B / "delinks")
        run([DSD, "delink", "--config-path", CFG, "--all-mapping-symbols"], "delink.log")
    RB.patch_cut_alignment()
    run([DSD, "lcf", "--config-path", CFG], "lcf.log")
    RB.patch_lcf()
    lcf_base = (B / "arm9.lcf").read_text()
    for d in ("src", "lib"):
        if (B / d).exists():
            shutil.rmtree(B / d)                     # objects of earlier runs must never be linked by mistake

    objs = RB.unit_objects()
    ranges = unit_ranges(mods)
    syms = load_symbols(mods)
    elf_syms = elf_symbols(B / "arm9.o")
    # global definitions of every cut object (the names a link can bind to) and their addresses
    global_names = set()
    for _, cut, _ in objs:
        for s in Obj(cut).syms:
            if s.bind != STB_LOCAL and s.shndx != SHN_UNDEF and s.name:
                global_names.add(s.name)
    globals_at = GLOBALS_AT
    globals_at.clear()
    for n, ents in syms.items():
        if n in global_names:
            for key, a, kind in ents:
                globals_at[a].append((key, n, kind))
    load_base_relocs(mods)
    # C names our compiled objects define at their unit's start (a definite address for a semantic name)
    cands = []
    our_defs = defaultdict(list)
    for listed, cut, u in objs:
        if u is None:
            continue
        src = RB.board_object(u)
        if not src.exists():
            continue
        rng = ranges[listed.name]
        cands.append((u, listed, cut, rng))
        if u.startswith("src/"):
            try:
                o = Obj(src)
            except Exception:
                continue
            cs = o.code_sections()
            for s in o.syms:
                if s.bind != STB_LOCAL and cs and s.shndx == cs[0] and (s.value & ~1) == 0 and s.name:
                    our_defs[s.name].append((rng[0], rng[1], u))
    say(f"  complete units with a board object: {len(cands)}")
    units = []
    for u, listed, cut, rng in cands:
        U = prepare(u, listed, cut, rng, mods, syms, our_defs, elf_syms,
                    lambda X: resolve(X, syms, globals_at, global_names, our_defs, elf_syms))
        units.append(U)
    per_mod, changes = write_mapping(units, mods, syms)
    rep = write_report(units, per_mod, mods, syms)
    say(f"  mapping written to mapping/*.json (changes since the last run: {dict(changes) or 'none'}); report: "
        f"mapping/report.txt {rep}")
    if "--analyze-only" in sys.argv:
        summary(units, {U.unit: U.fate for U in units if U.fate})
        return

    # post-compile pass: apply the saved mapping
    maps = {}
    for f in MAPDIR.glob("*.json"):
        for u, e in json.loads(f.read_text())["by_unit"].items():
            maps[u] = e
    abs_syms = set()
    swapped = [U for U in units if not U.fate]
    for U in swapped:
        um = {n: (n, 0, "dsd name") for n in U.map}
        um.update({n: tuple(v) for n, v in maps.get(U.unit, {}).items()})
        U.listed.parent.mkdir(parents=True, exist_ok=True)
        for n in apply_unit(U, um, []):
            if n.startswith("rb2_abs_"):
                abs_syms.add(n)
    if "--break-test" in sys.argv:
        victim = next(U for U in swapped if U.key == "ov017" and not U.lib)
        d = bytearray(victim.listed.read_bytes())
        o = Obj(victim.listed)
        k = o.code_sections()[0]
        relocated = {off + i for off, t, si, a in o.relas.get(k, []) for i in range(4)}
        j = next(i for i in range(o.secs[k]["size"]) if i not in relocated)
        d[o.secs[k]["off"] + j] ^= 0xFF
        victim.listed.write_bytes(bytes(d))
        say(f"  NEGATIVE TEST: flipped one code byte of {victim.unit} (+{j:#x}) in the rebuild copy")
    write_cfix(units, syms, our_defs, abs_syms, mods)
    lines = "".join(f"    {n} = {int(n[8:], 16):#010x};\n" for n in sorted(abs_syms))
    (B / "arm9.lcf").write_text(lcf_base.replace("SECTIONS {\n", "SECTIONS {\n" + lines, 1))
    say(f"  objects written: {len(swapped)} swapped in; {len(abs_syms)} absolute symbols in the lcf")

    fate = {U.unit: U.fate for U in units if U.fate}
    rounds = 4 if "--allow-fallback" in sys.argv else 1
    ok = False
    for rnd in range(1, rounds + 1):
        active = {U.unit for U in units if U.unit not in fate}
        lst = []
        for listed, cut, u in objs:
            lst.append(listed if u in active else cut)
        (B / "objects_rb2.txt").write_text("".join(f'"{p}"\n' for p in lst))
        shutil.copyfile(B / "objects_rb2.txt", B / "objects_stage2.txt")
        say(f"link round {rnd}: {len(active)} units from our/library objects")
        if not RB.link(2, linker):
            say("FAILED: link error (see logs/link_stage2.log)")
            sys.exit(1)
        run([sys.executable, TOOLS / "modcmp.py", "rb2"], "modcmp_rb2.log", check=False)
        txt = (LOGS / "modcmp_rb2.log").read_text()
        say("\n".join("    " + l for l in txt.splitlines()))
        rep_m = json.loads((LOGS / "modcmp_rb2.json").read_text())
        if all(d.get("ok") for d in rep_m.values()):
            ok = True
            break
        flat = json.loads((HERE / "flat_names.json").read_text())
        diff_units = Counter()
        for mod, d in rep_m.items():
            for s, e, where in d.get("ranges", [])[:1 if d.get("size_built") != d.get("size_orig") else None]:
                um = re.match(r"(\S+\.c)", where)
                if um:
                    u = flat.get(Path(um.group(1)).stem + ".o")
                    if u in active:
                        diff_units[u] += e - s
        say("  units holding differing bytes: " + ", ".join(sorted(diff_units)) if diff_units else
            "  differing bytes are not inside a swapped unit")
        if rounds == 1 or not diff_units:
            break
        for u in diff_units:
            fate[u] = f"D bytes differ after link (round {rnd})"
    chk = RB.check_modules(2)
    write_result(units, fate, ok)
    if not ok:
        say("\nFAILED: MODULES DIFFER (see logs/modcmp_rb2.log)")
        sys.exit(1)
    if not chk:
        say("\nFAILED: dsd check modules reports a mismatch")
        sys.exit(1)
    if "--break-test" in sys.argv:
        say("\nNEGATIVE TEST FAILED: the corrupted object linked to identical modules")
        sys.exit(2)
    rom_ok = None
    if "--no-rom" not in sys.argv:
        RB.rom(2)
        txt = (LOGS / "romcmp_crcfix_stage2.log").read_text() if not RB.ARM7_BIOS.exists() else \
            (LOGS / "romcmp_stage2.log").read_text()
        rom_ok = "IDENTICAL" in txt
        m = re.search(r"rebuilt .*sha1 (\w+)", txt)
        say(f"ROM: {'IDENTICAL' if rom_ok else 'DIFFERS'} sha1 {m.group(1) if m else '?'}"
            f"{' (secure-area CRC bytes from the original header: no ARM7 BIOS)' if not RB.ARM7_BIOS.exists() else ''}")
    summary(units, fate)
    say(f"done in {time.time() - t0:.0f}s")
    if rom_ok is False:
        say("FAILED: ROM differs")
        sys.exit(1)


def classname(r):
    return re.sub(r"[:(].*", "", r).strip()


def write_result(units, fate, ok):
    res = {"modules_identical": ok,
           "swapped": sorted(U.unit for U in units if U.unit not in fate),
           "cut": {u: r for u, r in sorted(fate.items())}}
    (LOGS / "rb2_result.json").write_text(json.dumps(res, indent=1))


def summary(units, fate):
    sw = [U for U in units if U.unit not in fate]
    say(f"units from our/library objects: {len(sw)} (ours {sum(not U.lib for U in sw)}, library "
        f"{sum(U.lib for U in sw)}); from cut objects: {len(fate)}")
    cls = Counter()
    for u, r in fate.items():
        cls[(classname(r), "lib" if u.startswith("lib/") else "ours")] += 1
    for (c, k), v in sorted(cls.items()):
        say(f"    {c:70} {k:4} {v}")


if __name__ == "__main__":
    main()
