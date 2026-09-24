"""Usage: python tools/field_rename_map.py <old-git-rev> [--json out.json]

Pairs struct members between the SDK headers at <old-git-rev> (Kero's
pre-dolsdk2004 include/dolphin) and the current SDK headers (include/dolphin
plus src/dolphin/**/__*.h), for every struct/typedef present in both with the
same member count. Emits old->new member renames that are unambiguous: the old
name maps to one new name only, and the old name is not itself a member of any
current SDK struct (so rewriting `.old`/`->old` can't hit an unrelated struct).
Used by tools/hybrid_port.py to port Kero-era SDK code onto dolsdk2004 names.
"""
import glob, json, re, subprocess, sys

rev = sys.argv[1]


def strip(t):
    t = re.sub(r'/\*.*?\*/', ' ', t, flags=re.S)
    return re.sub(r'//[^\n]*', '', t)


def structs(text):
    out = {}
    text = strip(text)
    for m in re.finditer(r'(?:typedef\s+)?struct\s+(\w*)\s*\{', text):
        i, depth = m.end(), 1
        while depth and i < len(text):
            depth += {'{': 1, '}': -1}.get(text[i], 0)
            i += 1
        body = text[m.end():i - 1]
        tail = re.match(r'\s*(\w+)?\s*;', text[i:])
        names = [n for n in (m.group(1), tail.group(1) if tail else None) if n]
        # top-level members only (skip nested struct bodies)
        flat, d = '', 0
        for c in body:
            if c == '{':
                d += 1
            elif c == '}':
                d -= 1
            elif d == 0:
                flat += c
        members = []
        for decl in flat.split(';'):
            decl = decl.strip()
            if not decl:
                continue
            mm = re.search(r'(\w+)\s*(\[[^\]]*\])*\s*$', decl.split(':')[0])
            if mm and not re.search(r'\(\s*\*', decl):
                members.append(mm.group(1))
            elif re.search(r'\(\s*\*\s*(\w+)\s*\)', decl):
                members.append(re.search(r'\(\s*\*\s*(\w+)\s*\)', decl).group(1))
        for n in names:
            out[n.lstrip('_')] = members
    return out


old = {}
for f in subprocess.run(['git', 'ls-tree', '-r', '--name-only', rev, 'include/dolphin'], capture_output=True, text=True).stdout.split():
    old.update(structs(subprocess.run(['git', 'show', '%s:%s' % (rev, f)], capture_output=True, text=True, errors='replace').stdout))
new = {}
for f in glob.glob('include/dolphin/**/*.h', recursive=True) + glob.glob('src/dolphin/**/__*.h', recursive=True):
    new.update(structs(open(f, encoding='utf-8', errors='replace').read()))
all_new_members = {m for ms in new.values() for m in ms}
cand = {}
for name, om in old.items():
    nm = new.get(name)
    if not nm or len(nm) != len(om):
        continue
    for a, b in zip(om, nm):
        if a != b:
            cand.setdefault(a, set()).add(b)
out = {a: bs.pop() for a, bs in cand.items() if len(bs) == 1 and a not in all_new_members}
if '--json' in sys.argv:
    json.dump(out, open(sys.argv[sys.argv.index('--json') + 1], 'w'), indent=1, sort_keys=True)
for a, b in sorted(out.items()):
    print('%s -> %s' % (a, b))
print('%d renames' % len(out), file=sys.stderr)
