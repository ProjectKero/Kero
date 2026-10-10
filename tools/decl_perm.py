#!/usr/bin/env python3
"""Try every declaration order of a function's leading locals; report mismatch counts.

Usage: python tools/decl_perm.py <Unit> <Func> [maxperms]
Only declarations without an initializer that names another local are moved.
"""
import itertools, re, subprocess, sys
unit, fn = sys.argv[1], sys.argv[2]
maxp = int(sys.argv[3]) if len(sys.argv) > 3 else 120
p = 'src/%s.c' % unit
s = open(p, newline='', encoding='latin-1').read()
nl = '\r\n' if '\r\n' in s else '\n'
m = re.search(r'\n[A-Za-z_][\w \*]*\b%s\s*\([^;{]*\)\s*\{\r?\n' % re.escape(fn), s)
i = m.end()
lines = s[i:].split(nl)
decl_re = re.compile(r'^    [A-Za-z_][\w ]*[ \*]+\**\w+(\[[^\]]*\])?( = [^;]*)?;$')
k = 0
while k < len(lines) and decl_re.match(lines[k]): k += 1
decls = lines[:k]
names = [re.search(r'(\w+)(\[[^\]]*\])?( = [^;]*)?;$', d).group(1) for d in decls]
# keep initializer-dependent declarations in relative order after what they use
def deps_ok(order):
    seen = set()
    for idx in order:
        init = re.search(r' = (.*);$', decls[idx])
        if init:
            for n in names:
                if n != names[idx] and re.search(r'\b%s\b' % n, init.group(1)) and names.index(n) not in seen:
                    return False
        seen.add(idx)
    return True
def score(txt):
    open(p, 'w', newline='', encoding='latin-1').write(txt)
    base = unit.split('/')[-1]
    subprocess.run(['ninja', 'build/GKREB2/src/%s.o' % unit], capture_output=True)
    t = subprocess.run(['python', 'tools/elfutil.py', 'diff', 'build/GKREB2/obj/%s.o' % unit, 'build/GKREB2/src/%s.o' % unit, fn], capture_output=True, text=True).stdout
    mm = re.search(r'(\d+) mismatches', t)
    ln = re.findall(r'length differs', t)
    return (int(mm.group(1)) if mm else 9999, bool(ln))
print('decls', names)
base = score(s)
print('base', base, flush=True)
best = (base, list(range(len(decls))))
n = 0
for perm in itertools.permutations(range(len(decls))):
    if list(perm) == list(range(len(decls))) or not deps_ok(perm): continue
    n += 1
    if n > maxp: break
    txt = s[:i] + nl.join([decls[j] for j in perm] + lines[k:])
    sc = score(txt)
    if sc < best[0]:
        best = (sc, list(perm)); print('better', sc, [names[j] for j in perm], flush=True)
open(p, 'w', newline='', encoding='latin-1').write(s)
print('best', best[0], [names[j] for j in best[1]])
