"""The rebuild with merged source files. `python rebuild.py` is unchanged; this script runs the
same pipeline (rb2.py) with these differences:
 1. compiles the files listed in config/usa/files.json with the compiler and flags given there -> build/merged/obj;
 2. in the rebuild's COPY of the dsd config, replaces the per-function units inside each file's .text range by one unit
    that also owns the file's .rodata/.data/.bss ranges, so dsd cuts those ranges for it and the lcf places OUR sections
    there (the cut object of that unit is not linked);
 3. checks each merged object against the ROM before linking: functions in ROM order at the addresses in their names,
    every section's size, every byte outside relocations (code AND data), every relocation's target;
 4. writes its mapping to build/merged/mapping and copies the logs to build/merged/logs.
build/, config/, logs/ and out/ are shared with rebuild.py; every run regenerates them, so run rebuild.py last if you
want the default state there. Never run the two at the same time.

usage: python rebuild_merged.py [--only <text in the file name>] [--no-rom] [--break-merged]
  --break-merged   negative test: flips one byte of the merged objects' data after the checks; the run must fail
"""
import bisect
import json
import re
import shutil
import struct
import subprocess
import sys
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.dont_write_bytecode = True
import rbelf
import rebuild as RB
import rb2
from rbelf import (Obj, Sym, SHN_ABS, SHN_COMMON, SHN_UNDEF, SHT_NOBITS, SHT_PROGBITS, SHT_RELA, STB_GLOBAL, STB_LOCAL,
                   STT_FUNC, STT_NOTYPE, STT_SECTION)

from paths import CONFIG, EVENTS, ROOT, TOOLS

OUT = RB.HERE / "merged"
KINDS = (".text", ".rodata", ".data", ".bss")
MERGED = {}                                         # unit path -> dict(src, obj, bin, key, ranges)
SEEN = []                                           # prepared merged units
VERSIONS = {}                                       # address -> version text of a library, from our objects


def load_manifest():
    import compiler
    from libnames import lib_names
    from secure_area import build as build_secure
    only = RB.arg("--only")
    (OUT / "obj").mkdir(parents=True, exist_ok=True)
    jobs = []
    for e in json.loads((CONFIG / "files.json").read_text())["files"]:
        if only and only not in e["file"]:
            continue
        src = ROOT / e["file"]
        name = f"{e['bin']}__{e['id']}"
        obj = OUT / "obj" / f"{name}.o"
        obj.unlink(missing_ok=True)
        rng = {k: (int(a, 16), int(b, 16)) for k, (a, b) in e["ranges"].items()}
        build = e.get("build")
        cmd = build and compiler.command(e, src, obj)
        if "scripts" in e:                              # event scripts: text files, built by our own assembler
            build, cmd = "tools/scripts/asm.py", [sys.executable, "-I", str(TOOLS / "scripts/asm.py"), str(EVENTS), "--obj", str(obj)]
        if "asm" in e:                                  # secure area: assembly
            build, cmd = f"mwasmarm {e['asm']}", None
        jobs.append((src, obj, cmd))
        key = e["bin"] if e["bin"] in ("arm9", "itcm", "dtcm") else f"ov{int(e['bin'][2:]):03d}"
        # "align" (mg1): the original linker started each data section on this boundary (its lcf had ALIGNALL(4), which
        # rebuild.py removes); prepare() checks the resulting addresses and padding against the ROM
        MERGED[f"src/merged/{name}.c"] = dict(src=src, obj=obj, bin=e["bin"], key=key, ranges=rng, name=name,
                                              align=e.get("align", 1),
                                              partials={int(a, 16) for a in e.get("partials", [])},
                                              # words dsd takes for a pointer although they are plain values
                                              # sections of variables nothing refers to: not in the ROM, the original linker
                                              # dropped them (name tables); prepare() checks that nothing uses them
                                              dropped=set(e.get("not_in_rom", [])),
                                              # library file (lt1): its real names, and where its version string stands
                                              names=lib_names(e["id"]) if "lib" in e else {}, lib="lib" in e,
                                              version=int(e["version"], 16) if "version" in e else None,
                                              plain={int(a, 16) for a in e.get("not_pointers", [])},
                                              # numbers written as assembly (dcd) between functions: compared like code,
                                              # but not a function and in no unit of dsd
                                              tables={int(a, 16) for a in e.get("tables", [])},
                                              # crt0: its .rodata (module parameters) stands inside the code area
                                              rodata_in_text=e.get("rodata_in_text", False), asm="asm" in e)
        print(f"  merged file {e['file']}: compiled with {build} {' '.join(e['flags'])}")

    def compile_one(j):
        src, obj, cmd = j
        if cmd is None:
            return build_secure(obj) and f"assembly failed: {src}"
        p = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, stdin=subprocess.DEVNULL)
        return f"compile failed: {src}\n{p.stdout}{p.stderr}" if p.returncode or not obj.exists() else ""
    with ThreadPoolExecutor(10) as ex:                  # one compiler process per file, ten at a time
        bad = [x for x in ex.map(compile_one, jobs) if x]
    if bad:
        sys.exit("\n".join(bad))


