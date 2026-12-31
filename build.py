"""build.py: compiles every function, links them with the rest of your ROM, packs the ROM and compares it with yours. Run configure.py first.

    python build.py        -> build/dawn.nds, must end with IDENTICAL

Takes a few minutes. The logs are in build/logs."""
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent


def main():
    if not (ROOT / "extract/usa/config.yaml").exists():
        sys.exit("Run configure.py first")
    (ROOT / "build").mkdir(exist_ok=True)
    for s in ("compile.py", "rebuild.py"):
        if subprocess.run([sys.executable, "-B", str(ROOT / "tools" / s)]).returncode:
            sys.exit("FAILED: the ROM is not identical, see above")
    out = ROOT / "build/out"
    shutil.copyfile(next(p for p in (out / "dawn_stage2_crcfix.nds", out / "dawn_stage2.nds") if p.exists()), ROOT / "build/dawn.nds")
    print("build/dawn.nds: IDENTICAL to your ROM")


if __name__ == "__main__":
    main()
