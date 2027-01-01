"""link_by_name.py: links the compiled objects of the merged files BY NAME.

rebuild_merged.py binds every reference by the ROM's address (it renames our symbols to dsd's). Here the objects of
build/merged/obj keep their own names; a reference goes to the name the C file uses, or to the name the table link_names.json gives
for it. The ROM is only used at the end, to compare. Run rebuild_merged.py first: it compiles and leaves build/arm9.lcf.

usage: python link_by_name.py [--table FILE] [--out DIR] [--shift] [--wrong OLD=NEW[+OFFSET]]
  --shift   32 to 1952 bytes of filler in front of every object: not compared with the ROM; every relocation is checked instead
  --wrong   negative test: changes one entry of the table in memory; the run must fail
  --objs    folder with objects of edited copies that take the place of ours (edit_build.py); not compared with the ROM
Names of the SDK's linker script are defined as config/usa/bindings.json says (or already are, in build/arm9.lcf)."""
import json
import re
import shutil
import struct
import subprocess
import sys
from collections import Counter, defaultdict
from pathlib import Path

sys.dont_write_bytecode = True
from paths import COMPILERS, CONFIG, MODULES, WORK as R
import rbelf
from rbelf import Obj, Sym
from rebuild_merged import write_elf
from libnames import REAL, lib_names
from ournames import old_names
from libdrop import drop_unused


def arg(n, d=None):
    return sys.argv[sys.argv.index(n) + 1] if n in sys.argv else d


class File:
    """a compiled object, as the compiler wrote it, without what the original linker dropped"""
    def __init__(self, e):
        self.e = e
        self.name = f"{e['bin']}__{e['id']}"
        self.key = e["bin"] if e["bin"] in ("arm9", "itcm", "dtcm") else f"ov{int(e['bin'][2:]):03d}"
        p = Path(arg("--objs", "-")) / f"{self.name}.o"  # an edited copy, compiled by edit_build.py
        o = self.o = Obj(p if p.is_file() else R / "merged/obj" / f"{self.name}.o")
        old_names(o, e["id"])
        lib = "lib" in e
        if lib and "asm" not in e:
            nm = lib_names(e["id"])

            def addr(n):
                n = re.sub(r"\$\d+$", "", n)
                m = re.search(r"([0-9A-Fa-f]{8})$", n)
                return nm[n] if nm.get(n) is not None else REAL.get(n, int(m.group(1), 16) if m else None)
            drop_unused(o, addr)
        txt = e.get("rodata_in_text")
        fn = {s.shndx for s in o.syms if s.type == 2 and s.name and s.name[0] != "$"}
        self.secs = []                                  # (section, name in the linked object)
        for k in sorted(o.code_sections(), key=lambda k: bool(txt) and k not in fn) + o.data_sections():
            s = o.secs[k]
            if s["name"] in e.get("not_in_rom", []) and s["type"] == 8:
                continue
            kd = ".version" if s["name"] == ".version" and "version" in e else ".text" if s["flags"] & 4 else s["name"]
            if txt and kd == ".rodata":
                kd = ".text"
            self.secs.append((k, kd))
        if txt:                                         # crt0: functions first, then its constants
            self.secs.sort(key=lambda x: x[1] == ".text" and x[0] not in fn)


def bind(files, T):
    """what each outside name of each file means: (file, name) -> (name in the link, offset); and the names nothing defines"""
    defs, twice = {}, []
    for f in files:
        have = {k for k, _ in f.secs}
        loc = T["local"].get(f.name, [])
        for s in f.o.syms:
            if s.bind and s.shndx in have and s.name and s.name not in loc:
                if s.name in defs:
                    twice.append(f"{s.name}: {defs[s.name][0].name}, {f.name}")
                defs[s.name] = (f, s)
    if twice:
        sys.exit("FAILED: defined twice: " + "; ".join(twice))
    out, missing = {}, defaultdict(set)
    for f in files:
        have = {k for k, _ in f.secs}
        for k, _ in f.secs:
            for off, t, si, ad in f.o.relas.get(k, []):
                s = f.o.syms[si]
                if s.shndx in have:
                    continue
                if s.shndx != 0:
                    sys.exit(f"FAILED: {f.name}: {s.name} lies in a section that is not linked")
                if s.name in T.get("wrong", {}):            # --wrong goes before the name's own definition
                    out[f.name, s.name] = tuple(T["wrong"][s.name][:2])
                    continue
                e = T["files"].get(f.name, {}).get(s.name) or (None if s.name in defs else T["names"].get(s.name))
                if e:
                    if e[0] not in defs:
                        sys.exit(f"FAILED: table: {s.name} -> {e[0]}, which nothing defines")
                    if defs[e[0]][0].key != e[2]:
                        sys.exit(f"FAILED: table: {s.name} -> {e[0]} stands in {defs[e[0]][0].key}, not {e[2]}")
                    out[f.name, s.name] = (e[0], e[1])
                elif s.name in defs:
                    out[f.name, s.name] = (s.name, 0)
                else:
                    missing[s.name].add(f.name)
    unused = [n for n in T["names"] if not any(b == n for _, b in out)] if len(files) > 500 else []
    return defs, out, missing, unused