def merge_units(mods):
    """edit the copied delinks.txt: one unit per merged file instead of its functions' units"""
    names = json.loads((RB.HERE / "flat_names.json").read_text())
    # arm9's code ends at 020EE560; dsd counted the constants up to 020EE998 as code (three library files own them)
    dl = mods["arm9"]["cfg"] / "delinks.txt"
    t = dl.read_text()
    for x, y in (("end:0x020ee998 kind:code", "end:0x020ee560 kind:code"), ("start:0x020ee998 end:0x0211cd9c", "start:0x020ee560 end:0x0211cd9c")):
        if t.count(x) != 1:
            sys.exit(f"arm9 delinks.txt: {x} not found once")
        t = t.replace(x, y)
    dl.write_text(t)
    # dtcm: its data ends at 027E0058 and 027E0068; the module counts the linker's ALIGN(32) behind both
    dl = mods["dtcm"]["cfg"] / "delinks.txt"
    t = dl.read_text()
    for x, y in (("end:0x027e0060 kind:data", "end:0x027e0058 kind:data"), ("end:0x027e0080 kind:bss", "end:0x027e0068 kind:bss")):
        if t.count(x) != 1:
            sys.exit(f"dtcm delinks.txt: {x} not found once")
        t = t.replace(x, y)
    dl.write_text(t)
    for unit, m in MERGED.items():
        dl = mods[m["key"]]["cfg"] / "delinks.txt"
        head, *blocks = re.split(r"\n(?=\S+:\n)", dl.read_text())
        lo, hi = m["ranges"].get(".text", (0, 0))       # data only: no function unit is replaced
        keep, pos, at, n = [], lo, None, 0
        fns = [int(x, 16) for x in re.findall(r"kind:function\S* addr:(0x[0-9a-f]+)",
                                              (mods[m["key"]]["cfg"] / "symbols.txt").read_text())]
        for b in blocks:
            secs = [(k, int(s, 16), int(e, 16)) for k, s, e in
                    re.findall(r"(\.\w+)\s+start:(0x[0-9a-f]+) end:(0x[0-9a-f]+)", b)]
            hit = [x for x in secs for a, z in m["ranges"].values() if x[1] < z and a < x[2]]
            if not hit:
                keep.append(b)
                continue
            rest = None
            if len(secs) == 1 and secs[0][0] == ".text" and secs[0][1] < hi < secs[0][2] and \
                    any(x["key"] == m["key"] and x["ranges"].get(".text", (0, 0))[0] == hi for x in MERGED.values()):
                # a library unit that runs over our border into the next merged file: that file gets the rest (lt1)
                rest = b.replace(f"start:{secs[0][1]:#010x}", f"start:{hi:#010x}")
                secs = [(secs[0][0], secs[0][1], hi)]
            if (pos in m["tables"] or m["asm"]) and len(secs) == 1 and secs[0][1] > pos:
                pos = secs[0][1]
            if len(secs) == 1 and 0 < secs[0][1] - pos < 4 and secs[0][1] % 4 == 0:
                pos = secs[0][1]                        # filler behind a THUMB function; prepare() checks that it is zero (lt1)
            # a unit that is not complete on its own must be named in the manifest ("partials", st12): it differs only
            # in the per-function build; prepare() still compares every byte of the merged object with the ROM
            if len(secs) != 1 or secs[0][0] != ".text" or secs[0][1] != pos or secs[0][2] > hi or \
                    ("\n    complete" not in b) != (secs[0][1] in m["partials"]):
                sys.exit(f"{unit}: cannot replace unit {b.splitlines()[0]} (incomplete, or not tiling at {pos:#x})")
            at = len(keep) if at is None else at
            # a unit may hold more than one function (ov00 0x02203E60 also holds 0x02203EA0)
            pos, n = secs[0][2], n + max(1, sum(secs[0][1] <= x < secs[0][2] for x in fns))
            if rest:
                keep.append(rest)
        if pos in m["tables"] or m["asm"]:              # numbers behind the last function; prepare() compares them
            pos = hi
        if pos != hi:
            sys.exit(f"{unit}: the per-function units end at {pos:#x}, not {hi:#x}")
        if at is None:                                  # data only: behind the unit whose data ends where ours starts
            own = [i for i, b in enumerate(keep) for k, (a, z) in m["ranges"].items()
                   if re.search(rf"^\s+\{k}\s+start:\S+ end:{a:#010x}$", b, re.M)]
            if own:
                at = max(own) + 1
            elif m["key"] == "dtcm":                    # only our own files, in manifest order
                at = len(keep)
            else:                                       # nothing in front has a unit (library): in front of the next file
                own = [i for i, b in enumerate(keep) for k, (a, z) in m["ranges"].items()
                       if re.search(rf"^\s+\{k}\s+start:{z:#010x} end:", b, re.M)]
                if not own and keep:                    # a module without any unit (ov04): ours is the first
                    sys.exit(f"{unit}: no unit ends where it starts or starts where it ends; list a neighbour first")
                at = min(own, default=0)
        blk = f"{unit}:\n    complete\n" + "".join(
            f"    {k:11} start:{m['ranges'][k][0]:#010x} end:{m['ranges'][k][1]:#010x}\n" for k in KINDS
            if k in m["ranges"])
        keep.insert(at, blk)
        dl.write_text("\n".join([head] + keep))
        names[m["name"] + ".o"] = unit
        m["functions"] = n
        print(f"  {m['key']}: {n} function units -> {unit}")
        # dsd runs a data symbol on to the next symbol; a range that ends inside one needs a symbol at its end
        sf = mods[m["key"]]["cfg"] / "symbols.txt"
        st = sf.read_text()
        for k, (a, z) in m["ranges"].items():
            end = re.search(rf"^\s+\{k}\s+start:\S+ end:(0x[0-9a-f]+)", head, re.M).group(1)
            if (k != ".text" or m["rodata_in_text"]) and z != int(end, 16) and f"addr:{z:#010x}" not in st:
                nm = f"data_{m['key']}_{z:08x}"
                st = st.rstrip("\n") + f"\n{nm} kind:{'bss' if k == '.bss' else 'data(any)'} addr:{z:#010x}\n"
                print(f"  {m['key']}: symbol {nm} added at the end of the file's {k} (config copy only)")
        sf.write_text(st)
    (RB.HERE / "flat_names.json").write_text(json.dumps(names, indent=0))


