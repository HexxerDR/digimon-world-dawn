"""Copy a linked ELF and add global alias symbols (new name, same value/size/type/section as an existing symbol).

`dsd rom config` looks up AutoloadCallback by name. compile.py renamed that function (0x02000a74) to the library
name _start_AutoloadDoneCallback, and dsd refuses two symbols at one address in symbols.txt, so the alias is added
to the ELF that only rom config reads. The new strings go into a new .strtab appended to the file.

usage: python elf_alias.py <in.o> <out.o> NEW=OLD [NEW=OLD ...]
"""
import struct
import sys


def main(src, dst, pairs):
    d = bytearray(open(src, "rb").read())
    shoff, = struct.unpack_from("<I", d, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", d, 0x2E)
    H = lambda k: shoff + k * shentsize
    sec = lambda k: list(struct.unpack_from("<10I", d, H(k)))
    symk = next(k for k in range(shnum) if sec(k)[1] == 2)
    sym = sec(symk)
    strk = sym[6]
    stt = sec(strk)
    strtab = bytes(d[stt[4]:stt[4] + stt[5]])
    syms = bytes(d[sym[4]:sym[4] + sym[5]])
    by_name = {}
    for i in range(len(syms) // 16):
        e = syms[i * 16:(i + 1) * 16]
        no, = struct.unpack_from("<I", e)
        name = strtab[no:strtab.index(b"\0", no)].decode(errors="replace")
        if i >= sym[7]:                     # globals only
            by_name.setdefault(name, e)
    new_str = bytearray(strtab)
    new_syms = bytearray(syms)
    for new, old in pairs:
        if new in by_name:
            continue
        e = bytearray(by_name[old])
        struct.pack_into("<I", e, 0, len(new_str))
        new_str += new.encode() + b"\0"
        new_syms += e
        print(f"alias {new} -> {old}")

    def append(b):
        while len(d) % 4:
            d.append(0)
        o = len(d); d.extend(b); return o
    stt[4], stt[5] = append(new_str), len(new_str)
    sym[4], sym[5] = append(new_syms), len(new_syms)
    struct.pack_into("<10I", d, H(strk), *stt)
    struct.pack_into("<10I", d, H(symk), *sym)
    open(dst, "wb").write(bytes(d))


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2], [a.split("=", 1) for a in sys.argv[3:]])
