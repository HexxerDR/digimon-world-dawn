"""Full ROM rebuild for the Dawn decomp: dsd delink -> dsd lcf -> mwldarm -> dsd check modules -> dsd rom config/build
-> compare with the original ROM. Everything it writes stays in build/.

usage (from anywhere):
  python rebuild.py                      THE FULL REBUILD (rb2.py): setup, delink, prepare + map + check every
                                         complete unit, link, compare modules, check modules, ROM build + compare;
                                         exits 1 on any difference. Options: see rb2.py
  python rebuild.py --stage 1            link only dsd's cut objects (baseline)
  python rebuild.py --stage 2            our compiled object for every "complete" unit, board library objects for
                                         complete library units, cut objects for everything else
  options: --linker 2.0/sp1p2 (default)  mwldarm build under tools/mwccarm
           --no-rom                      stop after dsd check modules
           --skip-delink                 reuse build/delinks from the previous run (same config)

Stage 2 reads objects that compile.py left in build/obj; run build.py first if sources changed.
"""
import hashlib
import json
import os
import re
import shutil
import subprocess
import sys
import time
from pathlib import Path

from paths import COMPILERS, DSD, TOOLS, WORK as HERE, rom as original_rom

CFG = HERE / "config/usa/arm9/config.yaml"
B = HERE / "link"                                   # build_path of the copied config
BOARD = HERE / "obj"                                # objects of compile.py
LOGS = HERE / "logs"
ORIG_ROM = original_rom()
ARM7_BIOS = TOOLS / "arm7_bios.bin"                 # optional; not in the repo (needed for the secure-area CRC)


def arg(name, default=None):
    return sys.argv[sys.argv.index(name) + 1] if name in sys.argv else default


def run(cmd, log, cwd=HERE, check=True):
    t = time.time()
    with open(LOGS / log, "w", encoding="utf-8", errors="replace") as f:
        p = subprocess.run([str(c) for c in cmd], cwd=cwd, stdout=f, stderr=subprocess.STDOUT,
                           stdin=subprocess.DEVNULL)
    print(f"  {Path(str(cmd[0])).name} {' '.join(str(c) for c in cmd[1:3])} ... exit {p.returncode} "
          f"({time.time() - t:.1f}s, log {log})")
    if check and p.returncode:
        print((LOGS / log).read_text(errors="replace")[-3000:])
        sys.exit(1)
    return p.returncode


def patch_lcf():
    """Nothing may be dead-stripped in a reconstruction link: the ROM holds those bytes whether or not a relocation
    reaches them (mkds hit this: functions only reached through relocation-less pool words were stripped)."""
    p = B / "arm9.lcf"
    t = p.read_text()
    old = "KEEP_SECTION {\n    .init,\n    .ctor,\n    .exceptix\n}"
    new = "KEEP_SECTION {\n    .init,\n    .ctor,\n    .exceptix,\n    .text,\n    .rodata,\n    .data,\n    .bss\n}"
    if old not in t:
        sys.exit("KEEP_SECTION block not found in arm9.lcf (dsd format changed?)")
    t = t.replace(old, new)
    # ALIGNALL(4) pads every object to 4; 33 Thumb units (arm9 secure area, ov003) start or end on a halfword, so it
    # shifted arm9 by 32 bytes and ov003 by 96. The cut objects tile each module with no holes, so no padding is ever
    # needed; each section keeps the alignment its object asks for (see patch_cut_alignment)
    n = t.count("ALIGNALL(4);")
    t = t.replace("        ALIGNALL(4);\n", "")
    print(f"  lcf: KEEP_SECTION widened, {n} ALIGNALL(4) removed")
    p.write_text(t)


def patch_cut_alignment():
    """dsd writes every cut .text with sh_addralign 4 even where the unit starts at 2 mod 4 (Thumb). Lower the
    alignment of each cut section to what its place in the ROM allows: .text 2, data 1. Only objects under
    build/delinks are touched (these are ours, regenerated on every delink)."""
    import struct
    n = 0
    for o in (B / "delinks").rglob("*.o"):
        data = bytearray(o.read_bytes())
        if data[:4] != b"\x7fELF" or data[4] != 1:
            continue
        shoff, = struct.unpack_from("<I", data, 0x20)
        shentsize, shnum = struct.unpack_from("<HH", data, 0x2E)
        changed = False
        for k in range(shnum):
            h = shoff + k * shentsize
            sh_type, sh_flags = struct.unpack_from("<II", data, h + 4)
            if sh_flags & 2 and sh_type in (1, 8):                 # SHF_ALLOC, PROGBITS/NOBITS
                al, = struct.unpack_from("<I", data, h + 32)
                want = 2 if sh_flags & 4 else 1                    # SHF_EXECINSTR
                if al > want:
                    struct.pack_into("<I", data, h + 32, want); changed = True
        if changed:
            o.write_bytes(bytes(data)); n += 1
    print(f"  cut objects with lowered section alignment: {n}")