def align_lcf():
    """a section of ours that ends before its range does (next file's alignment): let the linker pad it"""
    p = RB.B / "arm9.lcf"
    t = p.read_text()
    for unit, m in MERGED.items():
        for k in m["ranges"]:
            line = f"        {m['name']}.o({k})\n"
            if t.count(line) != 1:
                sys.exit(f"lcf: {line.strip()} found {t.count(line)} times")
            if k != ".text" and m["ranges"][k][1] % 4 == 0:     # st13: a range may end on a halfword, nothing to pad
                t = t.replace(line, line + "        . = ALIGN(4);\n")
    # dtcm: arm9's table of autoloads holds the sizes with this alignment (96 and 32 bytes)
    for k in ("DATA", "BSS"):
        line = f"        . = ALIGN(4);\n        DTCM_{k}_END = .;\n"
        if t.count(line) != 1:
            sys.exit(f"lcf: end of dtcm's {k} not found once")
        t = t.replace(line, line.replace("ALIGN(4)", "ALIGN(32)"))
    p.write_text(t)


def fill_gaps():
    """what no unit of ours holds stands in dsd's gap objects, cut from the ROM. The version texts (02000B8C to 02000C34) are written
    into theirs from OUR objects; everything else there must be zeros of the linker's alignment, or the run stops"""
    A, Z, zero = 0x02000B8C, 0x02000C34, 0
    for p in sorted((RB.B / "delinks").glob("_dsd_gap@*.o")):
        o, raw = Obj(p), bytearray(p.read_bytes())
        for k, s in enumerate(o.secs):
            if not s["flags"] & 2 or not s["size"]:
                continue
            if s["type"] == SHT_NOBITS:
                zero += s["size"]
                continue
            if any(x.shndx == k and x.name == "data_arm9_02000b8c" for x in o.syms):
                new = bytearray(Z - A)
                for a, d in VERSIONS.items():
                    new[a - A:a - A + len(d)] = d
                if len(new) != s["size"] or bytes(new) != bytes(s["data"]) or o.relas.get(k):
                    sys.exit(f"FAILED: the version texts of our {len(VERSIONS)} objects are not the ROM's")
                raw[s["off"]:s["off"] + s["size"]] = new
                p.write_bytes(raw)
                print(f"  version texts: {len(new)} bytes from {len(VERSIONS)} of our objects")
            elif any(s["data"]) or o.relas.get(k):
                sys.exit(f"FAILED: {p.name} {s['name']} holds bytes of the ROM that no source file gives")
            else:
                zero += s["size"]
    print(f"  cut from the ROM: nothing; {zero} bytes of zeros between sections (alignment)")