def numbers(missing, T, lcf):
    """names that are still plain numbers: (file or None, name) -> value"""
    out = {}
    for n, fs in missing.items():
        if re.search(rf"^\s+{re.escape(n)} = ", lcf, re.M):
            continue                                    # the linker script defines it already
        if n in T["linker"]:
            out[None, n] = int(T["linker"][n], 16)
        elif n in T["version"]:
            for f in fs:
                out[f, n] = int(T["version"][n][f], 16)
        elif n in T["overlay_open"]:
            for f in fs:
                out[None, n] = int(T["overlay_open"][n][f], 16)
        else:
            sys.exit(f"FAILED: nothing defines {n} (used by {sorted(fs)[:3]})")
    return out


def write(f, path, T, bound, num, versions):
    o = f.o
    new = {k: i + 1 for i, (k, _) in enumerate(f.secs)}
    sections = []
    for k, kd in f.secs:
        s = o.secs[k]
        sections.append((kd, s["type"], s["flags"], s["size"] if s["type"] == 8 else bytes(s["data"]),
                         max(1, s["align"], f.e.get("align", 1) if kd not in (".text", ".version") else 1)))
    syms = [Sym("", 0, 0, 0, 0, 0)] + [Sym("", 0, 0, 3, 0, i + 1) for i in range(len(f.secs))]   # one section symbol each
    idx = {i: new[s.shndx] for i, s in enumerate(o.syms) if s.type == 3 and s.shndx in new}
    loc = T["local"].get(f.name, [])
    order = sorted((s.bind != 0 and s.name not in loc, i) for i, s in enumerate(o.syms) if s.shndx in new and s.type not in (3, 4))
    for g, i in order:
        s = o.syms[i]
        idx[i] = len(syms)
        syms.append(s.copy(shndx=new[s.shndx], info=(1 << 4 if g else 0) | s.type, size=0))
    und = {}
    relas = defaultdict(list)
    for k, _ in f.secs:
        for off, t, si, ad in o.relas.get(k, []):
            s = o.syms[si]
            if s.shndx in new:
                relas[new[k]].append((off, t, idx[si], ad))
                continue
            if (f.name, s.name) in bound:
                n, d = bound[f.name, s.name]
            elif s.name in versions:
                n, d = versions[s.name], 0
            else:
                n, d = (f"{s.name}__{f.name}" if (f.name, s.name) in num else s.name), 0
            own = next((i for i, x in enumerate(syms) if x.name == n and x.bind), None) if n not in und else und[n]
            if own is None:
                own = und[n] = len(syms)
                syms.append(Sym(n, 0, 0, 1 << 4, 0, 0))
            relas[new[k]].append((off, t, own, ad + d))
    write_elf(path, o.eflags, sections, syms, relas)


