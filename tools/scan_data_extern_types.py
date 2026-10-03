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
        if m:
            decl[m.group(2)].append(((' '.join(m.group(1).replace('*', ' * ').split()), m.group(3)), p.replace(os.sep, '/')))
multi = {n: v for n, v in decl.items() if len(set(t for t, _ in v)) > 1}
for n, v in sorted(multi.items()):
    print(n, [(t[0], t[1], p.split('/')[-1]) for t, p in v][:4])
print('%d names with disagreeing declarations' % len(multi))
