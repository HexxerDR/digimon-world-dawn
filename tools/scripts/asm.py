"""asm.py: script files -> the bytes of the event scripts, and an object file for the linker.

python -I asm.py <folder> [-o <file.bin>] [--obj <file.o>] [--compare <game.nds or bytes>] [--map <file.txt>]
  -o         the bytes of the script file (overlay 4)
  --obj      an ELF object with one section .rodata; its symbol data_ov004_02227e20 is the start
  --compare  says whether the bytes are those of the ROM, and names the first line that differs
  --map      where every label stands
Nothing is written if there is an error. Every error is told with its file and line."""
import bisect
import difflib
import os
import re
import struct
import sys

sys.dont_write_bytecode = True
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import evscript as E  # noqa: E402

LABEL = re.compile(r'(\.?[A-Za-z0-9_]+)\s*:(?!\S)')
NAMED = re.compile(r'([A-Za-z]\w*)\s*=(?!=)\s*(.*)', re.S)
SYMBOL = 'data_ov004_02227e20'
ERRORS_MAX = 40


class Line:
    """one command: where it stands in the files and in the bytes"""
    __slots__ = ('file', 'no', 'cmd', 'args', 'at', 'size')

    def __init__(s, file, no, cmd, args, at, size):
        s.file, s.no, s.cmd, s.args, s.at, s.size = file, no, cmd, args, at, size


