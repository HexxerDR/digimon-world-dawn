"""paths.py: where everything stands"""
import hashlib
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
ROOT = TOOLS.parent
CONFIG = ROOT / "config/usa"
EXTRACT = ROOT / "extract/usa"          # the unpacked game
MODULES = ROOT / "extract/modules"      # the program and its overlays, unpacked
EVENTS = ROOT / "extract/events"        # the event scripts as text
WORK = ROOT / "build"                   # everything the build writes
COMPILERS = TOOLS / "mwccarm"
DSD = TOOLS / "dsd.exe"
SHA1 = "0912f0661e98fc4ea18710050c8fbc398271ab1a"
_found = []


def rom():
    """your ROM: any .nds in orig/ with the right SHA-1"""
    if not _found:
        _found.extend(p for p in sorted((ROOT / "orig").glob("*.nds")) if hashlib.sha1(p.read_bytes()).hexdigest() == SHA1)
    if not _found:
        sys.exit(f"orig/ holds no ROM of Digimon World Dawn (USA) with the SHA-1 {SHA1}")
    return _found[0]
