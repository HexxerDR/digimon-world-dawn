"""libdrop.py: what the original linker did with a library object: a function or variable that nothing in the ROM uses is left out.
drop_unused(object, address_of) works on an rbelf.Obj: a section stays if one of its symbols has an address (address_of(name) is not
None) or if a section that stays refers to it. All other code and data sections are taken out of the object. Returns their
names. A section that stays without having an address of its own is NOT hidden: the caller reports it."""


def drop_unused(o, address_of):
    secs = set(o.code_sections()) | set(o.data_sections())
    # a function counts by its address; a variable by its own name (unnamed literals only through their users)
    live = {s.shndx for s in o.syms if s.shndx in secs and s.name and s.name[0] not in '$@.' and s.type != 3
            and address_of(s.name) is not None}
    todo = list(live)
    while todo:
        for r in o.relas.get(todo.pop(), []):
            k = o.syms[r[2]].shndx
            if k in secs and k not in live:
                live.add(k)
                todo.append(k)
    dead, names = secs - live, []
    for s in o.syms:
        if s.shndx in dead:
            if s.name and s.name[0] not in '$@.' and s.type != 3:
                names.append(s.name)
            s.shndx, s.name = 0xfff1, ''
    for k in dead:
        o.secs[k]['flags'] = 0
        o.relas.pop(k, None)
    return names
