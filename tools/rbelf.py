"""Minimal ELF32 (little-endian, ARM, relocatable) reader and writer for the rebuild (rb2).

Only what the rebuild needs: sections, the symbol table, SHT_RELA relocations (mwccarm and dsd both write RELA; the
three types seen in this project are R_ARM_PC24 = 1, R_ARM_ABS32 = 2, R_ARM_THM_CALL = 10).
"""
import struct
from pathlib import Path

SHT_PROGBITS, SHT_SYMTAB, SHT_STRTAB, SHT_RELA, SHT_NOBITS, SHT_REL = 1, 2, 3, 4, 8, 9
SHF_ALLOC, SHF_EXEC = 2, 4
SHN_UNDEF, SHN_ABS, SHN_COMMON = 0, 0xFFF1, 0xFFF2
STB_LOCAL, STB_GLOBAL, STB_WEAK = 0, 1, 2
STT_NOTYPE, STT_OBJECT, STT_FUNC, STT_SECTION = 0, 1, 2, 3
R_ARM_PC24, R_ARM_ABS32, R_ARM_THM_CALL = 1, 2, 10


def cstr(b, o):
    e = b.index(0, o)
    return b[o:e].decode("latin-1")


class Sym:
    __slots__ = ("name", "value", "size", "info", "other", "shndx")

    def __init__(self, name, value, size, info, other, shndx):
        self.name, self.value, self.size, self.info, self.other, self.shndx = name, value, size, info, other, shndx

    @property
    def bind(self):
        return self.info >> 4

    @property
    def type(self):
        return self.info & 15

    def copy(self, **kw):
        s = Sym(self.name, self.value, self.size, self.info, self.other, self.shndx)
        for k, v in kw.items():
            setattr(s, k, v)
        return s


