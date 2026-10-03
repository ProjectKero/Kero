"""Usage: python tools/rename_symbols.py OLD=NEW [OLD=NEW ...] [@pairs.txt]

Renames symbols in config/GKREB2/symbols.txt, config.yml's force_active list,
config/GKREB2/actor_opcode_table.txt (regenerating include/game/ActorEventOpcode.h when it changes) and every
whole-word use in src/ and include/ (skipping #include lines and the
imported MusyX tree src/musyx, include/musyx, which already uses the real
names). Delete build/GKREB2/config.json afterwards so dtk re-splits with
the new names.
"""
import os, re, subprocess, sys

args = []
for a in sys.argv[1:]:
    # @FILE reads whitespace-separated OLD=NEW pairs (too many for a command line)
    args += open(a[1:]).read().split() if a.startswith('@') else [a]
ren = dict(a.split('=', 1) for a in args)
if not ren:
    sys.exit(__doc__)
pat = re.compile(r'\b(%s)\b' % '|'.join(map(re.escape, ren)))

p = 'config/GKREB2/symbols.txt'
s = open(p, encoding='utf-8', newline='').read()
t = re.sub(r'^(%s) = ' % '|'.join(map(re.escape, ren)), lambda m: ren[m.group(1)] + ' = ', s, flags=re.M)
missing = [k for k in ren if not re.search(r'^%s = ' % re.escape(k), s, re.M)]
existing = set(re.findall(r'^(\S+) = ', s, re.M))
clash = [n for o, n in ren.items() if n in existing and n not in ren]
if clash:
    sys.exit('already in symbols.txt, would create duplicates: ' + ', '.join(clash))
if missing:
    print('not in symbols.txt:', ', '.join(missing))
open(p, 'w', encoding='utf-8', newline='').write(t)

for top in ('src', 'include'):
    for root, _, files in os.walk(top):
        for f in files:
            q = os.path.join(root, f).replace(os.sep, '/')
            if not f.endswith(('.c', '.h')) or q.startswith(('src/musyx/', 'include/musyx/')):
                continue
            s = open(q, encoding='latin-1', newline='').read()
            t = '\n'.join(l if l.lstrip().startswith('#include') else pat.sub(lambda m: ren[m.group(1)], l)
                          for l in s.split('\n'))
            if t != s:
                open(q, 'w', encoding='latin-1', newline='').write(t)
                print('updated', q)

# force_active keeps unreferenced data alive by name; a stale entry silently
# lets mwld dead-strip it.
p = 'config/GKREB2/config.yml'
s = open(p, encoding='utf-8', newline='').read()
t = re.sub(r'^(  - )(%s)$' % '|'.join(map(re.escape, ren)), lambda m: m.group(1) + ren[m.group(2)], s, flags=re.M)
if t != s:
    open(p, 'w', encoding='utf-8', newline='').write(t)
    print('updated', p)

p = 'config/GKREB2/actor_opcode_table.txt'
s = open(p, encoding='utf-8', newline='').read()
t = pat.sub(lambda m: ren[m.group(1)], s)
if t != s:
    open(p, 'w', encoding='utf-8', newline='').write(t)
    print('updated', p)
    subprocess.run([sys.executable, 'tools/gen_actor_opcode_enum.py'], check=True)
