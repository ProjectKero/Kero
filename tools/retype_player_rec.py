"""Retype raw level-player pointers as PlayerState *.

python tools/retype_player_rec.py FILE...

Rewrites, function by function,

    u8 *rec = ctx + (ctx[0xE] * 0xA0) + 0x14;      (any paren/index spelling)
    ... *(f32 *) (rec + 0x28) ... M2C_FIELD(rec, Actor **, 0x10) ...

as

    PlayerState *rec = &((LevelData *) ctx)->playerStates[ctx[0xE]];
    ... rec->aimCap ... rec->actor ...

A variable is only retyped when every use in its function becomes a field
access (or a plain pass-through of the pointer); any other use, pointer
arithmetic in particular, would silently scale by sizeof(PlayerState), so
those are left untouched and listed. Field reads whose access type differs
from the field (a pointer read as s32, say) keep a cast; a write of a
different type, or a float/int reinterpretation, also leaves the variable
alone."""
import re
import sys

PTR = 'ptr'
FIELDS = {0x00: ('field00', 'u8'), 0x01: ('active', 'u8'), 0x02: ('finished', 'u8'),
          0x03: ('character', 'u8'), 0x04: ('parts[0]', PTR), 0x08: ('parts[1]', PTR),
          0x0C: ('parts[2]', PTR), 0x10: ('frog', PTR), 0x14: ('catapult', PTR),
          0x18: ('frogs[0]', PTR), 0x1C: ('frogs[1]', PTR), 0x20: ('frogs[2]', PTR),
          0x24: ('field24', 'f32'), 0x28: ('aimCap', 'f32'),
          0x64: ('preset.unk24', 'u8'), 0x65: ('preset.unk25', 'u8'),
          0x66: ('preset.unk26', 'u8'), 0x67: ('preset.unk27', 'u8'),
          0x68: ('score', 's32'), 0x6C: ('targetDistance', 'f32'), 0x70: ('field70', 'u8'),
          0x76: ('field76', 'u8'),
          0x77: ('thrownCount', 'u8'), 0x7C: ('highlightedThrowSlot', 'u8'),
          0x7D: ('padSlotIndex', 's8'), 0x7E: ('field7E', 'u8'), 0x7F: ('field7F', 'u8'),
          0x80: ('field80', 'u8'), 0x84: ('controlScheme', 'u8'), 0x88: ('field88', 's32'),
          0x8C: ('field8C', 's32'),
          0x90: ('field90', 'f32'), 0x94: ('field94', 'f32'), 0x98: ('field98', 's16'),
          0x9A: ('field9A', 's16'), 0x9C: ('field9C', 's16')}
for k in range(9):
    FIELDS[0x40 + 4 * k] = ('preset.params[%d]' % k, 'f32')
for k in range(5):
    FIELDS[0x71 + k] = ('throwOutcomeCode[%d]' % k, 'u8')
for k in range(3):
    FIELDS[0x78 + k] = ('field78[%d]' % k, 'u8')

# byte arrays indexed by a variable, and what `rec + off` takes the address of
ARRAYS = [(0x71, 5, 'throwOutcomeCode'), (0x78, 3, 'field78')]
ADDRESSES = {0x04: 'parts', 0x18: 'frogs', 0x24: 'stats', 0x40: 'preset',
             0x71: 'throwOutcomeCode', 0x78: 'field78'}

INTS = {'u8', 's8', 'u16', 's16', 'u32', 's32', 'char', 'int'}
SIZE = {'u8': 1, 's8': 1, 'char': 1, 'u16': 2, 's16': 2, 'u32': 4, 's32': 4, 'int': 4,
        'f32': 4, PTR: 4}


def strip_parens(e):
    e = e.strip()
    while e.startswith('(') and e.endswith(')'):
        depth = 0
        for i, c in enumerate(e):
            depth += c == '('
            depth -= c == ')'
            if depth == 0 and i != len(e) - 1:
                return e
        e = e[1:-1].strip()
    return e


def active_index(index, base):
    """The level's activePlayer byte, however it was spelled; else None."""
    pats = [r'\*\(u8 \*\) \(\(?(?:\(u8 \*\) )?(\w+)\)? \+ 0xE\)',
            r'M2C_FIELD\((?:\((?:void|u8) \*\) )?(\w+), u8 \*, 0xE\)',
            r'\(\(u8 \*\) (\w+)\)\[0xE\]', r'(\w+)\[0xE\]', r'(\w+)->activePlayer']
    for p in pats:
        m = re.match(p + '$', index)
        if m:
            return m.group(1)
    return None


