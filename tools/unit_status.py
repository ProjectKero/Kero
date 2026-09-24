"""Usage: python tools/unit_status.py <unit-prefix-or-unit>... [--build]
   e.g. python tools/unit_status.py dolphin/gx dolphin/os/OSAlarm --build

For every unit whose path starts with a given prefix (units taken from
configure.py's Object entries), rawdiffs each retail function of
build/GKREB2/obj/<unit>.o against build/GKREB2/src/<unit>.o and prints one
line: identical/total, how many differ only by relocation names (fixable by
data ownership + tools/adopt_unit_symbols.py), and which have real diffs.
--build first builds the src objects (ninja -k 0).
"""
import re, subprocess, sys

sys.path.insert(0, 'tools')
from elfutil import raw_bytes_match, list_symbols  # noqa: E402

args = [a for a in sys.argv[1:] if not a.startswith('--')]
cfg = open('configure.py', encoding='utf-8').read()
units = [(st, u[:-2]) for st, u in re.findall(r'Object\((\w+), "([^"]+\.c)"', cfg)
         if any(u.startswith(a) for a in args)]
if '--build' in sys.argv:
    subprocess.run(['ninja', '-k', '0'] + ['build/GKREB2/src/%s.o' % u for _, u in units], capture_output=True)
for st, u in units:
    o, b = 'build/GKREB2/obj/%s.o' % u, 'build/GKREB2/src/%s.o' % u
    try:
        funcs = [s[0] for s in list_symbols(o) if s[3] & 0xF == 2 and s[2]]
    except FileNotFoundError:
        print('%-11s %-45s no retail object' % (st, u)); continue
    ok_n = naming = 0
    real = []
    for f in funcs:
        try:
            ok, d = raw_bytes_match(o, b, f)
        except Exception as e:
            ok, d = False, ['missing: %s' % e]
        if ok:
            ok_n += 1
        elif all('relocation differs' in str(x) for x in d):
            naming += 1
        else:
            real.append(f)
    print('%-11s %-45s %3d/%-3d identical %3d naming-only  real: %s' % (st, u, ok_n, len(funcs), naming, ' '.join(real)))
