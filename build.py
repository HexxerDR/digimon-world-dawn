"""build.py: compiles everything, links it, packs the ROM and compares it with yours. Run configure.py first.

    python build.py        -> build/dawn.nds, must end with IDENTICAL

Takes one to two minutes. The logs are in build/logs."""
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent


def main():
    if not (ROOT / "extract/usa/config.yaml").exists():
        sys.exit("Run configure.py first")
    (ROOT / "build").mkdir(exist_ok=True)
    if subprocess.run([sys.executable, "-B", str(ROOT / "tools/rebuild_merged.py"), *sys.argv[1:]]).returncode:
        sys.exit("FAILED: the ROM is not identical, see above")
    out = ROOT / "build/out"
    made = next((p for p in (out / "dawn_stage2_crcfix.nds", out / "dawn_stage2.nds") if p.exists()), None)
    if made and "--no-rom" not in sys.argv:
        shutil.copyfile(made, ROOT / "build/dawn.nds")
        print("build/dawn.nds: IDENTICAL to your ROM")


if __name__ == "__main__":
    main()