def unit_objects():
    """objects.txt from dsd lcf: complete units point at build/src|lib/..., the rest at build/delinks/...
    Returns [(path_in_list, cut_object, original_unit_path or None)]."""
    names = json.loads((HERE / "flat_names.json").read_text())   # flattened object name -> unit path
    out = []
    for line in (B / "objects.txt").read_text().splitlines():
        p = Path(line.strip().strip('"'))
        rel = p.relative_to(B)
        if rel.parts[0] == "delinks":
            out.append((p, p, None))
        else:
            cut = B / "delinks" / rel
            out.append((p, cut, names[p.name]))
    return out


def board_object(orig_unit):
    """build/obj/<unit>.o that compile.py produced for this unit (ours or a library object)."""
    return BOARD / orig_unit.replace(".c", ".o")


def swap_filter():
    """--only clean|clean-ours|clean-lib: swap only units that analyze.py found no static problem in.
    --exclude <file>: a JSON list of unit paths to keep as cut objects."""
    only = arg("--only")
    allowed = None
    if only:
        per = json.loads((LOGS / "analyze_stage2.json").read_text())
        kind = {"clean": None, "clean-ours": "ours", "clean-lib": "lib"}[only]
        allowed = {u for u, v in per.items() if not v["problems"] and (kind is None or v["kind"] == kind)}
    excl = set(json.loads(Path(arg("--exclude")).read_text())) if arg("--exclude") else set()
    return lambda u: (allowed is None or u in allowed) and u not in excl


def stage_objects(stage):
    objs = unit_objects()
    keep = swap_filter()
    lst, used, missing, swapped = [], 0, [], []
    for listed, cut, orig in objs:
        if orig is None or stage == 1 or not keep(orig):
            lst.append(cut)
            continue
        src = board_object(orig)
        if src.exists():
            listed.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(src, listed)
            lst.append(listed); swapped.append(orig); used += 1
        else:
            missing.append(orig); lst.append(cut)
    for p in lst:
        if not p.exists():
            sys.exit(f"object missing: {p}")
    (B / f"objects_stage{stage}.txt").write_text("".join(f'"{p}"\n' for p in lst))
    if stage == 2 and not arg("--only") and not arg("--exclude"):
        (B / "objects_stage2_full.txt").write_text("".join(f'"{p}"\n' for p in lst))   # analyze.py reads this
    json.dump({"swapped": swapped, "no_board_object": missing}, open(B / f"swapped_stage{stage}.json", "w"), indent=1)
    print(f"  objects: {len(lst)} ({used} of ours/library swapped in, {len(missing)} complete units without an object)")
    return lst


def link(stage, linker):
    exe = COMPILERS / linker / "mwldarm.exe"
    out = B / "arm9.o"
    if out.exists():
        out.unlink()
    (B / "build").mkdir(exist_ok=True)
    for f in (B / "build").glob("*.bin"):
        f.unlink()                                   # a stale module must never pass check modules
    # -m _start: the entry; -map closure,unused: arm9.o.xMAP for diagnosis; -nodead is not used, KEEP_SECTION does it
    rc = run([exe, "-proc", "arm946e", "-nostdlib", "-interworking", "-msgstyle", "gcc", "-map", "closure,unused",
              "-m", "_start", f"@objects_stage{stage}.txt", "arm9.lcf", "-o", "arm9.o"], f"link_stage{stage}.log",
             cwd=B, check=False)
    txt = (LOGS / f"link_stage{stage}.log").read_text(errors="replace")
    if rc or not out.exists() or "Link failed" in txt:
        print("  LINK FAILED; first lines of the log:")
        print("\n".join(txt.splitlines()[:40]))
        return False
    return True


