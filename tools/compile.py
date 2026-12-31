"""compile.py: compiles every file of config/usa/files.json to build/obj. A file that did not change since the last run is skipped."""
import json
import os
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor

import compiler
from paths import CONFIG, ROOT, WORK


def main():
    files = json.loads((CONFIG / "files.json").read_text(encoding="utf-8"))["files"]
    newest = max(p.stat().st_mtime for p in (*(ROOT / "include").rglob("*.h"), CONFIG / "files.json"))
    done = [0]

    def one(e):
        src, obj = ROOT / e["file"], (WORK / "obj" / e["file"]).with_suffix(".o")
        obj.parent.mkdir(parents=True, exist_ok=True)
        err = ""
        if not obj.exists() or obj.stat().st_mtime < max(src.stat().st_mtime, newest):
            obj.unlink(missing_ok=True)
            p = subprocess.run(compiler.command(e, src, obj), cwd=ROOT, capture_output=True, text=True, stdin=subprocess.DEVNULL)
            if p.returncode or not obj.exists():
                err = f"{e['file']}\n{p.stdout}{p.stderr}"
        done[0] += 1
        if done[0] % 1000 == 0:
            print(f"  compiled {done[0]} of {len(files)}", flush=True)
        return err
    with ThreadPoolExecutor(min(10, os.cpu_count() or 4)) as ex:
        bad = [x for x in ex.map(one, files) if x]
    if bad:
        sys.exit(f"FAILED: {len(bad)} files do not compile\n" + "\n".join(bad[:10]))
    print(f"  compiled: {len(files)} files")


if __name__ == "__main__":
    main()
