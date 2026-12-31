"""disasm.py: the event scripts of the game -> script files.

python -I disasm.py <game.nds or the bytes of overlay 4> <folder> [--texts]
  folder    gets files.txt (order of the files), maps.txt (table of the maps) and the script files; it must be new or empty
  --texts   writes the English text behind each command that shows one, as a comment. These comments are text of the game: keep
            such files for yourself. Needs the .nds
Works on every file the assembler makes, not only on the one of the ROM."""
import bisect
import collections
import os
import struct
import sys

sys.dont_write_bytecode = True
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import evscript as E  # noqa: E402

SHARED_FROM = 8192              # a stretch longer than this (bytes) is cut: the map itself and files of shared scripts
SHARED_SIZE = 6144              # size after which a file of shared scripts ends at the next good place
# what a script is for, from the command that names it; the first rule that fits gives the label its name
ROLE = {27: 'area', 336: 'talk', 333: 'case', 334: 'case', 135: 'thread', 137: 'thread', 138: 'thread', 285: 'thread', 2: 'sub',
        4: 'part', 238: 'part', 274: 'part', 26: 'area', 335: 'talk'}
RANK = [27, 336, 333, 334, 138, 137, 135, 285, 2, 4, 238, 274, 26, 335]


def unpack_blz(d):
    """the compression of the ARM9 overlays: read from the end to the front"""
    size, extra = struct.unpack_from('<II', d, len(d) - 8)
    head, size = size >> 24, size & 0xffffff
    if not extra:
        return d
    out = bytearray(d) + bytearray(extra)
    src, dst, stop = len(d) - head, len(out), len(d) - size
    while src > stop:
        src -= 1
        bits = out[src]
        for k in range(8):
            if src <= stop:
                break
            if bits & 0x80 >> k:
                src -= 2
                v = out[src] | out[src + 1] << 8
                for _ in range((v >> 12) + 3):
                    dst -= 1
                    out[dst] = out[dst + (v & 0xfff) + 3]
            else:
                src -= 1
                dst -= 1
                out[dst] = out[src]
    return bytes(out)


class Rom:
    def __init__(s, d):
        s.d = d
        s.fat = struct.unpack_from('<I', d, 0x48)[0]

    def file(s, i):
        a, b = struct.unpack_from('<II', s.d, s.fat + 8 * i)
        return s.d[a:b]

    def overlay(s, i):
        o, n = struct.unpack_from('<II', s.d, 0x50)
        for p in range(o, o + n, 32):
            no, addr, size, _, ctor, _, f, fl = struct.unpack_from('<8I', s.d, p)
            if no == i:
                d = s.file(f)
                d = unpack_blz(d) if fl >> 24 & 1 else d
                if len(d) != size:
                    sys.exit(f'overlay {i}: {len(d)} bytes unpacked, {size} expected')
                return addr, d[:ctor - addr]                # what follows only fills the overlay up to 32 bytes

    def path(s, name):
        fnt = struct.unpack_from('<I', s.d, 0x40)[0]
        folder, parts = 0, name.strip('/').split('/')
        for k, part in enumerate(parts):
            p, f = struct.unpack_from('<IH', s.d, fnt + 8 * folder)
            p += fnt
            while True:
                n = s.d[p]
                if not n:
                    raise KeyError(name)
                nm = s.d[p + 1:p + 1 + (n & 0x7f)].decode('latin-1')
                p += 1 + (n & 0x7f)
                if n & 0x80:
                    sub = struct.unpack_from('<H', s.d, p)[0] & 0xfff
                    p += 2
                    if nm.lower() == part.lower() and k < len(parts) - 1:
                        folder = sub
                        break
                else:
                    if nm.lower() == part.lower() and k == len(parts) - 1:
                        return s.file(f)
                    f += 1


class Ref:
    """one place that names a script or a line: command at p, operand halfword at k, kind of the operand"""
    __slots__ = ('p', 'op', 'to', 'kind', 'arg')

    def __init__(s, p, op, to, kind, arg=None):
        s.p, s.op, s.to, s.kind, s.arg = p, op, to, kind, arg