def main():
    T = json.loads(Path(arg("--table", CONFIG / "link_names.json")).read_text())
    if arg("--wrong"):
        a, b = arg("--wrong").split("=")
        b, _, d = b.partition("+")
        old = T["names"].get(a, [a, 0, None])
        T["names"][a] = T.setdefault("wrong", {})[a] = [b, int(d or "0", 0), old[2]]
        print(f"NEGATIVE TEST: {a}: {old} -> {T['names'][a]}")
    out = Path(arg("--out", R / "linked"))
    if out.exists():
        shutil.rmtree(out)
    (out / "build").mkdir(parents=True)
    files = [File(e) for e in json.loads((CONFIG / "files.json").read_text())["files"]]
    defs, bound, missing, unused = bind(files, T)
    lcf = (R / "link/arm9.lcf").read_text()
    b = next((p for p in (Path(arg("--bindings", "-")), CONFIG / "bindings.json")
              if p.is_file()), None)
    const = {n: v for n, (v, _) in json.loads(b.read_text())["constants"].items() if v} if b else {}
    tail = "" if "SDK_SECTION_ARENA_START" in lcf or not b else \
        "    .arena.MAIN : {\n        . = ALIGN(32);\n        SDK_SECTION_ARENA_START = .;\n    } > SPACE\n"
    tail += "".join(f"    {n} = {v};\n" for n, v in const.items() if not re.search(rf"^\s+{n} = ", lcf, re.M))
    i = lcf.rstrip().rindex("}")
    lcf = lcf[:i] + tail + "}\n"
    num = numbers(missing, T, lcf)
    lcf = re.sub(r"    rb2_abs_\w+ = \w+;\n", "", lcf)
    # padding objects go: the alignment of our sections gives the same bytes. Version texts come from our objects' .version sections
    v = sorted((int(f.e["version"], 16), f) for f in files if "version" in f.e)
    lines = "".join(f"        . = ALIGN(4);\n        {f.name}.o(.version)\n" for _, f in v) + "        . = ALIGN(4);\n"
    mark = "        _dsd_gap@main_0.o(.text)\n"
    if lines not in lcf:
        if lcf.count(mark) != 1:
            sys.exit("lcf: place of the version texts not found")
        lcf = lcf.replace(mark, lines).replace(".init,\n", ".init,\n    .version,\n", 1)
    lcf = re.sub(r"        _dsd_gap@\S+\(\.\w+\)\n(        \. = ALIGN\(4\);\n)?", "", lcf)
    versions = {}
    for f in files:                                     # a version text named by another file's symbol
        for s in f.o.syms:
            if s.name in T["version"] and s.bind and s.shndx in {k for k, d in f.secs}:
                versions[s.name] = s.name
    lcf = lcf.replace("SECTIONS {\n", "SECTIONS {\n" + "".join(
        f"    {n if f is None else n + '__' + f} = {a:#010x};\n" for (f, n), a in sorted(num.items(), key=str)), 1)
    objs = []
    for f in files:
        p = out / f"{f.name}.o"
        write(f, p, T, bound, {k: a for k, a in num.items() if k[0]}, versions)
        objs.append(p)
    if "--shift" in sys.argv:
        from shiftfill import filler
        res, k = [], 0
        for l in lcf.splitlines(True):
            m = re.match(r"\s+(\S+)\.o\((\.\w+)\)\s*$", l)
            if m and m.group(1) != "arm9__arm9_02000086" and m.group(2) != ".version":
                k += 1
                n = 32 if "tcm" in m.group(1) else 32 * (1 + (k * 37) % 61)
                filler(out / f"zf{k:04d}.o", f"zf{k:04d}", {m.group(2): n})
                objs.append(out / f"zf{k:04d}.o")
                res.append(f"        zf{k:04d}.o({m.group(2)})\n")
            res.append(l)
        lcf = "".join(res)
    (out / "arm9.lcf").write_text(lcf)
    (out / "objs.txt").write_text("".join(f'"{x.name}"\n' for x in objs))
    p = subprocess.run([str(COMPILERS / "2.0/sp1p2/mwldarm.exe"), "-proc", "arm946e", "-nostdlib", "-interworking", "-msgstyle", "gcc",
                        "-map", "closure,unused", "-m", "_start", "@objs.txt", "arm9.lcf", "-o", "arm9.o"], cwd=out, capture_output=True,
                       text=True, stdin=subprocess.DEVNULL)
    log = p.stdout + p.stderr
    (out / "link.log").write_text(log)
    if p.returncode or not (out / "arm9.o").exists():
        sys.exit(f"FAILED: linker exit {p.returncode}\n{log[:2500]}")
    print(f"linked by name: {len(files)} files, {len(defs)} names; {len(bound)} (file, name) pairs, of them "
          f"{sum(1 for (f, n), x in bound.items() if x != (n, 0))} through the table")
    print(f"entries of the table nothing uses: {len(unused)} {unused[:5]}")
    print(f"still plain numbers: {len(num)}: " + ", ".join(sorted({n for _, n in num})))
    if "--shift" in sys.argv or "--objs" in sys.argv:
        return
    bad = 0
    for x in sorted(MODULES.glob("*.bin")):
        y = out / "build" / x.name
        if not y.exists():
            sys.exit(f"FAILED: {x.name} was not linked")
        a, b = x.read_bytes(), y.read_bytes()
        if a != b:
            bad += 1
            d = [i for i in range(min(len(a), len(b))) if a[i] != b[i]]
            print(f"  {x.name}: DIFFERS, {len(b)} bytes for {len(a)}, {len(d)} bytes, first at {d[0] if d else -1:#x}")
    print("modules compared:", len(list((out / "build").glob("*.bin"))), "; different:", bad)
    if bad:
        sys.exit("FAILED: differs from the ROM")
    print("ALL MODULES IDENTICAL TO THE ROM")


if __name__ == "__main__":
    main()
