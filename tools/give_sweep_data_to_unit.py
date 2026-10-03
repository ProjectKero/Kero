#!/usr/bin/env python3
"""Hands a .data range of a src/game/sweep_data/ file to the code unit that
owns it.

    python tools/give_sweep_data_to_unit.py <unit> <start> <end> [--section .rodata] [--drop] [--apply]
    e.g. python tools/give_sweep_data_to_unit.py game/TickActorCode06 0x80167DC8 0x80167E20

Retail links a unit's .data in its link-order slot, so the jump tables (and
other data) of a code unit that owns no .data range sit inside a sweep_data
catch-all. This cuts the catch-all at `start` and `end`: the definitions
before `start` stay in the file, the ones from `end` on move to a new
sweep_data_<end>.c (same preamble, same configure.py flags), and the range
goes to `unit` in splits.txt. The definitions in between are dropped: the
unit compiles them itself. For now they must be jump tables (MWCC emits a
switch's table with its function) or dtk's zero `gap_` padding.

`start` must be 8-aligned (MWCC 8-aligns a file's .data) and `end` must be
where the next object starts. Run `ninja` afterwards: dtk rejects a range
that breaks link order, and tools/dol_first_diff.py confirms the DOL.
"""
import os
import re
import struct
import sys

APPLY = '--apply' in sys.argv
SEC = '.data'
argv = sys.argv[1:]
if '--section' in argv:
    i = argv.index('--section')
    SEC = argv[i + 1]
    del argv[i:i + 2]
DROP = '--drop' in argv
args = [a for a in argv if a not in ('--apply', '--drop')]
SECRE = re.escape(SEC)
BSS = SEC in ('.bss', '.sbss')  # zero storage: declarations, nothing to read from the DOL
PAD = ' ' * (12 - len(SEC))  # splits.txt aligns the start: column
unit, start, end = args[0], int(args[1], 0), int(args[2], 0)
SPLITS = 'config/GKREB2/splits.txt'


def die(msg):
    print('error: ' + msg)
    sys.exit(1)


def read(p):
    return open(p, encoding='utf-8' if p.endswith(('.txt', '.py')) else 'latin-1', newline='').read()


def write(p, s):
    if APPLY:
        open(p, 'w', encoding='utf-8' if p.endswith(('.txt', '.py')) else 'latin-1', newline='').write(s)


size_of = {}
for line in open('config/GKREB2/symbols.txt', encoding='utf-8'):
    m = re.match(r'(\S+) = \.\w+:0x[0-9A-Fa-f]+; // .*?size:0x([0-9A-Fa-f]+)', line)
    if m:
        size_of[m.group(1)] = int(m.group(2), 16)


def dol_bytes(addr, size, dol='orig/GKREB2/sys/main.dol'):
    d = open(dol, 'rb').read()
    offs = struct.unpack('>18I', d[:72])
    addrs = struct.unpack('>18I', d[72:144])
    sizes = struct.unpack('>18I', d[144:216])
    for i in range(18):
        if addrs[i] <= addr < addrs[i] + sizes[i]:
            return d[offs[i] + addr - addrs[i]:offs[i] + addr - addrs[i] + size]
    die('0x%08X is not in the DOL' % addr)


def f32lit(word):
    b = struct.pack('>I', word)
    v = struct.unpack('>f', b)[0]
    if v == 0:
        return '-0.0f' if word & 0x80000000 else '0.0f'
    for p in range(1, 10):
        s = '%.*g' % (p, v)
        if struct.pack('>f', float(s)) == b:
            break
    return (s if ('.' in s or 'e' in s) else s + '.0') + 'f'


# element type -> (size, struct format, how one element is written)
ELEMENTS = {
    'TexturedRect': (16, '>8h', lambda v: '{ %s }' % ', '.join(str(x) for x in v)),
    'Vec': (12, '>3I', lambda v: '{ %s }' % ', '.join(f32lit(x) for x in v)),
    'f32': (4, '>I', lambda v: f32lit(v[0])),
    's32': (4, '>i', lambda v: str(v[0])),
    'u32': (4, '>I', lambda v: '0x%08X' % v[0]),
    's16': (2, '>h', lambda v: str(v[0])),
    'u16': (2, '>H', lambda v: '0x%04X' % v[0]),
    's8': (1, '>b', lambda v: str(v[0])),
    'u8': (1, '>B', lambda v: '0x%02X' % v[0]),
}


SCALARS = ('f32', 's32', 'u32', 's16', 'u16', 's8', 'u8')


