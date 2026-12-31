"""libnames.py: names without an address in them -> address, from config/usa/names.json.
A library file calls things by their own names; the build compares each name with the place the ROM reaches.
REAL                 names our own files use
lib_names(file id)   the names a library file means. Static functions of different files share names, so a file can have its own entries"""
import json
from functools import lru_cache

from paths import CONFIG

TABLE = json.loads((CONFIG / "names.json").read_text(encoding="utf-8"))
REAL = {n: int(a, 16) for n, a in TABLE["game"].items()}


@lru_cache(None)
def common():
    return {n: int(a, 16) for n, a in TABLE["common"].items()}


def lib_names(fid):
    out = dict(common())
    for n, a in TABLE["files"].get(fid, {}).items():
        if a is None:
            out.pop(n, None)
        else:
            out[n] = int(a, 16)
    return out