def real_addr(name):
    """address a function name means: the address in the name, or the table of real names (config/usa/names.json)"""
    from libnames import REAL
    m = rb2.ADDR_RE.search(name)
    return REAL.get(name, int(m.group(1), 16) if m else None)


def prepare(u, listed, cut, rng, mods, resolver):
    U = rb2.Unit()
    m = MERGED[u]
    U.unit, U.listed, U.cut, U.fate, U.notes, U.lib, U.split = u, listed, cut, None, [], False, False
    U.key, U.start, U.end, _ = rng
    U.errors, U.raw, U.obs, U.map = [], [], defaultdict(list), {}
    o = U.obj = Obj(m["obj"])
    U.cutobj = Obj(cut)
    U.ranges = m["ranges"]
    U.place = []                                    # (section, address) in object order

    def fail(why):
        sys.exit(f"MERGED FILE NOT IDENTICAL: {u}: {why}")
    if any(s.shndx == SHN_COMMON for s in o.syms):
        fail("common symbols")
    def addr(name):
        name = re.sub(r"\$\d+$", "", name) if m["lib"] else name
        a = m["names"].get(name)                    # 0 is a value too (SDK_SYS_STACKSIZE)
        return real_addr(name) if a is None else a
    if m["lib"] and not m["asm"]:                   # what the original linker left out, because nothing uses it
        from libdrop import drop_unused
        gone = drop_unused(o, addr)
        if gone:
            print(f"  {u}: not in the ROM, left out: {len(gone)} functions and variables")
    for k in o.code_sections():
        # the version string of a library stands near the start of arm9, in another file's range: compared here and
        # referred to there, not linked from this object
        if o.secs[k]["name"] == ".version" and m["version"]:
            if bytes(rb2.rom_bytes(mods, U.key, m["version"], o.secs[k]["size"])) != bytes(o.secs[k]["data"]):
                fail(f"version string differs from the ROM at {m['version']:#x}")
            VERSIONS[m["version"]] = bytes(o.secs[k]["data"])
            o.secs[k]["flags"] = 0
            o.relas.pop(k, None)
            for s in o.syms:
                if s.shndx == k:
                    s.shndx = SHN_UNDEF
    if m["lib"]:
        # projects name the same function differently: a name whose address is known goes by that address from here on,
        # and the resolver compares it with the place the ROM reaches (lt1)
        for s in o.syms:
            if s.shndx == SHN_UNDEF and s.name and addr(s.name) is not None:
                s.name = f"sub_{addr(s.name):08X}"
    if m["rodata_in_text"]:
        for k in o.data_sections():
            if o.secs[k]["name"] == ".rodata":
                o.secs[k]["name"], o.secs[k]["flags"] = ".text", o.secs[k]["flags"] | 4
    fn_at = {s.shndx: s for s in o.syms if s.type == STT_FUNC and s.name and s.name[0] != "$"}
    pos = {k: m["ranges"][k][0] for k in m["ranges"]}
    count = 0
    for k in sorted(o.code_sections(), key=lambda k: m["rodata_in_text"] and k not in fn_at) + o.data_sections():
        s = o.secs[k]
        kind = ".text" if k in o.code_sections() else s["name"]
        if kind in m["dropped"] and s["type"] == SHT_NOBITS:
            if kind in pos or any(o.syms[r[2]].shndx == k for l in o.relas.values() for r in l):
                fail(f"{kind} is listed as not in the ROM, but has a range or is used")
            print(f"  {u}: {kind} ({s['size']} bytes, used by nothing) left out, it is not in the ROM")
            continue
        if kind not in pos:
            fail(f"section {s['name']} has no range in the manifest")
        if kind != ".text":
            s["align"] = max(s["align"], m["align"])
        al = max(1, s["align"])
        a = (pos[kind] + al - 1) & ~(al - 1)
        if kind == ".text" and m["asm"]:                # one section with all functions: each name must stand at its address
            lab = [x for x in o.syms if x.shndx == k and x.bind == STB_GLOBAL and x.name]
            count += len(lab)
            for x in lab:
                if addr(x.name) != a + (x.value & ~1):
                    fail(f"{x.name} stands at {a + x.value:#x}")
        elif kind == ".text" and a in m["tables"] and k not in fn_at:
            pass                                        # numbers, not a function
        elif kind == ".text":
            count += a not in m["tables"]
            f = fn_at.get(k)
            want = addr(f.name) if f else None
            if want != a:
                fail(f"function {f.name if f else '?'} falls at {a:#x}")
        if s["type"] != SHT_NOBITS:
            rel = o.relas.get(k, [])
            rom = rb2.rom_bytes(mods, U.key, a, s["size"])
            if any(rb2.rom_bytes(mods, U.key, pos[kind], a - pos[kind])):
                fail(f"non-zero padding before {a:#x}")
            if rb2.masked(rom, rel) != rb2.masked(s["data"], rel):
                bad = next(i for i, (x, y) in enumerate(zip(rb2.masked(rom, rel), rb2.masked(s["data"], rel))) if x != y)
                fail(f"{kind} bytes differ from the ROM at {a + bad:#x}")
        U.place.append((k, a))
        pos[kind] = a + s["size"]
    if count != m["functions"]:
        fail(f"{count} functions, the range holds {m['functions']}")
    for kind, p in pos.items():
        e = m["ranges"][kind][1]
        if not 0 <= e - p < 4 or (kind != ".bss" and any(rb2.rom_bytes(mods, U.key, p, e - p))):
            fail(f"{kind} ends at {p:#x}, its range at {e:#x}")
    at = dict(U.place)
    offs = set()
    for k, a in U.place:
        for off, t, si, ad in o.relas.get(k, []):
            P, s = a + off, o.syms[si]
            offs.add(P)
            val, blx = rbelf.decode(t, rb2.rom_bytes(mods, U.key, P, 4), P)
            base = (val - ad - rbelf.kbias(t)) & 0xFFFFFFFF
            if s.shndx in at:
                ours = at[s.shndx] + (s.value if s.type != STT_SECTION else 0)
                if not rb2.same(ours, base, blx):
                    fail(f"reference at {P:#x} to {s.name}: ours {ours:#x}, ROM {base:#x}")
                continue
            if s.shndx != SHN_UNDEF:
                fail(f"reference at {P:#x} to {s.name} in an unplaced section")
            U.obs[s.name].append((P - U.start, t, ad, base, blx, None))
    resolver(U)
    if U.fate:
        fail(U.fate)
    for a, z in m["ranges"].values():
        for frm, kind, to in rb2.BASE_RELOCS.get(U.key, {}).get("in", lambda s, e: [])(a, z):
            if frm not in offs and frm not in m["plain"]:
                U.raw.append((frm - U.start, kind, to))
    if U.raw:
        fail(f"dsd has relocations our object lacks: {U.raw}")
    SEEN.append(U)
    print(f"  {u}: {count} functions, " + ", ".join(f"{k} {pos[k] - m['ranges'][k][0]} bytes" for k in pos) +
          f", {len(offs)} references: equal to the ROM")
    return U


