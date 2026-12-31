"""Without the DS ARM7 BIOS, dsd rom build cannot compute the secure-area CRC (header 0x6C): it is a CRC over the
*encrypted* secure area, and the Blowfish key table is in the BIOS. dsd then also writes a header CRC (0x15E) over the
wrong 0x6C. This takes ONLY the two secure-area CRC bytes from the original header, then recomputes the header CRC
(CRC-16/MODBUS over 0x000-0x15D) itself, so the header CRC is still checked, not copied.
Use it only to show that nothing else differs; with arm7_bios.bin in rebuild/ it is not needed.

usage: python fix_secure_crc.py <rebuilt.nds> <original.nds> <out.nds>
"""
import struct
import sys


def crc16(data, crc=0xFFFF):
    for b in data:
        crc ^= b
        for _ in range(8):
            crc = (crc >> 1) ^ 0xA001 if crc & 1 else crc >> 1
    return crc


def main(src, orig, dst):
    a = bytearray(open(src, "rb").read())
    with open(orig, "rb") as f:
        o = f.read(0x200)
    a[0x6C:0x6E] = o[0x6C:0x6E]
    hc = crc16(a[:0x15E])
    struct.pack_into("<H", a, 0x15E, hc)
    print(f"secure-area CRC taken from the original; header CRC recomputed: {hc:#06x} "
          f"(original {struct.unpack_from('<H', o, 0x15E)[0]:#06x})")
    open(dst, "wb").write(bytes(a))


if __name__ == "__main__":
    main(*sys.argv[1:4])
