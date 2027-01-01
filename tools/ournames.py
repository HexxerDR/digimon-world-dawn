"""ournames.py: real names -> names made from addresses, for the scripts that read an address out of a name.
config/usa/our_names.json: "names": name in the C -> the name with its address; "files": the same for one file only (static names that several
files share, like draw); "calls": per file the library functions it calls. The C and the compiled objects carry the real names; old_names()
gives the symbols of a loaded object the address names back, so that the build can compare by address. It changes only the object in memory.
A wrong entry cannot hide anything: the address is still compared with the ROM's."""
import json
import re

from paths import CONFIG

T = json.loads((CONFIG / "our_names.json").read_text(encoding="utf-8"))


def old_names(o, fid):
    own, calls, every = T["files"].get(fid, {}), T["calls"].get(fid, {}), T["names"]
    for s in o.syms:
        if s.name and s.name[0] not in "@$.":
            n = re.sub(r"\$\d+$", "", s.name)
            s.name = own.get(n) or every.get(n) or (s.shndx == 0 and calls.get(n)) or s.name
    return o