def write_elf(path, eflags, sections, syms, relas):
    """rbelf.write for allocated sections of any kind: sections = [(name, type, flags, data or size, align)]"""
    nloc = sum(1 for s in syms if s.bind == STB_LOCAL)
    if any(s.bind != STB_LOCAL for s in syms[:nloc]):
        raise ValueError("locals must come first")
    shstr, strtab = bytearray(b"\0"), bytearray(b"\0")

    def put(tab, n):
        o = len(tab)
        tab.extend(n.encode("latin-1") + b"\0")
        return o
    symb = b"".join(struct.pack("<IIIBBH", put(strtab, s.name) if s.name else 0, s.value, s.size, s.info, s.other,
                                s.shndx) for s in syms)
    body, hdrs = bytearray(52), [(0,) * 10]

    def add(b, al=4):
        body.extend(b"\0" * (-len(body) % al))
        o = len(body)
        body.extend(b)
        return o
    n = len(sections)
    symk = n + 1 + sum(1 for k in relas if relas[k])
    for name, ty, fl, data, al in sections:
        o = add(b"" if ty == SHT_NOBITS else data, max(4, al))
        hdrs.append((put(shstr, name), ty, fl, 0, o, data if ty == SHT_NOBITS else len(data), 0, 0, al, 0))
    for k in range(1, n + 1):
        if relas.get(k):
            b = b"".join(struct.pack("<IIi", o, (si << 8) | t, a) for o, t, si, a in sorted(relas[k]))
            hdrs.append((put(shstr, ".rela" + sections[k - 1][0]), SHT_RELA, 0, 0, add(b), len(b), symk, k, 4, 12))
    hdrs.append((put(shstr, ".symtab"), rbelf.SHT_SYMTAB, 0, 0, add(symb), len(symb), symk + 1, nloc, 4, 16))
    hdrs.append((put(shstr, ".strtab"), rbelf.SHT_STRTAB, 0, 0, add(strtab, 1), len(strtab), 0, 0, 1, 0))
    nm = put(shstr, ".shstrtab")
    hdrs.append((nm, rbelf.SHT_STRTAB, 0, 0, add(shstr, 1), len(shstr), 0, 0, 1, 0))
    shoff = add(b"")
    for h in hdrs:
        body += struct.pack("<10I", *h)
    struct.pack_into("<16sHHIIIIIHHHHHH", body, 0, b"\x7fELF\x01\x01\x01" + b"\0" * 9, 1, 40, 1, 0, 0, shoff, eflags,
                     52, 0, 0, 40, len(hdrs), len(hdrs) - 1)
    Path(path).write_bytes(bytes(body))


