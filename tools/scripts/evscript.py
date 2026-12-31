"""evscript.py: what the disassembler (disasm.py) and the assembler (asm.py) share: the command table (commands.txt), the names
(names.txt), and how one operand is written and read. The format is described in README.txt."""
import os
import re
import sys

sys.dont_write_bytecode = True
HERE = os.path.dirname(os.path.abspath(__file__))
BASE = 0x02227E20               # address of the script file in memory (overlay 4)
ENTRIES = 506                   # maps in the table at its start
ROM_SIZE = 376760               # bytes in the ROM (USA)
COMMANDS = 385                  # size of the table of handlers, 0211DAE4
GOTO_MAP = 48                   # its target must stand in the table: 0203E58C searches the table without an end
CASES_MAX = 0x40                # 020493E4 and 02049494 keep the cases in arrays of this size

# type -> (lowest, highest, written in hex, may be a variable). A variable is a halfword 0x8001 to 0x8048 (020497B0).
PLAIN = {
    'num': (-0x8000, 0x7fff, False, True),
    'unum': (0, 0xffff, False, True),
    'u8': (0, 0xff, False, True),
    's8': (-0x80, 0x7f, False, True),
    'hex': (0, 0xffff, True, True),
    'flag': (0, 0x7fff, True, True),
    'msg': (-1, 0x7fff, False, True),
    'char': (0, 0xffff, False, True),
    'item': (0, 0x7fff, False, True),
    'const': (-0x8000, 0x7fff, False, False),       # the handler reads the halfword itself
    'chex': (0, 0xffff, True, False),
}
WORDS = {'word': False, 'hex32': True}              # two halfwords, low one first
TARGETS = ('script', 'script0', 'scriptword', 'mapscript')
JUMPS = ('jump', 'back')
SIZE = {**{k: 1 for k in PLAIN}, **{k: 2 for k in (*WORDS, *TARGETS)}, 'jump': 1, 'back': 1, 'reg': 1, 'regopt': 1,
        'var': 1, 'flagstate': 1, 'regcmp': 2, 'varcmp': 2}
CMP = ['==', '<', '>', '<=', '>=', '!=']


class ScriptError(Exception):
    pass


class Command:
    def __init__(s, no, name, state, ops, flow, handler, evidence):
        s.no, s.name, s.state, s.ops, s.flow, s.handler, s.evidence = no, name, state, ops, flow, handler, evidence
        # names in front of the values when there are two or more plain ones
        s.named = sum(t in PLAIN or t in WORDS for _, t in ops) >= 2


def load_commands(path=None):
    path = path or os.path.join(HERE, 'commands.txt')
    out, names = {}, {}
    for n, line in enumerate(open(path, encoding='utf8'), 1):
        if not line.strip() or line.startswith('#'):
            continue
        f = [x.strip() for x in line.split('|', 7)]
        if len(f) != 8:
            raise ScriptError(f'{path}:{n}: 8 columns expected')
        ops = []
        for o in ([] if f[3] == '-' else f[3].split()):
            a, _, t = o.partition(':')
            t = t or a
            if t not in SIZE and t not in ('flagstates', 'cases', 'only3'):
                raise ScriptError(f'{path}:{n}: unknown operand type {t}')
            ops.append((a, t))
        c = Command(int(f[0]), f[1], f[2], ops, f[4], f[5], f[7])
        if c.no in out or c.name in names:
            raise ScriptError(f'{path}:{n}: number or name stands in the table twice')
        out[c.no] = names[c.name] = c
    if sorted(out) != list(range(COMMANDS)):
        raise ScriptError(f'{path}: not all numbers 0 to {COMMANDS - 1}')
    return out, names


