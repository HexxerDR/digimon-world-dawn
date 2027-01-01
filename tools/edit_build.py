"""edit_build.py: a ROM with your edited copies of C files, event scripts or data files. It never matches the original.

usage: python tools/edit_build.py FOLDER [--name NAME] [--break]
  FOLDER   holds only the edited copies, at the same place as in this repository:
           src/script/script_commands.c takes the place of that file
           events/maps/map_000.txt      takes the place of extract/events/maps/map_000.txt
           dat/sk/16                    takes the place of the game's file /dat/sk/16 (extract/usa/files); only files the game has
  --break  negative test: one reference is bound to a wrong name; the check must fail
Run build.py first (it compiles all other files and must end with IDENTICAL). Everything is written to build/edited/NAME.

 1. links the unedited objects by name: must equal the ROM, module by module and packed as a whole ROM
 2. compiles the copies, links them by name in the place of ours
 3. checks: every reference reaches the object and the place in it that its name means; everything that was not edited has the same bytes
 4. packs the ROM and reads header, autoload list and overlay table back (shifted.py)"""
import hashlib
import json
import shutil
import struct
import subprocess
import sys
from collections import Counter
from pathlib import Path

sys.dont_write_bytecode = True
from paths import CONFIG, EVENTS, EXTRACT, ROOT, TOOLS, WORK, rom as original_rom

ARGV, sys.argv = sys.argv, sys.argv[:1]
import check_shift
import compiler
import link_by_name
import rbelf
import shifted
from rbelf import Obj

ROM_SHA1 = "0912f0661e98fc4ea18710050c8fbc398271ab1a"
MATCHING_ROM_CRC = slice(0x6C, 0x6E)


def compile_copy(e, copy, obj, events):
    """the command line rebuild_merged.py uses for this file"""
    if "scripts" in e:
        cmd = [sys.executable, "-I", str(TOOLS / "scripts/asm.py"), str(events), "--obj", str(obj)]
    else:
        cmd = compiler.command(e, copy, obj)
    p = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, stdin=subprocess.DEVNULL)
    if p.returncode or not obj.exists():
        sys.exit(f"FAILED: {copy}\n{p.stdout}{p.stderr}")


def link(out, *more):
    p = subprocess.run([sys.executable, "-B", str(TOOLS / "link_by_name.py"), "--out", str(out), *more], capture_output=True, text=True,
                       stdin=subprocess.DEVNULL)
    if p.returncode:
        sys.exit(f"FAILED: link\n{p.stdout}{p.stderr}")
    return p.stdout


def places(d, L, objs):
    """(object, section) -> (address, module)"""
    at = {}
    for n, o in objs.items():
        c = Counter()
        for k, s in enumerate(o.secs):
            if s["type"] in (1, 8) and s["flags"] & 2 and s["size"]:
                l = L[0].get((n, s["name"]), [])
                if c[s["name"]] >= len(l):
                    sys.exit(f"FAILED: {n}: {s['name']} was not linked. A new kind of section needs a line in the linker script")
                at[n, k] = l[c[s["name"]]]
                c[s["name"]] += 1
    return at


