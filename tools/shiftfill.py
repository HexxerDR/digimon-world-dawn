"""filler objects for shifted test links (from work_sh1/lk.py)"""
import struct

SN = {".text": (1, 6), ".rodata": (1, 2), ".data": (1, 3), ".bss": (8, 3)}


def filler(path, name, secs):
    """object with one symbol per section; secs = {section: size}"""
    shstr, strt = bytearray(b"\0"), bytearray(b"\0")
    def put(t, n):
        o = len(t); t.extend(n.encode() + b"\0"); return o
    body, hd = bytearray(52), [(0,) * 10]
    syms = [struct.pack("<IIIBBH", 0, 0, 0, 0, 0, 0)]
    for i, (s, n) in enumerate(secs.items()):
        ty, fl = SN[s]
        o = len(body)
        if ty == 1:
            body.extend(b"\xA5" * n)
        hd.append((put(shstr, s), ty, fl, 0, o, n, 0, 0, 1, 0))
        syms.append(struct.pack("<IIIBBH", put(strt, f"{name}_{s[1:]}"), 0, n, 0x11, 0, i + 1))
    k = len(hd)
    while len(body) % 4: body.append(0)
    o = len(body); b = b"".join(syms); body.extend(b)
    hd.append((put(shstr, ".symtab"), 2, 0, 0, o, len(b), k + 1, 1, 4, 16))
    o = len(body); body.extend(strt); hd.append((put(shstr, ".strtab"), 3, 0, 0, o, len(strt), 0, 0, 1, 0))
    nm = put(shstr, ".shstrtab"); o = len(body); body.extend(shstr); hd.append((nm, 3, 0, 0, o, len(shstr), 0, 0, 1, 0))
    while len(body) % 4: body.append(0)
    sh = len(body)
    for h in hd: body += struct.pack("<10I", *h)
    struct.pack_into("<16sHHIIIIIHHHHHH", body, 0, b"\x7fELF\x01\x01\x01" + b"\0" * 9, 1, 40, 1, 0, 0, sh, 0, 52, 0, 0, 40, len(hd), len(hd) - 1)
    path.write_bytes(bytes(body))