def apply_unit(U, umap):
    """the object the linker reads: our compiled sections as they are; external names replaced by dsd's; dsd's own
    names for the functions and data in the file's ranges added (other objects refer to them)"""
    o = U.obj
    new = {k: i + 1 for i, (k, a) in enumerate(U.place)}
    at = dict(U.place)
    sections = []
    for k, a in U.place:
        s = o.secs[k]
        d = s["size"] if s["type"] == SHT_NOBITS else bytearray(s["data"])
        if "--break-merged" in sys.argv and s["name"] == ".rodata":
            d[0] ^= 0xFF
            print(f"  NEGATIVE TEST: flipped one .rodata byte of {U.unit}")
        sections.append((".text" if s["flags"] & 4 else s["name"], s["type"], s["flags"], d, max(1, s["align"])))
    syms, secsym = [Sym("", 0, 0, 0, 0, 0)], {}
    for k, a in U.place:
        secsym[k] = len(syms)
        syms.append(Sym("", 0, 0, STT_SECTION, 0, new[k]))
    symmap = {}
    for i, s in enumerate(o.syms):
        if s.shndx in at and s.type != STT_SECTION and s.name and s.type != 4:
            symmap[i] = len(syms)
            syms.append(s.copy(info=s.type, shndx=new[s.shndx], size=0))
    selfsym = {}

    def locate(a):
        for k, p in U.place:
            if p <= a < p + o.secs[k]["size"]:
                return k, a - p
        # a label in the padding behind a section (prepare() found those bytes 0 in the ROM): dsd puts one there when a plain
        # number elsewhere looks like that address. The section in front takes those bytes
        front = [(p, k) for k, p in U.place if p <= a]
        if front:
            p, k = max(front)
            e = p + o.secs[k]["size"]
            behind = [q for _, q in U.place if q > a]
            d = sections[new[k] - 1][3]
            if a - e < 4 and behind and min(behind) - e < 4 and isinstance(d, bytearray):
                if len(d) < min(behind) - p:            # the linker wants the label inside: the padding joins this section
                    d.extend(bytes(min(behind) - p - len(d)))
                print(f"  {U.unit}: label at {a:#x} stands in padding; probably a number taken for a pointer")
                return k, a - p
        raise RuntimeError(f"{U.unit}: {a:#x} is not in a placed section")
    for n, (tgt, delta, how) in umap.items():
        if tgt == "@self":
            k, v = locate(U.start + delta)
            selfsym[n] = len(syms)
            syms.append(Sym(f"rb2_self_{U.start + delta:08x}", v, 0, STT_NOTYPE, 0, new[k]))
    # dsd's global names in the cut object, by address
    c, defs, starts = U.cutobj, [], {}
    for k in c.code_sections() + c.data_sections(ignore=()):
        nm = c.secs[k]["name"]
        kind = ".text" if c.secs[k]["flags"] & 4 else nm
        starts[k] = U.ranges[kind][0]
    for s in c.syms:
        if s.bind != STB_LOCAL and s.name and s.shndx != SHN_UNDEF:
            defs.append((starts[s.shndx] + s.value, s))
    defidx = {}
    for a, s in defs:
        # the lowest bit marks Thumb code; in data an odd address is just an odd address
        t = a & 1 if c.secs[s.shndx]["flags"] & 4 else 0
        k, v = locate(a - t)
        defidx[s.name] = len(syms)
        syms.append(s.copy(value=v | t, size=max(0, min(s.size, o.secs[k]["size"] - v)), shndx=new[k],
                           info=(STB_GLOBAL << 4) | s.type))
    undef = {}

    def ext(name):
        if name in defidx:
            return defidx[name]
        if name not in undef:
            undef[name] = len(syms)
            syms.append(Sym(name, 0, 0, STB_GLOBAL << 4, 0, SHN_UNDEF))
        return undef[name]
    relas = {}
    for k, a in U.place:
        lst = relas.setdefault(new[k], [])
        for off, t, si, ad in o.relas.get(k, []):
            s = o.syms[si]
            if s.shndx in at:
                lst.append((off, t, secsym[s.shndx] if s.type == STT_SECTION else symmap[si], ad))
                continue
            tgt, delta, how = umap[s.name]
            lst.append((off, t, selfsym[s.name], ad) if tgt == "@self" else (off, t, ext(tgt), ad + delta))
    write_elf(U.listed, o.eflags, sections, syms, relas)
    return list(undef)