def check_modules(stage):
    # dsd check modules hashes the file at each module's `object:` path against `hash:`. In our config `object:`
    # is the original module (dsd delink reads it), so checking that config always passes. config_check.yaml is the
    # same config with `object:` pointed at the linked modules in build/build.
    chk = CFG.with_name("config_check.yaml")
    chk.write_text(CFG.read_text().replace("object: ../../../../extract/modules/", "object: ../../../link/build/"))
    rc = run([DSD, "check", "modules", "--config-path", chk], f"check_modules_stage{stage}.log", check=False)
    txt = (LOGS / f"check_modules_stage{stage}.log").read_text(errors="replace")
    lines = [l for l in txt.splitlines() if re.search(r"match|differ|fail|ok|Module|overlay|main|itcm|dtcm", l, re.I)]
    print("\n".join("    " + l for l in lines[-40:]))
    return rc == 0


def rom(stage):
    run([sys.executable, TOOLS / "elf_alias.py", B / "arm9.o", B / "arm9_romconfig.o",
         "AutoloadCallback=_start_AutoloadDoneCallback"], f"elf_alias_stage{stage}.log")
    # config_check.yaml: `object:` = the linked modules, so the ROM is packed from what we linked
    run([DSD, "rom", "config", "--elf", B / "arm9_romconfig.o", "--config", CFG.with_name("config_check.yaml")],
        f"rom_config_stage{stage}.log")
    rc_yaml = B / "build/rom_config.yaml"
    if not rc_yaml.exists():
        cands = list(B.rglob("rom_config.yaml"))
        if not cands:
            sys.exit("dsd rom config wrote no rom_config.yaml")
        rc_yaml = cands[0]
    out = HERE / "out" / f"dawn_stage{stage}.nds"
    if out.exists():
        out.unlink()
    cmd = [DSD, "rom", "build", "--config", rc_yaml, "--rom", out]
    if ARM7_BIOS.exists():
        cmd += ["--arm7-bios", ARM7_BIOS]
    run(cmd, f"rom_build_stage{stage}.log")
    run([sys.executable, TOOLS / "romcmp.py", out, ORIG_ROM], f"romcmp_stage{stage}.log", check=False)
    print((LOGS / f"romcmp_stage{stage}.log").read_text())
    if not ARM7_BIOS.exists():
        # no BIOS: the secure-area CRC (0x6C) cannot be computed; take those 2 bytes from the original, recompute
        # the header CRC, and compare again
        fixed = out.with_name(out.stem + "_crcfix.nds")
        run([sys.executable, TOOLS / "fix_secure_crc.py", out, ORIG_ROM, fixed], f"crcfix_stage{stage}.log")
        run([sys.executable, TOOLS / "romcmp.py", fixed, ORIG_ROM], f"romcmp_crcfix_stage{stage}.log", check=False)
        print("  with the secure-area CRC from the original header:")
        print((LOGS / f"romcmp_crcfix_stage{stage}.log").read_text())


def main():
    if "--stage" not in sys.argv:
        # rb2: the whole rebuild in one command; see rb2.py
        import rb2
        return rb2.main()
    stage = int(arg("--stage", "1"))
    linker = arg("--linker", "2.0/sp1p2")
    LOGS.mkdir(exist_ok=True)
    (HERE / "out").mkdir(exist_ok=True)
    print(f"stage {stage}, linker {linker}")
    run([sys.executable, TOOLS / "setup_config.py"], "setup_config.log")
    if "--skip-delink" not in sys.argv:
        if (B / "delinks").exists():
            shutil.rmtree(B / "delinks")            # stale objects from an older layout become duplicate definitions
        run([DSD, "delink", "--config-path", CFG, "--all-mapping-symbols"], "delink.log")
    patch_cut_alignment()
    run([DSD, "lcf", "--config-path", CFG], "lcf.log")
    patch_lcf()
    stage_objects(stage)
    if not link(stage, linker):
        sys.exit(1)
    ok = check_modules(stage)
    print(f"  check modules: {'ALL MATCH' if ok else 'MISMATCH'}")
    run([sys.executable, TOOLS / "modcmp.py", f"stage{stage}"], f"modcmp_stage{stage}.log", check=False)
    print((LOGS / f"modcmp_stage{stage}.log").read_text())
    if "--no-rom" not in sys.argv:
        rom(stage)


if __name__ == "__main__":
    main()