class Assembler:
    def __init__(s, folder, codec=None):
        s.folder, s.x = folder, codec or E.Codec()
        s.errors, s.lines, s.labels = [], [], {}            # label -> (place, file, line); local ones: (file, label)
        s.pos = E.ENTRIES * 2                               # places are counted in halfwords from the start
        s.seen_data = None

    def error(s, file, no, text):
        s.errors.append(f'{file}:{no}: {text}')

    def rows(s, name):
        """(line number, text without comment) of a file"""
        path = os.path.join(s.folder, *name.split('/'))
        try:
            with open(path, encoding='utf-8-sig') as f:
                text = f.read()
        except FileNotFoundError:
            return None
        except UnicodeDecodeError:
            s.error(name, 1, 'not a UTF-8 text file')
            return []
        return [(n, r.split(';', 1)[0].strip()) for n, r in enumerate(text.split('\n'), 1)]

    # ---- first pass: lines, labels, places ----
    def read(s):
        rows = s.rows('files.txt')
        if rows is None:
            s.error('files.txt', 1, 'the list of the files is missing')
            return
        s.names = []
        for n, r in rows:
            if not r:
                continue
            r = r.replace('\\', '/')
            if r.lower() in (x.lower() for x in s.names):
                s.error('files.txt', n, f'{r} stands in the list twice')
                continue
            s.names.append(r)
            body = s.rows(r)
            if body is None:
                s.error('files.txt', n, f'there is no file {r}')
            else:
                s.read_file(r, body)
        for d, _, fs in os.walk(s.folder):
            for f in sorted(fs):
                r = os.path.relpath(os.path.join(d, f), s.folder).replace('\\', '/')
                if f.endswith('.txt') and r not in ('files.txt', 'maps.txt') and r.lower() not in (x.lower() for x in s.names):
                    s.error(r, 1, 'this file does not stand in files.txt, the game would not get it')

    def read_file(s, name, body):
        waiting, start = '', 0
        for n, r in body:
            if waiting:
                r = f'{waiting} {r}'.strip() if r else waiting
                n0 = start
            else:
                n0 = n
            waiting = ''
            while True:                                     # labels, also in front of a command
                m = LABEL.match(r)
                if not m or n0 != n:
                    break
                s.add_label(name, n, m[1])
                r = r[m.end():].strip()
            if not r:
                continue
            if r.endswith(','):
                waiting, start = r, n0
                continue
            s.add_line(name, n0, r)
        if waiting:
            s.error(name, start, 'the line ends with a comma, but nothing follows')

    def add_label(s, name, n, lab):
        key = (name, lab) if lab[0] == '.' else lab
        if lab in ('none', '.data') or re.fullmatch(r'[rv]?\d+|[vf]_\w+', lab):
            s.error(name, n, f'{lab} cannot be the name of a label')
        elif key in s.labels:
            _, f, k = s.labels[key]
            s.error(name, n, f'label {lab} is there twice, first in {f}:{k}')
        else:
            s.labels[key] = (s.pos, name, n)

    def add_line(s, name, n, r):
        word, _, rest = r.partition(' ')
        args = [a.strip() for a in rest.split(',')] if rest.strip() else []
        if word == '.data':
            s.seen_data = (name, n)
            s.lines.append(Line(name, n, None, args, s.pos, len(args)))
            s.pos += len(args)
            return
        if s.seen_data:
            s.error(name, n, f'no command may stand behind .data ({s.seen_data[0]}:{s.seen_data[1]}); is the file behind '
                             'end.txt in files.txt?')
            s.seen_data = None
        c = s.x.byname.get(word)
        if c is None:
            near = difflib.get_close_matches(word, s.x.byname, 3)
            if word.endswith(':'):
                s.error(name, n, f'"{word}" is not a good name for a label')
            else:
                s.error(name, n, f'unknown command {word}' + (f'; did you mean {" or ".join(near)}?' if near else ''))
            return
        if c.flow == 'null':
            s.error(name, n, f'the game has no code for {word}, it would crash')
            return
        ops = [o for o in c.ops if o[1] != 'only3']
        last = c.ops[-1][1] if c.ops else ''
        few = len(ops) - (last in ('cases', 'flagstates'))
        if last == 'only3' and args and re.sub(r'^\w+\s*=\s*', '', args[0]) == '3':
            ops, few = c.ops, few + 1
        many = 1 << 30 if last in ('cases', 'flagstates') else few
        if not few <= len(args) <= many:
            want = ', '.join(a for a, _ in ops) or 'none'
            s.error(name, n, f'wrong number of operands: {word} has {few}{" or more" if many > few else ""} ({want}), '
                             f'here are {len(args)}')
            return
        size = 1 + sum(E.SIZE.get(t, 1) for _, t in ops)
        if last in ('cases', 'flagstates'):
            k = len(args) - few
            if last == 'cases' and k > E.CASES_MAX:
                s.error(name, n, f'{word} takes at most {E.CASES_MAX} cases, here are {k}')
                return
            size = 1 + (sum(E.SIZE[t] for _, t in ops[:-1]) + 1) + k * (3 if last == 'cases' else 1)
        s.lines.append(Line(name, n, c, args, s.pos, size))
        s.pos += size

    # ---- second pass: numbers ----
    def find(s, name, lab):
        key = (name, lab) if lab[:1] == '.' else lab
        if key in s.labels:
            return s.labels[key][0]
        if not re.fullmatch(r'\.?\w+', lab):
            raise E.ScriptError(f'"{lab}": a label expected')
        pool = [k[1] for k in s.labels if isinstance(k, tuple) and k[0] == name] if lab[0] == '.' else \
            [k for k in s.labels if isinstance(k, str)]
        near = difflib.get_close_matches(lab, pool, 2)
        raise E.ScriptError(f'there is no label {lab}' + (' in this file' if lab[0] == '.' else '')
                            + (f'; did you mean {" or ".join(near)}?' if near else ''))

    def target(s, ln, t, x):
        if x == 'none' and t in ('script0', 'scriptword'):
            return [0, 0]
        p = s.find(ln.file, x)
        if p >= s.code_end:
            raise E.ScriptError(f'no command stands behind the label {x}')
        if t == 'mapscript' and p not in s.starts:
            raise E.ScriptError(f'{x} does not stand in maps.txt; the game would stop for ever here')
        return [p * 2 & 0xffff, p * 2 >> 16]

    def encode(s, ln):
        if ln.cmd is None:
            return [s.x.readplain('chex', a) for a in ln.args]
        c, out, i = ln.cmd, [ln.cmd.no], 0
        for a, t in c.ops:
            if t in ('cases', 'flagstates'):
                break
            if i == len(ln.args):                           # only3 that is not there
                break
            x = ln.args[i]
            i += 1
            t = 'num' if t == 'only3' else t
            m = NAMED.fullmatch(x)
            if m:
                if m[1] != a:
                    raise E.ScriptError(f'operand {i} of {c.name} is {a}, not {m[1]}')
                x = m[2].strip()
            if not x:
                raise E.ScriptError(f'operand {i} ({a}) is empty')
            try:
                if t in E.JUMPS:
                    p, k = s.find(ln.file, x), ln.at + len(out)
                    if p >= s.code_end:
                        raise E.ScriptError(f'no command stands behind the label {x}')
                    d = p - k if t == 'jump' else k - p
                    if d < 0:
                        raise E.ScriptError(f'{x} stands ' + (f'above this line, {c.name} only goes down; use goto_back or '
                                                              'goto_script' if t == 'jump' else
                                                              f'below this line, {c.name} only goes up; use goto'))
                    if d > 0xffff:
                        raise E.ScriptError(f'jump too far: {x} is {d * 2} bytes away, {0xffff * 2} at most; use goto_script')
                    out.append(d)
                elif t in E.TARGETS:
                    out += s.target(ln, t, x)
                else:
                    out += s.x.read(t, x)
            except E.ScriptError as e:
                raise E.ScriptError(f'{e} [operand {a}]') from None
        rest = ln.args[i:]
        if c.ops and c.ops[-1][1] == 'flagstates':
            out += [len(rest)] + [s.x.readflagstate(x) for x in rest]
        elif c.ops and c.ops[-1][1] == 'cases':
            out.insert(1, len(rest))
            for x in rest:
                k, colon, lab = x.partition(':')
                if not colon:
                    raise E.ScriptError(f'"{x}": a case like 5: label expected')
                out += [s.x.readplain('num', k.strip())] + s.target(ln, 'script', lab.strip())
        return out

    def maps(s):
        """the table: 506 rows, number and label"""
        table = [None] * E.ENTRIES
        for n, r in s.rows('maps.txt') or [(1, '')]:
            if not r:
                continue
            f = r.split()
            try:
                if len(f) != 2 or not f[0].isdigit():
                    raise E.ScriptError('number of the map and label expected')
                m = int(f[0])
                if m >= E.ENTRIES:
                    raise E.ScriptError(f'value out of range: map {m} (0 to {E.ENTRIES - 1})')
                if table[m] is not None:
                    raise E.ScriptError(f'map {m} is there twice')
                table[m] = 0
                if f[1][0] == '.':
                    raise E.ScriptError(f'{f[1]}: a label without a point expected')
                table[m] = s.find('maps.txt', f[1])
                if table[m] >= s.code_end:
                    raise E.ScriptError(f'no command stands behind the label {f[1]}')
            except E.ScriptError as e:
                s.error('maps.txt', n, str(e))
        for m, t in enumerate(table):
            if t is None:
                s.error('maps.txt', 1, f'map {m} is missing')
        return [t or 0 for t in table]

    def run(s):
        s.read()
        s.code_end = next((ln.at for ln in s.lines if ln.cmd is None), s.pos)
        table = s.maps()
        s.starts = set(table)
        code = []
        for ln in s.lines:
            try:
                h = s.encode(ln)
                if len(h) != ln.size:
                    raise E.ScriptError(f'internal error: {len(h)} halfwords, {ln.size} expected')
            except E.ScriptError as e:
                s.error(ln.file, ln.no, str(e))
                h = [0] * ln.size
            code += h
        if len(code) % 2:                                   # the section ends on a word
            code.append(0)
        s.check_ends()
        return None if s.errors else struct.pack(f'<{E.ENTRIES}I', *(t * 2 for t in table)) + struct.pack(f'<{len(code)}H', *code)

    def check_ends(s):
        """the last command must stop, or the game would run into what stands behind it"""
        cmds = [ln for ln in s.lines if ln.cmd]
        if cmds and cmds[-1].cmd.flow != 'stop':
            ln = cmds[-1]
            s.error(ln.file, ln.no, f'the last command of all files is {ln.cmd.name}; a command that stops must stand behind it '
                                    '(end, return, goto_script)')


