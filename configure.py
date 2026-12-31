"""configure.py: prepares a fresh copy of this repository. Run it once, in the main folder:

    python configure.py

It needs, put there by you (see README.md):
  orig/<any name>.nds         your own ROM
  tools/mwccarm/<version>/    the compilers
  tools/dsd.exe               dsd 0.12.1

It makes from your ROM everything that is not in this repository and writes it to extract/. Nothing is downloaded. It can be run again:
what is there is kept."""
import shutil
import subprocess
import sys
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent / "tools"))
from paths import COMPILERS, CONFIG, DSD, EVENTS, EXTRACT, MODULES, ROOT, TOOLS, rom

NEED = ["2.0/sp1p2/mwccarm.exe", "2.0/sp1p2/mwldarm.exe", "2.0/sp1p5/mwccarm.exe", "1.2/sp2/mwccarm.exe", "1.2/sp2/mwasmarm.exe",
        "1.2/sp4/mwccarm.exe", "1.2/base/mwccarm.exe", "1.2/b56/mwccarm.exe"]
# the BIOS stubs in the first 2 KB of the program: (offset, size). The bytes between them are filler without a source
STUBS = [(0x086, 4), (0x0DE, 6), (0x146, 6), (0x1B0, 4), (0x216, 4), (0x288, 4), (0x2DC, 4), (0x33C, 4), (0x3BC, 6), (0x43C, 4),
         (0x4B0, 4), (0x508, 4), (0x580, 4), (0x5E0, 4), (0x65A, 4), (0x6CC, 4), (0x72C, 4), (0x78A, 4), (0x800, 0)]


def run(*cmd):
    p = subprocess.run([str(c) for c in cmd], cwd=ROOT, capture_output=True, text=True, errors="replace")
    if p.returncode:
        sys.exit(f"FAILED: {' '.join(map(str, cmd))}\n{p.stdout[-2000:]}{p.stderr[-2000:]}")


def filler(arm9):
    out, p = ["// Made by configure.py from your ROM: the filler bytes between the BIOS stubs of secure_area.s\n"], 0
    for a, n in STUBS:
        d = arm9[p:a]
        out.append(f"\t.macro FILLER_{p:03X}_{a:03X}")
        out += ["\t.byte " + ", ".join(f"0x{x:02x}" for x in d[i:i + 16]) for i in range(0, len(d), 16)]
        out.append("\t.endm\n")
        p = a + n
    (ROOT / "extract/secure_filler.inc").write_text("\n".join(out), newline="\n")


def main():
    missing = [f"tools/mwccarm/{n}" for n in NEED if not (COMPILERS / n).exists()] + ([] if DSD.exists() else ["tools/dsd.exe"])
    if missing:
        sys.exit("Not ready yet, these are missing:\n  " + "\n  ".join(missing))
    game = rom()
    print("ROM, compilers and dsd found")
    if not (EXTRACT / "config.yaml").exists():
        EXTRACT.parent.mkdir(parents=True, exist_ok=True)
        run(DSD, "rom", "extract", "--rom", game, "--output-path", EXTRACT)
    MODULES.mkdir(parents=True, exist_ok=True)
    for n in ("arm9", "itcm", "dtcm"):
        shutil.copyfile(EXTRACT / f"arm9/{n}.bin", MODULES / f"{n}.bin")
    for f in (EXTRACT / "arm9_overlays").glob("ov*.bin"):
        shutil.copyfile(f, MODULES / f"arm9_{f.name}")
    print("game unpacked to extract/usa")
    if (TOOLS / "scripts").is_dir():                    # the branches with merged files build these from text, too
        if not (EVENTS / "files.txt").exists():
            run(sys.executable, "-I", TOOLS / "scripts/disasm.py", game, EVENTS)
        filler((MODULES / "arm9.bin").read_bytes())
        print("event scripts written to extract/events")
    print("READY. Build the ROM with: python build.py")


if __name__ == "__main__":
    main()