def check(a, b, edited):
    """a: link of the unedited objects, b: with the edited ones. The same formula is proven on a, which equals the ROM"""
    bad, st = [], Counter()
    code = {}
    for d in (a, b):
        L = check_shift.load(d)
        objs = {p.name: Obj(p) for p in sorted(d.glob("*__*.o"))}
        at = places(d, L, objs)
        glob = {s.name: (n, s) for n, o in objs.items() for s in o.syms if s.bind and s.shndx and s.name}
        w = "unedited" if d == a else "edited"
        for (n, k), (x, m) in at.items():
            o, s = objs[n], objs[n].secs[k]
            if s["type"] == 8:
                continue
            i = x - L[1][m]
            raw = bytearray(L[2][m][i:i + s["size"]])
            own = bytearray(s["data"])
            for off, t, si, ad in o.relas.get(k, []):
                ad += {rbelf.R_ARM_PC24: 8, rbelf.R_ARM_THM_CALL: 4}.get(t, 0)      # a call counts from two instructions further
                v, blx = rbelf.decode(t, bytes(raw[off:off + 4]), x + off)
                y = o.syms[si]
                g = (n, y) if y.shndx else glob.get(y.name)
                if g:
                    base = at.get((g[0], g[1].shndx))
                    if base is None:
                        bad.append(f"{w}: {n} {x + off:#x}: {y.name} lies in an empty section")
                        continue
                    want = base[0] + g[1].value + ad
                elif y.name in L[3]:
                    want = L[3][y.name] + ad
                    st[f"{w}: to names of the linker script"] += 1
                else:
                    bad.append(f"{w}: {n} {x + off:#x}: nothing defines {y.name}")
                    continue
                st[f"{w}: references checked"] += 1
                if (v & ~3) != (want & ~3) if t != 2 else (v & ~1) != (want & ~1):
                    bad.append(f"{w}: {n} {x + off:#x} -> {y.name}: {v:#x}, should be {want:#x}")
                raw[off:off + 4] = own[off:off + 4] = bytes(4)
            if raw != own:
                bad.append(f"{w}: {n} {s['name']} at {x:#x}: not the bytes of the object")
            if n not in edited:
                if d == a:
                    code[n, k] = bytes(raw)
                elif code.get((n, k)) != bytes(raw):
                    bad.append(f"{n} {s['name']}: changed although it was not edited")
                st[f"{w}: sections of files that were not edited"] += 1
        if d == a:
            old, oldobjs, La = at, objs, L
    for n in edited:
        z = [sum(s["size"] for s in O[n].secs if s["type"] in (1, 8) and s["flags"] & 2) for O in (oldobjs, objs)]
        print(f"    {n[:-2]}: {z[0]} -> {z[1]} bytes ({z[1] - z[0]:+d})")
    print(f"    sections at another address: {sum(old.get(x) != y for x, y in at.items())} of {len(at)}")
    for m in check_shift.MODS:
        if La[1][m] != L[1][m]:
            print(f"    {m} starts {L[1][m] - La[1][m]:+d} bytes further")
    lo, lo0 = (X[3]["SDK_SECTION_ARENA_START"] for X in (L, La))
    print(f"    start of the main heap: {lo:#x} ({lo - lo0:+d})")
    for x, c in st.items():
        print(f"    {x}: {c}")
    if bad:
        print("\n".join("    " + x for x in bad[:20]))
        print(f"  CHECK FAILED: {len(bad)} places")
        return False
    print("  CHECK PASSED")
    return True