class Script:
    def __init__(s, data, codec):
        s.x, s.data = codec, data
        if len(data) % 4:
            sys.exit('the length of a script file is a multiple of 4')
        s.table = struct.unpack_from(f'<{E.ENTRIES}I', data, 0)
        s.h = h = struct.unpack(f'<{len(data) // 2}H', data)
        s.first = E.ENTRIES * 2                             # places are counted in halfwords from the start
        s.lines, s.refs, s.order = {}, [], []
        p = s.first
        while p < len(h) and not s.tail(p):
            c = s.x.cmds.get(h[p])
            if c is None or c.flow == 'null':
                sys.exit(f'+0x{p * 2:x}: {h[p]} is not a command (behind +0x{s.order[-1] * 2:x})')
            n = s.length(p, c)
            s.lines[p] = (c, n)
            s.order.append(p)
            p += 1 + n
        s.end = p
        for m, t in enumerate(s.table):
            if t & 1 or t // 2 not in s.lines:
                sys.exit(f'map {m}: +0x{t:x} is not the start of a command')
        for p in s.order:
            s.find_refs(p)
        for r in s.refs:
            if r.to not in s.lines:
                sys.exit(f'+0x{r.p * 2:x}: the target +0x{r.to * 2:x} is not the start of a command')
        s.reached = s.walk()

    def tail(s, p):
        """the bytes behind the last command: bx lr of Thumb and the filler up to a word"""
        return s.h[p] == 0x4770 and not any(s.h[p + 1:])

    def length(s, p, c):
        h, n = s.h, 0
        if c.ops and c.ops[-1][1] == 'cases':
            return 4 + 3 * h[p + 1]
        if c.ops and c.ops[-1][1] == 'flagstates':
            return 2 + h[p + 2]
        for _, t in c.ops:
            n += (h[p + 1] == 3) if t == 'only3' else E.SIZE[t]
        return n

    def word(s, p):
        return s.h[p] | s.h[p + 1] << 16

    def operands(s, p):
        """(name, type, place of its first halfword) of every operand that stands there"""
        c, _ = s.lines[p]
        k = p + 2 if c.ops and c.ops[-1][1] == 'cases' else p + 1
        for a, t in c.ops:
            if t == 'only3':
                if s.h[p + 1] == 3:
                    yield a, 'num', k
                return
            yield a, t, k
            k += E.SIZE.get(t, 0)

    def find_refs(s, p):
        c, _ = s.lines[p]
        area = None
        for a, t, k in s.operands(p):
            if t == 'jump':
                s.refs.append(Ref(p, c.no, k + s.h[k], 'jump'))
            elif t == 'back':
                s.refs.append(Ref(p, c.no, k - s.h[k], 'jump'))
            elif t in E.TARGETS:
                w = s.word(k)
                if w or t in ('script', 'mapscript'):
                    if w & 1:
                        sys.exit(f'+0x{p * 2:x}: odd target 0x{w:x}')
                    s.refs.append(Ref(p, c.no, w // 2, t, 'default' if a == 'default' else area))
            elif t == 'cases':
                for i in range(s.h[p + 1]):
                    s.refs.append(Ref(p, c.no, s.word(k + 3 * i + 1) // 2, 'script', s.h[k + 3 * i]))
            elif a in ('area', 'char', 'thread') and s.x.var(s.h[k]) is None:
                area = s.h[k]

    def walk(s):
        """commands that the maps reach, from all entries of the table. Other parts of the game start only scripts of the table"""
        out = collections.defaultdict(list)
        for r in s.refs:
            if r.kind != 'scriptword':
                out[r.p].append(r.to)
        q, seen = [t // 2 for t in s.table], set()
        while q:
            p = q.pop()
            while p not in seen and p in s.lines:
                seen.add(p)
                q += out[p]
                if s.lines[p][0].flow == 'stop':
                    break
                p += 1 + s.lines[p][1]
        return seen

    # ---- names and files ----
    def layout(s):
        starts = sorted({t // 2 for t in s.table})
        s.mapof = {t: [m for m, x in enumerate(s.table) if x // 2 == t] for t in starts}
        users = collections.defaultdict(list)
        for r in s.refs:
            users[r.to].append(r)
        s.users = users
        if starts[0] != s.first:
            sys.exit(f'+0x{s.first * 2:x}: there are commands in front of the first map')
        # places where one file may end and the next begin: behind a stop, and no jump goes across
        cut, reach, stop = set(), s.first, True
        low = {}
        for r in s.refs:
            if r.kind == 'jump' and r.to < r.p:
                low[r.to] = max(low.get(r.to, 0), r.p + 1)
        for p in s.order:
            if stop and p >= reach:
                cut.add(p)
            c, n = s.lines[p]
            stop = c.flow == 'stop'
            reach = max([reach, low.get(p, 0)] + [r.to for r in s.refs_at(p) if r.kind == 'jump'])
        for t in starts:
            if t not in cut:
                sys.exit(f'map {s.mapof[t][0]}: a jump goes across its start, or the code in front runs into it')
        files, shared = [], 0
        for a, b in zip(starts, starts[1:] + [s.end]):
            name = f'map_{s.mapof[a][0]:03d}'
            if (b - a) * 2 <= SHARED_FROM:
                files.append((name, a, b))
                continue
            inside = [p for p in s.order if a <= p < b and p in cut] + [b]
            k = 1                                           # the map itself: up to the first script that only others use
            while k < len(inside) - 1:
                use = [r for q in range(inside[k], inside[k + 1]) for r in users.get(q, ()) if r.kind != 'jump']
                if use and not any(a <= r.p < inside[k] for r in use):
                    break
                k += 1
            files.append((name, a, inside[k]))
            begin = inside[k]
            for i in range(k + 1, len(inside)):
                size = (inside[i] - begin) * 2
                open_ = any((begin <= r.p < inside[i]) != (begin <= r.to < inside[i]) and inside[k] <= min(r.p, r.to)
                            and max(r.p, r.to) < b for r in s.refs_in(begin, inside[i]))
                if inside[i] == b or size >= SHARED_SIZE * 2 or size >= SHARED_SIZE and not open_:
                    shared += 1
                    files.append((f'shared_{shared:02d}', begin, inside[i]))
                    begin = inside[i]
        s.files = files
        s.label = {}
        for name, a, b in files:
            taken, small, count = {name}, 0, collections.Counter()
            for p in s.order[bisect.bisect_left(s.order, a):bisect.bisect_left(s.order, b)]:
                if p in s.mapof:
                    s.label[p] = name
                    continue
                use = users.get(p)
                if not use:
                    continue
                use2 = [r for r in use if r.kind != 'jump']
                if not use2:
                    small += 1
                    s.label[p] = f'.{small}'
                    continue
                r = min(use2, key=lambda r: (RANK.index(r.op), r.p))
                own = name.startswith('map') and a <= r.p < b
                w = ROLE[r.op]
                if own and r.arg == 'default':
                    w = 'default'
                elif own and r.arg is not None and w in ('area', 'talk', 'case', 'thread'):
                    w = f'{w}{r.arg}' if r.arg < 0x8000 else f'{w}m{0x10000 - r.arg}'
                else:
                    count[w] += 1
                    w = f'{w}_{count[w]}'
                lab, i = f'{name}_{w}', 1
                while lab in taken:
                    i += 1
                    lab = f'{name}_{w}_{i}'
                taken.add(lab)
                s.label[p] = lab

    def refs_at(s, p):
        if not hasattr(s, 'by_p'):
            s.by_p = collections.defaultdict(list)
            for r in s.refs:
                s.by_p[r.p].append(r)
        return s.by_p.get(p, ())

    def refs_in(s, a, b):
        for p in s.order[bisect.bisect_left(s.order, a):bisect.bisect_left(s.order, b)]:
            yield from s.refs_at(p)
            yield from s.users.get(p, ())

    # ---- text ----
    def text(s, p):
        c, _ = s.lines[p]
        out = []
        for a, t, k in s.operands(p):
            pre = f'{a}=' if c.named and (t in E.PLAIN or t in E.WORDS) else ''
            if t in E.JUMPS:
                out.append(s.label[k + s.h[k] if t == 'jump' else k - s.h[k]])
            elif t in E.TARGETS:
                w = s.word(k)
                out.append(s.label[w // 2] if w or t in ('script', 'mapscript') else 'none')
            elif t == 'cases':
                out += [f'\n        {s.x.plain("num", s.h[q])}: {s.label[s.word(q + 1) // 2]}'
                        for q in range(k, k + 3 * s.h[p + 1], 3)]
            elif t == 'flagstates':
                out += [s.x.flagstate(v) for v in s.h[k + 1:k + 1 + s.h[k]]]
            else:
                out.append(pre + s.x.show(t, s.h[k:k + 2]))
        return ('    ' + c.name + ' ' + ', '.join(out)).rstrip().replace(', \n', ',\n')

    def usedby(s, p, name):
        """who uses a script of another file"""
        out, more = [], 0
        for r in sorted(s.users.get(p, ()), key=lambda r: r.p):
            f = s.files[bisect.bisect_right([x[1] for x in s.files], r.p) - 1][0]
            if f != name and f not in out:
                out.append(f)
        return f'  ; used by {", ".join(out[:6])}{f" and {len(out) - 6} more" if len(out) > 6 else ""}' if out else ''

    def write(s, folder, texts=None):
        os.makedirs(folder, exist_ok=True)
        if os.listdir(folder):
            sys.exit(f'{folder} is not empty')
        s.layout()

        def put(name, lines):
            with open(os.path.join(folder, name), 'w', encoding='utf8', newline='\n') as f:
                f.write('\n'.join(lines) + '\n')
        for sub in ('maps', 'shared'):
            os.makedirs(os.path.join(folder, sub))
        order = ['; The script files in the order in which they stand in the game. A new file needs a line here.']
        for name, a, b in s.files:
            path = f'{"maps" if name.startswith("map") else "shared"}/{name}.txt'
            order.append(path)
            if name.startswith('map'):
                ms = s.mapof[a]
                out = [f'; map {", ".join(map(str, ms))}']
            else:
                out = ['; scripts that several maps share or that stand apart from their map']
            own = s.order[bisect.bisect_left(s.order, a):bisect.bisect_left(s.order, b)]
            run = 0                                         # commands of an announced stretch that are still to come
            for i, p in enumerate(own):
                lab = s.label.get(p)
                if lab and lab[0] != '.':
                    out += ['', f'{lab}:{s.usedby(p, name)}']
                note = texts(s, p) if texts else None
                if p not in s.reached and not run:          # as far as the next script that has a name
                    run = 1
                    while i + run < len(own) and own[i + run] not in s.reached and s.label.get(own[i + run], '.')[0] == '.':
                        run += 1
                    if run > 3:
                        out.append(f'    ; ---- the game never gets to the next {run} commands ----')
                    long_ = run > 3
                if p not in s.reached:
                    run -= 1
                    if not long_:
                        note = 'never run' + (f'; {note}' if note else '')
                if lab and lab[0] == '.':
                    out.append(f'{lab}:')
                out.append(s.text(p) + (f'    ; {note}' if note else ''))
            put(path, out)
        rest = s.h[s.end:]
        order.append('end.txt')
        put('end.txt', ['; what stands behind the last command in the ROM; no command, origin unknown (as Thumb code: bx lr)',
                        '    .data ' + ', '.join(f'0x{v:04x}' for v in rest)] if rest else ['; nothing'])
        put('files.txt', order)
        put('maps.txt', ['; The table at the start of the script file: number of the map, the script that runs when the map begins.',
                         '; The game stops for ever if goto_map names a script that is not in this table.']
            + [f'{m:3} {s.label[t // 2]}' for m, t in enumerate(s.table)])


def load(path):
    d = open(path, 'rb').read()
    if len(d) > 0x200 and d[0x15c:0x15e] == b'\x56\xcf':           # check sum of the logo: a DS ROM
        rom = Rom(d)
        addr, d = rom.overlay(4)
        if addr != E.BASE:
            sys.exit(f'overlay 4 stands at 0x{addr:08x}, 0x{E.BASE:08x} expected: another version of the game?')
        return d, rom
    return d, None


def main():
    a = [x for x in sys.argv[1:] if not x.startswith('--')]
    opt = [x for x in sys.argv[1:] if x.startswith('--')]
    if len(a) != 2 or set(opt) - {'--texts'}:
        sys.exit(__doc__)
    data, rom = load(a[0])
    texts = None
    if opt:
        if not rom:
            sys.exit('--texts needs the .nds')
        import texts as T
        texts = T.Texts(rom).comment
    s = Script(data, E.Codec())
    s.write(a[1], texts)
    n = len(s.order)
    dead = [p for p in s.order if p not in s.reached]
    print(f'{n} commands, {len({s.lines[p][0].no for p in s.order})} different ones, in {len(s.files)} files; '
          f'{len(dead)} commands ({sum(2 + 2 * s.lines[p][1] for p in dead)} bytes) that nothing reaches; '
          f'{len(data) - s.end * 2} bytes behind the last command')


if __name__ == '__main__':
    main()
