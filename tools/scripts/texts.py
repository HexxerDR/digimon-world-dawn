"""texts.py: the English text a command shows, read from the user's ROM, for the comments of disasm.py --texts.
A number of a text: number / 100 + 0x22 = file in /dat/MSG.PAK, number % 100 = text in this file (0203D390, 0203D40C)."""
import struct
import sys

sys.dont_write_bytecode = True
FIRST_FILE = 0x22
NAMES = 0x02112998              # 0203D720: names of persons, distances from the start of the table
NAMES_COUNT = 1000
LONGEST = 110

# new line, name of the player, of the Digimon, money, text variables; the others are colors and are left out
CODES = {0xfffd: ' ', 0xffed: '<player>', 0xffec: '<digimon>', 0xffe7: '<money>', **{0xfff0 + i: f'<text {i}>' for i in range(8)}}
LETTERS = {0: ' ', 0x0b: '/', 0x0c: '%', 0x0d: ':', 0x0e: "'", 0x0f: '"', 0x11: ',', 0x12: '.', 0x13: '!', 0x14: '?', 0x15: '(', 0x16: ')', 0x18: '-'}
LETTERS.update({1 + i: str(i) for i in range(10)})
LETTERS.update({0x20 + i: chr(65 + i) for i in range(26)})
LETTERS.update({0x3a + i: chr(97 + i) for i in range(26)})


def decode(d, p):
    """letters from p to the end code (0xfffe, 0xffff; 0203C60C expands the codes); unknown letters become {XX}"""
    out = ''
    while p + 2 <= len(d):
        c = struct.unpack_from('<H', d, p)[0]
        p += 2
        if c >= 0xfffe:
            break
        out += CODES.get(c, '') if c >= 0xff00 else LETTERS.get(c, '{%02X}' % c)
    out = ' '.join(out.split())
    return out if len(out) <= LONGEST else out[:LONGEST - 3] + '...'


class Texts:
    def __init__(s, rom):
        from disasm import unpack_blz
        s.pak = rom.path('/dat/MSG.PAK')
        off, _, ram, size = struct.unpack_from('<4I', rom.d, 0x20)
        s.ram, s.arm9 = ram, rom.d[off:off + size]
        magic, info = struct.unpack_from('<II', rom.d, off + size)
        if magic == 0xdec00621 and struct.unpack_from('<I', s.arm9, info + 0x14)[0]:      # end of the packed part, 0 = not packed
            s.arm9 = unpack_blz(s.arm9)
        s.files = {}

    def text(s, number):
        i, k = number // 100 + FIRST_FILE, number % 100
        if number < 0 or i >= struct.unpack_from('<I', s.pak, 0)[0]:
            return None
        if i not in s.files:
            a, n = struct.unpack_from('<II', s.pak, 4 + 8 * i)
            s.files[i] = s.pak[a:a + (n & 0x3fffffff)]
        d = s.files[i]
        if len(d) < 4 or k >= struct.unpack_from('<I', d, 0)[0] // 4:
            return None
        return decode(d, struct.unpack_from('<I', d, 4 * k)[0])

    def name(s, i):
        if not 0 <= i < NAMES_COUNT:
            return None
        t = NAMES - s.ram
        return decode(s.arm9, t + struct.unpack_from('<I', s.arm9, t + 4 * i)[0])

    def comment(s, script, p):
        """for the command at p: the name of the speaker and the texts, or None"""
        out, who = [], ''
        for a, t, k in script.operands(p):
            v = script.h[k]
            if script.x.var(v) or v == 0xffff:
                continue
            if t == 'msg':
                x = s.text(v)
                out.append('(no such text)' if x is None else '(empty text)' if not x else f'"{x}"')
            elif a == 'name':
                who = s.name(v) or ''
        return ((who + ': ') if who else '') + ' / '.join(out) if out else None
