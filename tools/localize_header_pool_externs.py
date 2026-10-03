"""Usage: python tools/localize_header_pool_externs.py <unit>   e.g. game/VsArena

Prepares a unit for tools/literalize_pool.py when its .sdata2 pool constants
are declared in a shared header (SharedConstants.h, or any header under
include/) instead of in the unit itself: every such declaration whose name
the unit uses and no other src file or header uses is moved into the unit as
a plain `extern`, so literalize_pool.py can turn it into a literal. Run
literalize_pool.py afterwards.
"""
import os, re, sys

unit = sys.argv[1]
path = 'src/%s.c' % unit
text = open(path, encoding='latin-1', newline='').read()
nl = '\r\n' if '\r\n' in text else '\n'
syms = set()
for line in open('config/GKREB2/symbols.txt', encoding='utf-8'):
    m = re.match(r'(\S+) = \.sdata2:0x', line)
    if m:
        syms.add(m.group(1))

decl_re = re.compile(r'^extern\s+(?:const\s+)?(f32|f64)\s+(\w+)\s*;[^\r\n]*\r?\n', re.M)


def norm(p):
    return p.replace(chr(92), '/')


def strip(t):
    return re.sub(r'/\*.*?\*/|//[^\n]*', '', t, flags=re.S)


hdrs = {}
for dp, _, fs in os.walk('include'):
    for f in fs:
        if f.endswith('.h'):
            p = norm(os.path.join(dp, f))
            hdrs[p] = open(p, encoding='latin-1', newline='').read()

others = {}
for dp, _, fs in os.walk('src'):
    for f in fs:
        p = norm(os.path.join(dp, f))
        if f.endswith(('.c', '.h')) and p != path:
            others[p] = strip(open(p, encoding='latin-1').read())
body = strip(text)
hdr_body = {p: strip(t) for p, t in hdrs.items()}
moved = []
for hp, ht in hdrs.items():
    for m in decl_re.finditer(ht):
        ty, name = m.group(1), m.group(2)
        pat = re.compile(r'\b%s\b' % name)
        if name not in syms or not pat.search(body):
            continue
        if any(pat.search(t) for t in others.values()):
            continue
        # another header may use it (e.g. in an inline) - leave those alone
        if any(p != hp and pat.search(t) for p, t in hdr_body.items()):
            continue
        if len(pat.findall(hdr_body[hp])) > 1:
            continue
        moved.append((hp, name, ty, m.group(0)))
for hp, name, ty, decl in moved:
    ht = open(hp, encoding='latin-1', newline='').read()
    open(hp, 'w', encoding='latin-1', newline='').write(ht.replace(decl, '', 1))
lines = text.split(nl)
last = max(i for i, l in enumerate(lines) if l.startswith('#include'))
ins = ['extern const %s %s;' % (ty, name) for _, name, ty, _ in moved]
lines[last + 1:last + 1] = [''] + ins
open(path, 'w', encoding='latin-1', newline='').write(nl.join(lines))
print('%s: moved %d declarations: %s' % (unit, len(moved), ', '.join(n for _, n, _, _ in moved)))