def make_object(data):
    """ELF32, ARM, little endian, relocatable: .rodata, .symtab, .strtab, .shstrtab. The scripts hold distances only, so there
    is nothing to relocate. Flags as mwccarm writes them (0x02100000)"""
    names = b'\0.rodata\0.symtab\0.strtab\0.shstrtab\0'
    strtab = b'\0' + SYMBOL.encode() + b'\0'
    # name, value, size, info, other, section: nothing; section; the start, global object
    syms = struct.pack('<IIIBBH', 0, 0, 0, 0, 0, 0) + struct.pack('<IIIBBH', 0, 0, 0, 3, 0, 1) + \
        struct.pack('<IIIBBH', 1, 0, len(data), 0x11, 0, 1)
    parts, off, at = [], 52, []
    for b in (data, syms, strtab, names):
        at.append(off)
        b = b + bytes(-len(b) % 4)
        parts.append(b)
        off += len(b)

    def head(name, kind, flags, place, size, link=0, info=0, align=1, entry=0):
        return struct.pack('<10I', name, kind, flags, 0, place, size, link, info, align, entry)
    heads = bytes(40) + head(1, 1, 2, at[0], len(data), align=4) + \
        head(9, 2, 0, at[1], len(syms), link=3, info=2, align=4, entry=16) + \
        head(17, 3, 0, at[2], len(strtab)) + head(25, 3, 0, at[3], len(names))
    top = struct.pack('<16sHHIIIIIHHHHHH', b'\x7fELF\x01\x01\x01' + bytes(9), 1, 40, 1, 0, 0, off, 0x02100000, 52, 0, 0, 40, 5, 4)
    return top + b''.join(parts) + heads