def load_names(path=None):
    """names of variables and flags: kind | number | name | evidence"""
    path = path or os.path.join(HERE, 'names.txt')
    by_no, by_name = {'var': {}, 'flag': {}}, {}
    for n, line in enumerate(open(path, encoding='utf8'), 1):
        if not line.strip() or line.startswith('#'):
            continue
        f = [x.strip() for x in line.split('|', 3)]
        no = int(f[1], 0)
        if f[0] not in by_no or no in by_no[f[0]] or f[2] in by_name or not re.fullmatch(r'[vf]_\w+', f[2]):
            raise ScriptError(f'{path}:{n}: wrong kind, number or name')
        by_no[f[0]][no] = f[2]
        by_name[f[2]] = (f[0], no)
    return by_no, by_name


def signed(v):
    return v - 0x10000 if v & 0x8000 else v


class Codec:
    def __init__(s, cmds=None, names=None):
        s.cmds, s.byname = cmds or load_commands()
        s.no2name, s.name2no = names or load_names()

    # ---- numbers -> text ----
    def var(s, v):
        """text of a halfword that stands for a variable, or None"""
        if 0x8001 <= v <= 0x8008:
            return f'r{v - 0x8001}'
        if 0x8009 <= v <= 0x8048:
            return s.no2name['var'].get(v - 0x8009, f'v{v - 0x8009}')
        return None

    def flag(s, v):
        return s.no2name['flag'].get(v, f'0x{v:04x}')

    def plain(s, t, v):
        lo, hi, hx, may = PLAIN[t]
        if may and s.var(v):
            return s.var(v)
        x = v if t in ('hex', 'chex', 'unum', 'u8', 'char') else signed(v)
        if not lo <= x <= hi:
            return f'raw(0x{v:04x})'
        return s.flag(x) if t == 'flag' else f'0x{x:x}' if hx else str(x)

    def flagstate(s, v):
        return f'{s.flag(v & 0x7fff)}:{"on" if v & 0x8000 else "off"}'

    def show(s, t, h):
        """text of one operand (no targets) from its halfwords"""
        v = h[0]
        if t in PLAIN:
            return s.plain(t, v)
        if t in WORDS:
            w = v | h[1] << 16
            return f'0x{w:x}' if WORDS[t] else str(w - (1 << 32) if w >> 31 else w)
        if t == 'flagstate':
            return s.flagstate(v)
        if t == 'regopt' and v == 0xffff:
            return 'none'
        if t in ('reg', 'regopt'):                          # number of a register, or a variable that holds this number
            return f'r{v}' if v < 8 else f'[{s.var(v)}]' if s.var(v) else f'raw(0x{v:04x})'
        if t == 'var':
            return s.var(v) if 0x8009 <= v <= 0x8048 else f'raw(0x{v:04x})'
        if t == 'regcmp':
            if v >> 8 < 6 and v & 0xff < 8:
                return f'r{v & 0xff} {CMP[v >> 8]} {signed(h[1])}'
            return f'raw(0x{v:04x}) ? {signed(h[1])}'
        if t == 'varcmp':
            k = v & 0xfff
            if v >> 12 < 6 and k < 0x40:
                return f'{s.var(k + 0x8009)} {CMP[v >> 12]} {s.plain("num", h[1])}'
            return f'raw(0x{v:04x}) ? {s.plain("num", h[1])}'
        raise ScriptError(f'type {t}')

    # ---- text -> numbers ----
    def number(s, x):
        x = x.strip()
        if not re.fullmatch(r'[+-]?(0[xX][0-9a-fA-F]+|\d+)', x):
            raise ScriptError(f'"{x}" is not a number')
        neg, y = x[0] == '-', x.lstrip('+-')
        n = int(y, 16) if y[:2].lower() == '0x' else int(y)
        return -n if neg else n

    def rawvalue(s, x):
        m = re.fullmatch(r'raw\((0[xX][0-9a-fA-F]{1,4})\)', x)
        return int(m[1], 16) if m else None

    def varvalue(s, x):
        m = re.fullmatch(r'([rv])(\d+)', x)
        if m:
            n = int(m[2])
            if n >= (8 if m[1] == 'r' else 64):
                raise ScriptError(f'there is no variable {x} (r0 to r7, v0 to v63)')
            return n + (0x8001 if m[1] == 'r' else 0x8009)
        if x.startswith('v_'):
            if s.name2no.get(x, ('',))[0] != 'var':
                raise ScriptError(f'unknown variable {x} (see names.txt)')
            return s.name2no[x][1] + 0x8009
        return None

    def flagvalue(s, x):
        if x.startswith('f_'):
            if s.name2no.get(x, ('',))[0] != 'flag':
                raise ScriptError(f'unknown flag {x} (see names.txt)')
            return s.name2no[x][1]
        n = s.number(x)
        if not 0 <= n <= 0x7fff:
            raise ScriptError(f'value out of range: flag {x} (0 to 0x7fff)')
        return n

    def readplain(s, t, x):
        lo, hi, _, may = PLAIN[t]
        r = s.rawvalue(x)
        if r is not None:
            return r
        v = s.varvalue(x)
        if v is not None:
            if not may:
                raise ScriptError(f'{x}: this operand cannot be a variable, the game reads the number itself')
            return v
        n = s.flagvalue(x) if t == 'flag' else s.number(x)
        if not lo <= n <= hi:
            raise ScriptError(f'value out of range: {x} ({lo} to {hi})')
        if may and s.var(n & 0xffff):
            raise ScriptError(f'value out of range: the game takes {x} for the variable {s.var(n & 0xffff)}')
        return n & 0xffff

    def readflagstate(s, x):
        a, c, b = x.rpartition(':')
        if not c or b.strip() not in ('on', 'off'):
            raise ScriptError(f'"{x}": a flag with :on or :off expected')
        return s.flagvalue(a.strip()) | (0x8000 if b.strip() == 'on' else 0)

    def read(s, t, x):
        """halfwords of one operand (no targets)"""
        x = x.strip()
        if t in PLAIN:
            return [s.readplain(t, x)]
        if t in WORDS:
            n = s.number(x)
            if not -(1 << 31) <= n < 1 << 32:
                raise ScriptError(f'value out of range: {x} (32 bits)')
            return [n & 0xffff, n >> 16 & 0xffff]
        if t == 'flagstate':
            return [s.readflagstate(x)]
        if t in ('reg', 'regopt'):
            if t == 'regopt' and x == 'none':
                return [0xffff]
            r = s.rawvalue(x)
            if r is not None:
                return [r]
            m = re.fullmatch(r'\[(\w+)\]', x)
            v = s.varvalue(m[1] if m else x)
            if v is None or (not m and v > 0x8008):
                raise ScriptError(f'"{x}": a register r0 to r7 expected')
            return [v if m else v - 0x8001]
        if t == 'var':
            v = s.rawvalue(x)
            v = s.varvalue(x) if v is None else v
            if v is None or 0x8001 <= v <= 0x8008:
                raise ScriptError(f'"{x}": a variable v0 to v63 or v_name expected')
            return [v]
        m = re.fullmatch(r'(\S+)\s*(==|!=|<=|>=|<|>|\?)\s*(\S+)', x)
        if t in ('regcmp', 'varcmp') and m:
            v = s.rawvalue(m[1])
            if (v is None) == (m[2] == '?'):
                raise ScriptError(f'"{x}": not a comparison')
            if v is None:
                v = s.varvalue(m[1])
                if v is None or (v <= 0x8008) != (t == 'regcmp'):
                    raise ScriptError(f'"{m[1]}": {"a register r0 to r7" if t == "regcmp" else "a variable v0 to v63"} expected')
                v = v - 0x8001 | CMP.index(m[2]) << 8 if t == 'regcmp' else v - 0x8009 | CMP.index(m[2]) << 12
            return [v, s.readplain('const' if t == 'regcmp' else 'num', m[3])]
        raise ScriptError(f'"{x}": a comparison like {"r0" if t == "regcmp" else "v0"} == 1 expected')