def main():
    OUT.mkdir(exist_ok=True)
    print("rebuild with merged source files")
    load_manifest()
    rb2.MAPDIR = OUT / "mapping"
    board, fix, lcf, prep, app = RB.board_object, rb2.fix_unit_ends, RB.patch_lcf, rb2.prepare, rb2.apply_unit
    RB.board_object = lambda u: MERGED[u]["obj"] if u in MERGED else board(u)

    def fix2(mods):
        r = fix(mods)
        merge_units(mods)
        return r
    rb2.fix_unit_ends = fix2

    def lcf2():
        lcf()
        align_lcf()
    RB.patch_lcf = lcf2
    uranges = rb2.unit_ranges

    def uranges2(mods):
        out = uranges(mods)
        for m in MERGED.values():
            if ".text" not in m["ranges"]:              # data only: the unit starts at its first range
                a, z = next(iter(m["ranges"].values()))
                out[m["name"] + ".o"] = (m["key"], a, z, True)
        return out
    rb2.unit_ranges = uranges2
    # every merged file is checked before the run stops, so one run lists all that differ
    failed = []

    def prepare2(u, listed, cut, rng, mods, syms, our_defs, elf, resolver=None):
        if u not in MERGED:
            return prep(u, listed, cut, rng, mods, syms, our_defs, elf, resolver)
        try:
            return prepare(u, listed, cut, rng, mods, resolver)
        except SystemExit as e:
            failed.append(str(e))
            return None
    rb2.prepare = prepare2
    wmap = rb2.write_mapping

    def write_mapping2(*a):
        if failed:
            print("\n".join(failed))
            sys.exit(f"FAILED: {len(failed)} merged files differ from the ROM (listed above)")
        if not RB.arg("--only"):
            fill_gaps()
        return wmap(*a)
    rb2.write_mapping = write_mapping2
    rb2.apply_unit = lambda U, um, extra: apply_unit(U, um) if U.unit in MERGED else app(U, um, extra)
    try:
        rb2.main()
        res = json.loads((RB.LOGS / "rb2_result.json").read_text())
        nf = sum(m["functions"] for m in MERGED.values())
        linked = [u for u in MERGED if u in set(res["swapped"])]
        used = (RB.B / "objects_rb2.txt").read_text()
        for u, m in MERGED.items():
            if used.count(f"{m['name']}.o") != 1 or f"delinks\\src\\merged\\{m['name']}.o" in used:
                sys.exit(f"FAILED: {u} was not linked from our object")
        print(f"merged files linked from our objects: {len(linked)} of {len(MERGED)}, holding {nf} functions and their "
              f"data; from cut objects: {len(res['cut'])}")
    finally:
        shutil.copytree(RB.LOGS, OUT / "logs", dirs_exist_ok=True)


if __name__ == "__main__":
    main()