def struct_element(typename, texts):
    """An ELEMENTS entry for a typedef'd struct whose fields are all plain
    scalars (`u16 x, y;`, `s16 v[4];`), or None."""
    for t in texts:
        m = re.search(r'typedef struct\s*\w*\s*\{([^{}]*)\}\s*%s\s*;' % re.escape(typename), t)
        if not m:
            continue
        body = re.sub(r'/\*.*?\*/|//[^\n]*', '', m.group(1), flags=re.S)
        fields = []
        for decl in body.split(';'):
            decl = decl.strip()
            if not decl:
                continue
            f = re.fullmatch(r'(\w+)\s+(.+)', decl)
            if not f or f.group(1) not in SCALARS:
                return None
            for d in f.group(2).split(','):
                a = re.fullmatch(r'\s*\w+\s*(?:\[(\w+)\])?\s*', d)
                if not a:
                    return None
                n = int(a.group(1), 0) if a.group(1) else 1
                fields += [f.group(1)] * n
        size = sum(ELEMENTS[x][0] for x in fields)
        fmt = '>' + ''.join(ELEMENTS[x][1][1:] for x in fields)
        writers = [ELEMENTS[x][2] for x in fields]
        return (size, fmt, lambda v, w=writers: '{ %s }' % ', '.join(wr((x,)) for wr, x in zip(w, v)))
    return None


def declared_type(name, unit_text):
    """(element type, is_array) from the unit's or a header's extern, when the
    element type is one typed_definition can write."""
    texts = [unit_text]
    for dp, _, fs in os.walk('include'):
        for f in fs:
            if f.endswith('.h') and os.path.isfile(os.path.join(dp, f)):
                texts.append(open(os.path.join(dp, f), encoding='latin-1').read())
    for t in texts:
        m = re.search(r'^extern\s+(?:const\s+)?(\w+)\s+%s\s*(\[[^\]]*\])?\s*;' % re.escape(name), t, re.M)
        if not m:
            continue
        if m.group(1) not in ELEMENTS:
            e = struct_element(m.group(1), texts)
            if not e:
                continue
            ELEMENTS[m.group(1)] = e
        return m.group(1), bool(m.group(2))
    return None


def typed_definition(name, etype, is_array, addr):
    size, fmt, write = ELEMENTS[etype]
    total = size_of.get(name, size)
    count = total // size
    raw = dol_bytes(addr, count * size)
    items = [write(struct.unpack(fmt, raw[i * size:(i + 1) * size])) for i in range(count)]
    if not is_array and count == 1:
        return '%s %s = %s;' % (etype, name, items[0])
    per = 1 if size >= 12 else (4 if size == 4 else 8)
    rows = ['    ' + ', '.join(items[i:i + per]) + ',' for i in range(0, count, per)]
    return '%s %s[%d] = {\n%s\n};' % (etype, name, count, '\n'.join(rows))


addr_of = {}
for line in open('config/GKREB2/symbols.txt', encoding='utf-8'):
    m = re.match(r'(\S+) = %s:0x([0-9A-Fa-f]+);' % SECRE, line)
    if m:
        addr_of[m.group(1)] = int(m.group(2), 16)

if start % 8:
    die('start 0x%08X is not 8-aligned' % start)

# the sweep_data file holding the range
splits_raw = read(SPLITS)
nl = '\r\n' if '\r\n' in splits_raw else '\n'
splits = splits_raw.replace('\r\n', '\n')
src = None
# any data-only file: a sweep_data catch-all or a named retail data dump
for m in re.finditer(r'^(game/([\w/]+)\.c):\n\t%s\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)\n(?=\n)' % SECRE, splits, re.M):
    a, b = int(m.group(3), 16), int(m.group(4), 16)
    if a <= start < b:
        src, src_block, src_lo, src_hi = m.group(1), m.group(0), a, b
        break
if src is None:
    die('no data-only %s range holds 0x%08X' % (SEC, start))
if end > src_hi:
    die('range ends past %s (0x%08X)' % (src, src_hi))
# A unit that already owns the section can take a range ending exactly
# where its own begins: its explicit definitions are emitted before the
# compiler's jump tables, so its range grows downward.
own = re.search(r'^%s:\n(?:\t[^\n]*\n)*?\t%s\s+start:0x([0-9A-F]+) end:0x[0-9A-F]+\n' % (
    re.escape(unit + '.c'), SECRE), splits, re.M)
if own and int(own.group(1), 16) != end:
    die('%s already owns a %s range that does not start at 0x%08X' % (unit, SEC, end))