def parse_rec(expr):
    """base, index for `base + index * 0xA0 + 0x14`, else None."""
    e = strip_parens(expr)
    m = re.match(r'(?:\((?:u8|void) \*\) )?(\w+) \+ (.*)$', e)
    if not m:
        return None
    base, rest = m.group(1), strip_parens(m.group(2))
    m = re.match(r'(.*) \+ 0x14$', rest)
    if not m:
        return None
    m = re.match(r'(.*) \* 0xA0$', strip_parens(m.group(1)))
    if not m:
        return None
    return base, strip_parens(m.group(1))


def level_expr(base, body):
    if base == 'g_levelData' or re.search(r'\bLevelData \*%s\b' % base, body):
        return base
    return '((LevelData *) %s)' % base


def record_expr(base, index, body):
    """&...->playerStates[...] for `base + index * 0xA0 + 0x14`."""
    m = re.match(r'(\w+)->activePlayer$', index)
    if m and level_expr(m.group(1), body) == m.group(1):
        return '&%s->playerStates[%s->activePlayer]' % (m.group(1), m.group(1))
    lv = level_expr(base, body)
    if active_index(index, base) is not None:
        if lv != base and re.search(r'\bu8 \*%s\b' % re.escape(base), body):
            index = '%s[0xE]' % base
        else:
            index = '%s->activePlayer' % lv
    return '&%s->playerStates[%s]' % (lv, index)


def field_access(name, ctype, off, write):
    if off not in FIELDS:
        return None
    path, ftype = FIELDS[off]
    ctype = ctype.strip()
    pointer = ctype.endswith('*')
    if ftype == PTR:
        # the fields are Actor *; any other pointer type keeps a cast so
        # arithmetic on the result still steps in that type
        if ctype in ('Actor *', 'struct Actor *', 'void *') or (pointer and write):
            return '%s->%s' % (name, path)
        if pointer:
            return '((%s) %s->%s)' % (ctype, name, path)
        if ctype in ('s32', 'u32') and not write:
            return '(%s) %s->%s' % (ctype, name, path)
        return None
    if ctype == ftype:
        return '%s->%s' % (name, path)
    if ctype in INTS and ftype in INTS and SIZE.get(ctype) == SIZE[ftype]:
        # a store is the same width either way; a load keeps its signedness
        return '%s->%s' % (name, path) if write else '(%s) %s->%s' % (ctype, name, path)
    return None


def rewrite_uses(name, text):
    """Replace every field access through `name`; None if a use can't be."""
    n = re.escape(name)
    acc = [
        (r'\*\((\w+ \*+)\) \(\(?(?:\((?:u8|void) \*\) )?%s\)? \+ (0x[0-9A-Fa-f]+|\d+)\)' % n,
         lambda m: (m.group(1)[:-1], int(m.group(2), 0))),
        (r'\*\((\w+ \*+)\) (?:\((?:u8|void) \*\) )?%s\b(?!\s*\+)' % n,
         lambda m: (m.group(1)[:-1], 0)),
        (r'M2C_FIELD\(%s, (\w+ \*+), (0x[0-9A-Fa-f]+|\d+)\)' % n,
         lambda m: (m.group(1)[:-1], int(m.group(2), 0))),
        (r'\(\(u8 \*\) %s\)\[(0x[0-9A-Fa-f]+|\d+)\]' % n, lambda m: ('u8', int(m.group(1), 0))),
        (r'\b%s\[(0x[0-9A-Fa-f]+|\d+)\]' % n, lambda m: ('u8', int(m.group(1), 0))),
    ]
    failed = []

    def sub(pattern, get):
        def repl(m):
            ctype, off = get(m)
            after = text_now[m.end():]
            write = re.match(r'\s*([-+*/|&^]?=(?!=)|\+\+|--)', after) is not None
            r = field_access(name, ctype, off, write)
            if r is None:
                failed.append(m.group(0))
                return m.group(0)
            return r
        return re.sub(pattern, repl, text_now)

    text_now = text
    for pattern, get in acc:
        text_now = sub(pattern, get)

    # rec[0x72 + i] / rec[i + 0x71]: an element of a byte array field
    def element(m):
        off, var = (m.group(1), m.group(2)) if m.group(1) else (m.group(4), m.group(3))
        off = int(off, 0)
        for start, count, path in ARRAYS:
            if start <= off < start + count:
                k = off - start
                return '%s->%s[%s]' % (name, path, var if k == 0 else '%s + %d' % (var, k))
        failed.append(m.group(0))
        return m.group(0)
    text_now = re.sub(r'\b%s\[(?:(0x[0-9A-Fa-f]+) \+ (\w+)|(\w+) \+ (0x[0-9A-Fa-f]+))\]' % n,
                      element, text_now)

    # rec + 0x40: a field's address
    def address(m):
        off = int(m.group(1), 0)
        path = ADDRESSES.get(off) or (FIELDS[off][0] if off in FIELDS else None)
        if path is None:
            failed.append(m.group(0))
            return m.group(0)
        return '&%s->%s' % (name, path)
    text_now = re.sub(r'(?:\(u8 \*\) )?\b%s \+ (0x[0-9A-Fa-f]+)\b' % n, address, text_now)
    if failed:
        return None, failed
    # whatever is left must be the bare pointer: a field access, a call
    # argument, a comparison or an assignment, never arithmetic or indexing.
    # Comments and the name's own declaration/assignments don't count.
    code = re.sub(r'/\*.*?\*/', lambda c: re.sub(r'[^\n]', ' ', c.group(0)), text_now, flags=re.S)
    code = re.sub(r'(?:\b(?:u8|void) \*)?\b%s = [^;]+;' % n, lambda c: ' ' * len(c.group(0)), code)
    code = re.sub(r'\b(?:u8|void) \*%s;' % n, lambda c: ' ' * len(c.group(0)), code)
    for m in re.finditer(r'\b%s\b' % n, code):
        after = code[m.end():]
        before = code[:m.start()]
        # a macro may do raw arithmetic on its argument (REC_PRESET)
        if re.search(r'\b[A-Z][A-Z0-9_]*\(\s*$', before):
            failed.append('macro argument: ' + code[max(0, m.start() - 20):m.end() + 5])
            continue
        if re.match(r'\s*(->|[,)]|;|\s*[!=]=)', after):
            continue
        if re.search(r'(\(|,\s*|return\s+)$', before) and re.match(r'\s*[,);]', after):
            continue
        failed.append(code[max(0, m.start() - 20):m.end() + 20].replace('\n', ' '))
    if failed:
        return None, failed
    # `(u32) M2C_FIELD(rec, u32 *, 8)` became `(u32) (u32) rec->parts[1]`
    text_now = re.sub(r'\((\w+)\) \(\1\) ', r'(\1) ', text_now)
    text_now = re.sub(r'\((s32|u32)\) \((?:s32|u32)\) ', r'(\1) ', text_now)
    return text_now, []