def main():
    a, opt, i = [], {}, 1
    while i < len(sys.argv):
        x = sys.argv[i]
        if x in ('-o', '--obj', '--compare', '--map'):
            i += 1
            if i == len(sys.argv):
                sys.exit(__doc__)
            opt[x] = sys.argv[i]
        elif x.startswith('-'):
            sys.exit(__doc__)
        else:
            a.append(x)
        i += 1
    if len(a) != 1:
        sys.exit(__doc__)
    if not os.path.isdir(a[0]):
        sys.exit(f'there is no folder {a[0]}')
    s = Assembler(a[0])
    data = s.run()
    if data is None:
        for e in s.errors[:ERRORS_MAX]:
            print(e)
        sys.exit(f'{len(s.errors)} error{"s" if len(s.errors) > 1 else ""}, nothing was written')
    print(f'{sum(ln.cmd is not None for ln in s.lines)} commands from {len(s.names)} files, {len(data)} bytes '
          f'({len(data) - E.ROM_SIZE:+d} to the ROM)')
    if len(data) > E.ROM_SIZE + 8:
        print('note: the overlays 6 to 9 begin 8 bytes behind the old end of the scripts, so a ROM with these scripts needs a build '
              'that moves them')
    for k, d in (('-o', data), ('--obj', make_object(data))):
        if k in opt:
            with open(opt[k], 'wb') as f:
                f.write(d)
    if '--map' in opt:
        with open(opt['--map'], 'w', encoding='utf8', newline='\n') as f:
            for k, (p, file, n) in sorted(s.labels.items(), key=lambda kv: kv[1][0]):
                f.write(f'+0x{p * 2:05x} {k if isinstance(k, str) else k[0] + " " + k[1]}\n')
    if '--compare' in opt:
        import disasm
        rom, _ = disasm.load(opt['--compare'])
        if rom == data:
            print('identical to the ROM')
            return
        n = next((i for i, (x, y) in enumerate(zip(rom, data)) if x != y), min(len(rom), len(data)))
        k = bisect.bisect_right([ln.at for ln in s.lines], n // 2) - 1
        where = f'{s.lines[k].file}:{s.lines[k].no}' if n >= E.ENTRIES * 4 else f'maps.txt, map {n // 4}'
        sys.exit(f'NOT identical to the ROM: first difference at +0x{n:x}, {where}')


if __name__ == '__main__':
    main()
