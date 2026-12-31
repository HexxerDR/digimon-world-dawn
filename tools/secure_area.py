"""secure_area.py: builds the first 2 KB of the program (lib/nitro/syscall/secure_area.s: 18 BIOS stubs among filler bytes) with mwasmarm.
configure.py takes the filler from your ROM (extract/secure_filler.inc)."""
import subprocess
import tempfile
from pathlib import Path

from paths import COMPILERS, ROOT

SRC = ROOT / "lib/nitro/syscall/secure_area.s"
INC = ROOT / "extract/secure_filler.inc"


def build(obj):
    """-> what the assembler said, '' if all went well"""
    with tempfile.TemporaryDirectory() as t:
        for f in (SRC, INC):
            (Path(t) / f.name).write_bytes(f.read_bytes())
        p = subprocess.run([str(COMPILERS / "1.2/sp2/mwasmarm.exe"), "-proc", "arm5TE", "-msgstyle", "gcc", "-o", str(Path(obj).resolve()), SRC.name],
                           cwd=t, capture_output=True, text=True, stdin=subprocess.DEVNULL)
    return "" if p.returncode == 0 and Path(obj).exists() else (p.stdout + p.stderr or "no object")