def process_function(body):
    report = []
    decl = re.compile(r'^(\s*)(?:u8|void) \*(\w+) = ([^;]+);', re.M)
    assign = re.compile(r'^(\s*)(\w+) = ([^;]+);', re.M)
    for m in list(decl.finditer(body)) + list(assign.finditer(body)):
        name = m.group(2)
        parsed = parse_rec(m.group(3))
        if not parsed:
            continue
        # every assignment of this name in the function must be a record
        assigns = re.findall(r'\b%s = ([^;]+);' % re.escape(name), body)
        if any(parse_rec(a) is None for a in assigns):
            report.append('%s: also assigned something else' % name)
            continue
        new_body, failed = rewrite_uses(name, body)
        if new_body is None:
            report.append('%s: %s' % (name, '; '.join(failed[:3])))
            continue
        # now retype the declaration and the record assignments
        new_body = re.sub(r'\b(?:u8|void) \*%s\b' % re.escape(name), 'PlayerState *' + name, new_body)

        def fix_assign(a):
            p = parse_rec(a.group(1))
            return '%s = %s;' % (name, record_expr(p[0], p[1], new_body)) if p else a.group(0)
        new_body = re.sub(r'\b%s = ([^;]+);' % re.escape(name), fix_assign, new_body)
        body = new_body
        report.append('%s: retyped' % name)
    return body, report


def split_functions(text):
    """(start, end) of each top-level brace block."""
    spans = []
    depth = 0
    start = None
    i = 0
    while i < len(text):
        c = text[i]
        if text.startswith('/*', i):
            i = text.index('*/', i) + 2
            continue
        if text.startswith('//', i):
            i = text.index('\n', i)
            continue
        if c == '"' or c == "'":
            j = i + 1
            while text[j] != c:
                j += 2 if text[j] == '\\' else 1
            i = j + 1
            continue
        if c == '{':
            if depth == 0:
                start = i
            depth += 1
        elif c == '}':
            depth -= 1
            if depth == 0:
                spans.append((start, i + 1))
        i += 1
    return spans


for p in sys.argv[1:]:
    raw = open(p, 'rb').read().decode('latin-1')
    crlf = '\r\n' in raw
    s = raw.replace('\r\n', '\n')
    out = []
    last = 0
    for a, b in split_functions(s):
        if not re.search(r'\*\s*0xA0\)?\s*\+\s*0x14', s[a:b]):
            continue
        body, report = process_function(s[a:b])
        out.append(s[last:a] + body)
        last = b
        head = s[:a].rsplit('\n', 2)[-2] if '\n' in s[:a] else ''
        for r in report:
            print('%s: %s: %s' % (p, head.strip()[:60], r))
    s = ''.join(out) + s[last:]
    open(p, 'wb').write((s.replace('\n', '\r\n') if crlf else s).encode('latin-1'))