def main():
    pos = [x for i, x in enumerate(ARGV[1:], 1) if x[:2] != "--" and ARGV[i - 1] != "--name"]
    if len(pos) != 1:
        sys.exit(__doc__)
    src = Path(pos[0]).resolve()
    name = ARGV[ARGV.index("--name") + 1] if "--name" in ARGV else src.name
    if not name.replace("_", "").isalnum() or (ROOT / "src") in [src, *src.parents] or src == ROOT:
        sys.exit("FAILED: a plain name, and a folder of your own")
    d = WORK / "edited" / name
    if d.exists():
        shutil.rmtree(d)
    (d / "new").mkdir(parents=True)
    files = json.loads((CONFIG / "files.json").read_text())["files"]
    have = {p.relative_to(src).as_posix() for p in src.rglob("*") if p.is_file()}
    edited = []
    events = None
    if any(x.startswith("events/") for x in have):
        events = d / "events"
        shutil.copytree(EVENTS, events)
        for x in [x for x in have if x.startswith("events/")]:
            shutil.copy(src / x, d / x)
            have.discard(x)
    data = sorted(x for x in have if x.startswith("dat/") and (EXTRACT / "files" / x).is_file())
    have -= set(data)
    if data:
        shutil.copytree(EXTRACT, d / "extract")
        for x in data:
            shutil.copy(src / x, d / "extract/files" / x)
            print(f"  EDITED DATA: {x}")
    for e in files:
        if e["file"] in have or "scripts" in e and events:
            have.discard(e["file"])
            n = f"{e['bin']}__{e['id']}.o"
            compile_copy(e, src / e["file"], d / "new" / n, events)
            edited.append(n)
            print(f"  EDITED COPY: {e['file']}")
    if have or not edited:
        sys.exit(f"FAILED: not files of the project: {sorted(have)}")
    if "ALL MODULES IDENTICAL TO THE ROM" not in link(d / "unedited"):
        sys.exit("FAILED: the unedited link differs from the ROM")
    print("  unedited, linked by name: ALL MODULES IDENTICAL TO THE ROM")
    more = ["--wrong", "func_arm9_0203E12C=func_arm9_0203E238"] if "--break" in ARGV else []
    link(d / "link", "--objs", str(d / "new"), *more)
    if "--break" in ARGV:                               # the check trusts the names of the link: compare them with the right table
        T = json.loads((CONFIG / "link_names.json").read_text())["names"]
        want = T.get("func_arm9_0203E12C", ["func_arm9_0203E12C"])[0]      # Script_Init
        hit = [y.name for y in Obj(d / "link/arm9__arm9_02000c34.o").syms if y.name in (want, "func_arm9_0203E238")]
        print(f"  NEGATIVE TEST: bound to {hit}, the table says {want}")
    if not check(d / "unedited", d / "link", edited) or not names_kept(d / "unedited", d / "link", edited):
        sys.exit("FAILED")
    if shifted.rom(d / "unedited"):
        r = bytearray((d / "unedited/dawn_shifted.nds").read_bytes())
        r[MATCHING_ROM_CRC] = original_crc()            # as fix_secure_crc.py does: the header's own checksum covers them
        r[0x15E:0x160] = shifted.crc16(r[:0x15E]).to_bytes(2, "little")
        same = hashlib.sha1(r).hexdigest() == ROM_SHA1
        print(f"  unedited ROM, linked by name: {'IDENTICAL to the original' if same else 'DIFFERS'} (two checksum bytes from the original)")
        (d / "unedited/dawn_shifted.nds").unlink()
    else:
        same = False
    if not shifted.rom(d / "link", d / "extract" if data else EXTRACT) or not same:
        sys.exit("FAILED")
    if not data_kept((d / "link/dawn_shifted.nds").read_bytes(), src, data):
        sys.exit("FAILED")
    if data:
        shutil.rmtree(d / "extract")
    (d / "link/dawn_shifted.nds").rename(d / f"{name}.nds")
    print(f"DONE: {d / (name + '.nds')} (EDITED, does not match the original)")


def rom_files(r):
    """path -> bytes, read from the ROM's own name and address tables"""
    fnt, _, fat, _ = struct.unpack_from("<4I", r, 0x40)
    out = {}

    def walk(i, path):
        o, f, _ = struct.unpack_from("<IHH", r, fnt + 8 * (i & 0xFFF))
        p = fnt + o
        while r[p]:
            n = r[p] & 127
            s = path + r[p + 1:p + 1 + n].decode()
            if r[p] & 128:
                walk(struct.unpack_from("<H", r, p + 1 + n)[0], s + "/")
                p += 3 + n
            else:
                a, b = struct.unpack_from("<II", r, fat + 8 * f)
                out[s] = r[a:b]
                f += 1
                p += 1 + n
    walk(0xF000, "")
    return out


def data_kept(r, src, data):
    """the ROM must hold the edited data files, and every other file as the game has it"""
    F = rom_files(r)
    want = {p.relative_to(EXTRACT / "files").as_posix(): p for p in (EXTRACT / "files").rglob("*") if p.is_file()}
    want.update({x: src / x for x in data})
    bad = sorted(set(want) ^ set(F)) + [x for x, p in want.items() if x in F and p.read_bytes() != F[x]]
    print(f"    data files in the ROM: {len(F)}, edited {len(data)}, wrong {len(bad)} {bad[:5] if bad else ''}")
    return not bad


def names_kept(a, b, edited):
    """files that were not edited must name the same targets in both links"""
    bad = 0
    for p in sorted(a.glob("*__*.o")):
        if p.name in edited:
            continue
        x, y = ([(k, off, t, o.syms[si].name, ad) for k in o.relas for off, t, si, ad in o.relas[k]] for o in (Obj(p), Obj(b / p.name)))
        if x != y:
            bad += 1
            print(f"    {p.name}: names another target than the link that equals the ROM: {[(i[3], j[3]) for i, j in zip(x, y) if i != j][:3]}")
    print(f"    files whose references name other targets than in the link that equals the ROM: {bad}")
    return not bad


def original_crc():
    return original_rom().read_bytes()[0x6C:0x6E]


if __name__ == "__main__":
    main()
