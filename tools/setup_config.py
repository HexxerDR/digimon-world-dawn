"""Copy config/usa into build/config/usa with paths pointed at build/link, so no dsd command here
writes outside rebuild/. The module binaries (object:) and the extracted ROM (rom_config:) are read from their usual
places. The copy is taken fresh each run, so it follows whatever compile.py last wrote (delinks/symbols/relocs).

usage: python setup_config.py
"""
import shutil
from pathlib import Path

from paths import CONFIG as SRC, WORK as HERE

DST = HERE / "config/usa"


def main():
    if DST.exists():
        shutil.rmtree(DST)
    shutil.copytree(SRC, DST)
    cfg = DST / "arm9/config.yaml"
    t = cfg.read_text()
    # config.yaml sits in config/usa/arm9: three levels up is the main folder before, build now (four up is the main folder)
    t = t.replace("rom_config: ../../../extract/usa/config.yaml", "rom_config: ../../../../extract/usa/config.yaml")
    t = t.replace("build_path: ../../../build/link", "build_path: ../../../link")
    t = t.replace("delinks_path: ../../../build/link/delinks", "delinks_path: ../../../link/delinks")
    t = t.replace("object: ../../../extract/modules/", "object: ../../../../extract/modules/")
    assert "object: ../../../extract" not in t and "../../../build" not in t
    cfg.write_text(t)
    # mwldarm's linker script names objects by file name only, and dsd lcf refuses two units with one file name in
    # different modules (overlapping overlays share function addresses: src/ov06/func_02283DE0.c and
    # src/ov08/func_02283DE0.c), nor two library units of one object name from different sets in one module. Make
    # every file name the whole path flattened: src/ov08/func_02283DE0.c -> src/ov08/src__ov08__func_02283DE0.c
    # Dots inside the name are replaced too: dsd lcf writes objects.txt with the name cut at its first dot for complete
    # units (lib/arm9/ntr_1.2sp2p3/x.c -> ntr_1.o) while arm9.lcf keeps the whole name. flat_names.json maps back.
    import json
    import re
    n, names = 0, {}
    for dl in DST.rglob("delinks.txt"):
        out = []
        for line in dl.read_text().splitlines():
            m = re.match(r"^(\S.*/)?([^/\s]+)\.(c|s|cpp):$", line)
            if m:
                orig = f"{m.group(1) or ''}{m.group(2)}.{m.group(3)}"
                flat = ((m.group(1) or "").replace("/", "__") + m.group(2)).replace(".", "_")
                names[f"{flat}.o"] = orig
                line = f"{m.group(1) or ''}{flat}.{m.group(3)}:"
                n += 1
            out.append(line)
        dl.write_text("\n".join(out) + "\n")
    assert len(set(names)) == n, "flattened names collide"
    (HERE / "flat_names.json").write_text(json.dumps(names, indent=0))
    print("config copied to", DST, f"({n} unit file names flattened)")
    # dsd rom config looks up the BuildInfo symbol; compile.py drops it (NOT_CODE, so the board does not count it
    # as a function). Put it back here.
    sym = DST / "arm9/symbols.txt"
    st = sym.read_text()
    if "BuildInfo " not in st:
        sym.write_text(st.rstrip("\n") + "\nBuildInfo kind:data(any) addr:0x02000b68\n")
        print("BuildInfo symbol restored")
    # dsd rom config also needs AutoloadCallback (its error message for that one also says 'BuildInfo symbol not
    # found', a copy-paste slip in dsd 0.12.1). compile.py renamed the function at 0x02000a74 to the library name
    # _start_AutoloadDoneCallback; add the dsd name as a second label at the same address.
    # dsd refuses two symbols at one address, so the alias is added to the linked ELF instead (elf_alias.py).
    dedupe_symbols()


def dedupe_symbols():
    """One link = one global namespace. symbols.txt (as compile.py leaves it) names some ROM functions twice
    (tools/lib_align.py paired two byte-identical copies with one library name, e.g. GX_DisableBankForOBJExtPltt).
    mwldarm stops on the second definition. Keep the name where a complete unit starts at that address (the object
    swapped in there defines it), else on the first; rename the others <name>__<addr>. Relocations in relocs.txt go
    by address, so cut objects are unaffected. Writes dedupe_symbols.json."""
    import json
    import re
    from collections import defaultdict
    unit_starts = defaultdict(set)   # module dir -> start addresses of complete units
    for dl in DST.rglob("delinks.txt"):
        cur_complete = False
        for line in dl.read_text().splitlines():
            if line.endswith(":") and not line.startswith(" "):
                cur_complete = False
            elif line.strip() == "complete":
                cur_complete = True
            else:
                m = re.match(r"\s+\.text\s+start:(0x[0-9a-f]+)", line)
                if m and cur_complete:
                    unit_starts[dl.parent].add(int(m.group(1), 16))
    occ = defaultdict(list)
    files = list(DST.rglob("symbols.txt"))
    for f in files:
        for i, l in enumerate(f.read_text().splitlines()):
            m = re.match(r"(\S+) kind:(function|data)\b.*addr:(0x[0-9a-f]+)", l)
            if m:
                occ[m.group(1)].append((f, i, int(m.group(3), 16)))
    renames, edits = [], defaultdict(dict)
    for name, lst in occ.items():
        if len(lst) < 2:
            continue
        keep = next((o for o in lst if o[2] in unit_starts[o[0].parent]), lst[0])
        for f, i, a in lst:
            if (f, i, a) != keep:
                edits[f][i] = (name, f"{name}__{a:08x}")
                renames.append({"module": f.parent.name, "addr": f"{a:#010x}", "from": name, "to": f"{name}__{a:08x}"})
    for f, ed in edits.items():
        lines = f.read_text().splitlines()
        for i, (old, new) in ed.items():
            lines[i] = new + lines[i][len(old):]
        f.write_text("\n".join(lines) + "\n")
    (HERE / "dedupe_symbols.json").write_text(json.dumps(renames, indent=1))
    print(f"duplicate symbol names renamed: {len(renames)}")


if __name__ == "__main__":
    main()