class Obj:
    def __init__(self, path):
        self.path = Path(path)
        d = self.path.read_bytes()
        if d[:4] != b"\x7fELF" or d[4] != 1 or d[5] != 1:
            raise ValueError(f"not an ELF32 LE object: {path}")
        self.eflags, = struct.unpack_from("<I", d, 0x24)
        shoff, = struct.unpack_from("<I", d, 0x20)
        shentsize, shnum, shstrndx = struct.unpack_from("<HHH", d, 0x2E)
        self.secs = []
        for k in range(shnum):
            v = struct.unpack_from("<10I", d, shoff + k * shentsize)
            s = dict(nameoff=v[0], type=v[1], flags=v[2], off=v[4], size=v[5], link=v[6], info=v[7], align=v[8],
                     entsize=v[9])
            s["data"] = d[s["off"]:s["off"] + s["size"]] if s["type"] not in (SHT_NOBITS, 0) else b""
            self.secs.append(s)
        shstr = self.secs[shstrndx]["data"] if shnum else b""
        for s in self.secs:
            s["name"] = cstr(shstr, s["nameoff"]) if shstr else ""
        self.syms = []
        symk = next((k for k, s in enumerate(self.secs) if s["type"] == SHT_SYMTAB), None)
        if symk is not None:
            st = self.secs[symk]
            strs = self.secs[st["link"]]["data"]
            for i in range(st["size"] // 16):
                no, val, size, info, other, shndx = struct.unpack_from("<IIIBBH", d, st["off"] + i * 16)
                self.syms.append(Sym(cstr(strs, no), val, size, info, other, shndx))
        self.relas = {}                                    # target section index -> [(off, type, symidx, addend)]
        for s in self.secs:
            if s["type"] == SHT_RELA:
                lst = self.relas.setdefault(s["info"], [])
                for i in range(s["size"] // 12):
                    o, inf, a = struct.unpack_from("<IIi", d, s["off"] + i * 12)
                    lst.append((o, inf & 0xFF, inf >> 8, a))
            elif s["type"] == SHT_REL and s["size"]:
                raise ValueError(f"SHT_REL not supported: {path}")

    def code_sections(self):
        return [k for k, s in enumerate(self.secs)
                if s["type"] == SHT_PROGBITS and s["flags"] & SHF_ALLOC and s["flags"] & SHF_EXEC and s["size"]]

    def data_sections(self, ignore=(".exceptix", ".exception")):
        return [k for k, s in enumerate(self.secs)
                if s["type"] in (SHT_PROGBITS, SHT_NOBITS) and s["flags"] & SHF_ALLOC and not s["flags"] & SHF_EXEC
                and s["size"] and s["name"] not in ignore]


def write(path, eflags, sections, syms, relas):
    """sections: [(name, data, align)] code sections (become indices 1..n, SHF_ALLOC|SHF_EXEC, PROGBITS);
    syms: [Sym] with shndx already in new numbering, index 0 must be the null symbol, locals first;
    relas: {section index: [(off, type, symidx, addend)]}."""
    nloc = 0
    for i, s in enumerate(syms):
        if s.bind == STB_LOCAL:
            if i != nloc:
                raise ValueError("locals must come first")
            nloc += 1
    shstr = bytearray(b"\0")

    def sname(n):
        o = len(shstr)
        shstr.extend(n.encode() + b"\0")
        return o
    strtab = bytearray(b"\0")
    symbytes = bytearray()
    for s in syms:
        no = 0
        if s.name:
            no = len(strtab)
            strtab.extend(s.name.encode("latin-1") + b"\0")
        symbytes += struct.pack("<IIIBBH", no, s.value & 0xFFFFFFFF, s.size, s.info, s.other, s.shndx)
    body = bytearray(52)
    hdrs = [(0,) * 10]

    def add(b, al=4):
        while len(body) % al:
            body.append(0)
        o = len(body)
        body.extend(b)
        return o
    n = len(sections)
    for name, data, align in sections:
        o = add(data, max(4, align))
        hdrs.append((sname(name), SHT_PROGBITS, SHF_ALLOC | SHF_EXEC, 0, o, len(data), 0, 0, align, 0))
    symk = n + 1 + sum(1 for k in relas if relas[k])
    for k in range(1, n + 1):
        lst = relas.get(k)
        if not lst:
            continue
        b = b"".join(struct.pack("<IIi", o, (si << 8) | t, a) for o, t, si, a in sorted(lst))
        o = add(b)
        hdrs.append((sname(".rela" + sections[k - 1][0]), SHT_RELA, 0, 0, o, len(b), symk, k, 4, 12))
    o = add(bytes(symbytes))
    hdrs.append((sname(".symtab"), SHT_SYMTAB, 0, 0, o, len(symbytes), symk + 1, nloc, 4, 16))
    o = add(bytes(strtab), 1)
    hdrs.append((sname(".strtab"), SHT_STRTAB, 0, 0, o, len(strtab), 0, 0, 1, 0))
    shstrk = len(hdrs)
    nm = sname(".shstrtab")
    o = add(bytes(shstr), 1)
    hdrs.append((nm, SHT_STRTAB, 0, 0, o, len(shstr), 0, 0, 1, 0))
    while len(body) % 4:
        body.append(0)
    shoff = len(body)
    for h in hdrs:
        body += struct.pack("<10I", *h)
    struct.pack_into("<16sHHIIIIIHHHHHH", body, 0, b"\x7fELF\x01\x01\x01" + b"\0" * 9, 1, 40, 1, 0, 0, shoff,
                     eflags, 52, 0, 0, 40, len(hdrs), shstrk)
    Path(path).write_bytes(bytes(body))


def reloc_width(t):
    return 4                                   # PC24, ABS32, THM_CALL (BL pair) are all 4 bytes


def kbias(t):
    """value the instruction encodes = S + A + kbias (target address) for calls; for ABS32 the word itself"""
    return {R_ARM_PC24: 8, R_ARM_THM_CALL: 4}.get(t, 0)


def decode(t, word_bytes, P):
    """ROM truth at address P for relocation type t: the target address a call reaches, or the word (ABS32).
    Returns (value, is_blx)."""
    if t == R_ARM_ABS32:
        return struct.unpack("<I", word_bytes)[0], False
    if t == R_ARM_PC24:
        ins, = struct.unpack("<I", word_bytes)
        imm = ins & 0xFFFFFF
        if imm & 0x800000:
            imm -= 1 << 24
        tgt = P + 8 + imm * 4
        blx = (ins >> 28) == 0xF
        if blx:
            tgt += ((ins >> 24) & 1) * 2
        return tgt & 0xFFFFFFFF, blx
    if t == R_ARM_THM_CALL:
        hi, lo = struct.unpack("<HH", word_bytes)
        off = ((hi & 0x7FF) << 12) | ((lo & 0x7FF) << 1)
        if off & 0x400000:
            off -= 1 << 23
        tgt = P + 4 + off
        blx = (lo & 0xF800) == 0xE800
        if blx:
            tgt &= ~3
        return tgt & 0xFFFFFFFF, blx
    raise ValueError(f"relocation type {t}")
