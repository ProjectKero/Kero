"""List data (non-function) extern declarations whose type disagrees between
declaration sites in src/ and include/.

python tools/scan_data_extern_types.py

tools/scan_scattered_externs.py covers function externs; this covers
`extern T name[N];` data declarations, e.g. one file saying `u8 x[0x10]`
while another says `LevelTickState x`. Each name prints with up to four of
its (type, array suffix, file) sites. The fix is one declaration in the
owning header, with the type the definition uses."""
import collections
import glob
import os
import re

decl = collections.defaultdict(list)
for p in glob.glob('src/**/*.c', recursive=True) + glob.glob('include/**/*.h', recursive=True):
    if not os.path.isfile(p):
        continue
    try:
        lines = open(p, encoding='latin-1').readlines()
    except OSError:
        continue
    for l in lines:
        m = re.match(r'extern\s+(?!.*\()([^;]*?)\b(\w+)\s*((?:\[[^\]]*\])*)\s*;', l)
        if not m and p.endswith('.c') and p.replace(os.sep, '/').startswith('src/game/'):
            # a file-scope definition: `T name[N];` or `T name[N] = ...`
            m = re.match(r'(?!static\b|extern\b|typedef\b|return\b)([A-Za-z_][\w\s\*]*?)\b(\w+)\s*((?:\[[^\]]*\])*)\s*(?:=|;)', l)
            if m and ('(' in l.split('=')[0] or m.group(1).strip() in ('', 'else', 'case', 'goto')):
                m = None
        if m:
            decl[m.group(2)].append(((' '.join(m.group(1).replace('*', ' * ').replace('const', '').split()),
                                      m.group(3)), p.replace(os.sep, '/')))


def dims(suffix):
    out = []
    for d in re.findall(r'\[([^\]]*)\]', suffix):
        try:
            out.append(int(d, 0) if d else None)
        except ValueError:
            out.append(d)
    return out


def same(a, b):
    # `T x[]` declares the `T x[N]` definition; only the element type and
    # any explicit sizes have to agree (0x27 and 39 are the same size)
    if a[0] != b[0]:
        return False
    da, db = dims(a[1]), dims(b[1])
    return len(da) == len(db) and all(x is None or y is None or x == y for x, y in zip(da, db))


multi = {}
for n, v in decl.items():
    if len(v) > 1 and any(not same(v[0][0], t) for t, _ in v[1:]):
        multi[n] = v
for n, v in sorted(multi.items()):
    print(n, [(t[0], t[1], p.split('/')[-1]) for t, p in v][:4])
print('%d names with disagreeing declarations' % len(multi))