# parse the catch-all into preamble + definitions
path = 'src/' + src
raw = read(path)
fnl = '\r\n' if '\r\n' in raw else '\n'
text = raw.replace('\r\n', '\n')
if re.search(r'^\w[^;\n]*\)\s*\{', text, re.M):
    die('%s defines functions; it is not a data-only file' % path)
pragma = '#pragma force_active on\n'
pre_end = text.index(pragma) + len(pragma) if pragma in text else 0
preamble, body = text[:pre_end], text[pre_end:]
lines = body.split('\n')
defs = []  # (first_line, last_line, name)
decls = []  # includes and declarations after the pragma: shared by both files
i = 0
pending = None  # first line of a comment block / blank run preceding a definition
while i < len(lines):
    l = lines[i]
    if not l.strip():
        pending = None
        i += 1
        continue
    if l.startswith('#') or (l.startswith('extern') and l.rstrip().endswith(';')):
        decls.append(l)
        pending = None
        i += 1
        continue
    if l.startswith(('/*', ' *', '//')):
        if pending is None:
            pending = i
        if l.startswith('/*') and '*/' not in l:
            while '*/' not in lines[i]:
                i += 1
        i += 1
        continue
    first = pending if pending is not None else i
    depth = 0
    j = i
    while True:
        depth += lines[j].count('{') - lines[j].count('}')
        if depth == 0 and re.sub(r'\s*/\*.*\*/\s*$|\s*//.*$', '', lines[j]).rstrip().endswith(';'):
            break
        j += 1
    chunk = '\n'.join(lines[i:j + 1])
    m = re.search(r'(\w+)\s*(?:\[[^\]]*\])*\s*=', chunk)
    if not m and BSS:  # zero-initialized storage: `T name[N];`
        m = re.search(r'(\w+)\s*(?:\[[^\]]*\])*\s*;', chunk)
    if not m:
        die('cannot name the definition at line %d of %s' % (i + 1, path))
    defs.append((first, j, m.group(1)))
    pending = None
    i = j + 1

head, mid, tail = [], [], []
for d in defs:
    a = addr_of.get(d[2])
    # dtk's padding objects and string-padding labels carry their address
    g = re.match(r'(?:gap_\d+_|lbl_)([0-9A-F]{8})(?:_data)?$', d[2])
    if a is None and g:
        a = int(g.group(1), 16)  # dtk's padding objects carry their address in the name
    if a is None:
        die('%s has no %s address in symbols.txt' % (d[2], SEC))
    (head if a < start else mid if a < end else tail).append((a, d))
# jump tables and dtk's gap padding are dropped (the unit's compile emits
# them); any other definition moves into the unit's source
moved = [(a, d) for a, d in mid if not (d[2].startswith('jumptable_') or d[2].startswith('gap_'))]
if DROP:  # the unit writes these itself (e.g. as string literals)
    moved = []
if BSS:
    # unreferenced lbl_ storage is the unit's own alignment padding, which
    # its compile reproduces
    pads = {d[2] for a, d in moved if d[2].startswith('lbl_')}
    for dp, _, fs in os.walk('src'):
        for f in fs:
            q = os.path.join(dp, f).replace(os.sep, '/')
            if f.endswith('.c') and q != path:
                t = open(q, encoding='latin-1').read()
                pads -= {n for n in pads if re.search(r'\b%s\b' % n, t)}
    moved = [(a, d) for a, d in moved if d[2] not in pads]
if moved:
    upath = 'src/%s.c' % unit
    uraw = read(upath)
    unl = '\r\n' if '\r\n' in uraw else '\n'
    utext = uraw.replace('\r\n', '\n')
    # a unit that already defines the object (typed) keeps its own definition
    moved = [(a, d) for a, d in moved
             # a definition starts in column 0; an indented `x[3] = ...` is code
             if not re.search(r'^(?!extern\b)\w[^\n;(]*\b%s\s*(?:\[[^\]]*\])*\s*=' % re.escape(d[2]), utext, re.M)]
    typed = {}
    for a, d in moved:
        t = None if BSS else declared_type(d[2], utext)
        # a definition naming other symbols holds addresses (function or
        # data pointers): rewriting it from the bytes would drop them
        words = set(re.findall(r'\b[A-Za-z_]\w*\b', '\n'.join(lines[d[0]:d[1] + 1])))
        if words - {d[2], 'void', 'const', 'static', 'struct', 'u8', 's8', 'u16', 's16', 'u32', 's32', 'f32'} - set(ELEMENTS):
            t = None
        if t:
            typed[d[2]] = typed_definition(d[2], t[0], t[1], a)
    for a, d in moved:
        # the declaration, plus a trailing comment that wraps onto more lines
        utext = re.sub(r'^extern [^;\n]*\b%s\b[^;\n]*;(?:[ \t]*/\*.*?\*/)?[^\n]*\n' % re.escape(d[2]), '', utext,
                       flags=re.M | re.S)
        # an anonymous-struct declaration: extern struct { ... } name[N];
        utext = re.sub(r'^extern struct\s*\{[^{}]*\}\s*%s\b[^;\n]*;[^\n]*\n' % re.escape(d[2]), '', utext, flags=re.M)
    # before the first function (and its doc comment): MWCC emits data
    # defined ahead of the code first, as retail laid it out
    fm = re.search(r'^\w[^;\n]*\)\s*\{', utext, re.M)
    if not fm:
        die('%s has no function to put the data before' % upath)
    at = fm.start()
    starts = [m.start() for m in re.finditer(r'^/\*', utext[:at], re.M)]
    doc = starts[-1] if starts else -1
    if doc != -1 and '*/' in utext[doc:at] and not utext[utext.index('*/', doc) + 2:at].strip():
        at = doc
    block = '\n\n'.join(typed.get(n) or '\n'.join(lines[f:l + 1]) for a, (f, l, n) in moved) + '\n\n'
    # the moved definitions may name objects the catch-all only declared
    # (extern char kFoo[];) - bring those declarations along
    used = set(re.findall(r'\b[A-Za-z_]\w*\b', block))
    need = []
    for d in decls:
        dm = re.match(r'extern\s[^;(]*?\b(\w+)\s*(?:\[[^\]]*\])*\s*;', d)
        if dm and dm.group(1) in used and d not in utext and not re.search(r'\b%s\b' % dm.group(1), utext):
            need.append(d)
    if need:
        block = '\n'.join(need) + '\n\n' + block
    utext = utext[:at] + block + utext[at:]
    print('moves %s into %s' % (', '.join(d[2] for a, d in moved), upath))
    write(upath, utext.replace('\n', unl))
if tail and min(a for a, d in tail) != end:
    die('end 0x%08X is not where the next object starts (0x%08X)' % (end, min(a for a, d in tail)))
print('%s: keeps %d definitions, gives %s %s, new tail %d definitions' % (
    src, len(head), unit, ', '.join(d[2] for a, d in mid), len(tail)))


def assemble(items):
    out = ['\n'.join(decls)] if decls else []
    for a, (f, l, n) in items:
        out.append('\n'.join(lines[f:l + 1]))
    return preamble + '\n' + '\n\n'.join(out) + '\n'


tail_name = 'sweep_data_%08X' % end
tail_src = 'game/sweep_data/%s.c' % tail_name
if head:
    write(path, assemble(head).replace('\n', fnl))
else:
    if APPLY:
        os.remove(path)
if tail:
    write('src/' + tail_src, assemble(tail).replace('\n', fnl))

# splits.txt
new_block = ''
if head:
    new_block += '%s:\n\t%s%sstart:0x%08X end:0x%08X\n\n' % (src, SEC, PAD, src_lo, start)
if tail:
    new_block += '%s:\n\t%s%sstart:0x%08X end:0x%08X\n\n' % (tail_src, SEC, PAD, end, src_hi)
splits = splits.replace(src_block + '\n', new_block, 1)
m = re.search(r'^%s:\n((?:\t[^\n]*\n)+)' % re.escape(unit + '.c'), splits, re.M)
if not m:
    die('%s has no splits.txt entry' % unit)
if own:
    splits = re.sub(r'(?<=^%s:\n)((?:\t[^\n]*\n)*?\t%s\s+start:0x)%08X' % (re.escape(unit + '.c'), SECRE, end),
                    lambda x: x.group(1) + '%08X' % start, splits, count=1, flags=re.M)
else:
    splits = splits[:m.end()] + '\t%s%sstart:0x%08X end:0x%08X\n' % (SEC, PAD, start, end) + splits[m.end():]
write(SPLITS, splits.replace('\n', nl))

# configure.py
cfg = read('configure.py')
m = re.search(r'^([ \t]*)Object\((\w+), "%s"(.*)\),[^\n]*\n' % re.escape(src), cfg, re.M)
if not m:
    die('%s has no configure.py Object' % src)
repl = ''
if head:
    repl += m.group(0)
if tail:
    repl += '%sObject(%s, "%s"%s),\n' % (m.group(1), m.group(2), tail_src, m.group(3))
cfg = cfg[:m.start()] + repl + cfg[m.end():]
write('configure.py', cfg)
print('applied' if APPLY else 'dry run (pass --apply)')
