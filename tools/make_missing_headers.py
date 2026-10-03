"""Gives every named function that has no header declaration one, in the
header named after its defining file (include/<dir>/<File>.h, created when
missing), so call sites and data tables can #include it instead of
declaring a local extern.

usage: python tools/make_missing_headers.py NAME... [--apply]

The prototype is copied from the definition. Each type the prototype uses
gets an #include of the header that defines it (a typedef or a
`} Name;` struct close). The defining .c file gets an #include of the
header too. Without --apply it prints what it would write.
"""
import os
import re
import sys

APPLY = '--apply' in sys.argv
names = [a for a in sys.argv[1:] if a != '--apply']

BUILTIN = {'void', 'char', 'short', 'int', 'long', 'float', 'double', 'signed', 'unsigned', 'const',
           'volatile', 'struct', 'union', 'enum', 'static', 'inline', 'u8', 's8', 'u16', 's16', 'u32',
           's32', 'u64', 's64', 'f32', 'f64', 'BOOL', 'TRUE', 'FALSE', 'NULL', 'size_t'}


def read(p):
    return open(p, encoding='latin-1', newline='').read()


def strip_comments(t):
    return re.sub(r'/\*.*?\*/|//[^\n]*', ' ', t, flags=re.S)


headers = {}
for dp, _, fs in os.walk('include'):
    for f in fs:
        if f.endswith('.h'):
            p = os.path.join(dp, f).replace(os.sep, '/')
            headers[p] = strip_comments(read(p))

sources = []
for dp, _, fs in os.walk('src'):
    for f in fs:
        if f.endswith('.c'):
            sources.append(os.path.join(dp, f).replace(os.sep, '/'))


def type_header(tname):
    pats = [re.compile(r'typedef\b[^;]*\b%s\s*(?:\[[^\]]*\])*\s*;' % tname),
            re.compile(r'\}\s*%s\s*;' % tname),
            re.compile(r'typedef\b[^;]*\(\s*\*\s*%s\s*\)' % tname)]
    hits = [p for p, t in headers.items() if any(x.search(t) for x in pats)]
    hits.sort(key=lambda p: (not p.startswith('include/game/'), len(p)))
    return hits[0] if hits else None


def find_definition(name):
    pat = re.compile(r'^(?!static\b)([A-Za-z_][\w \t\*]*?\b%s\s*\(([^)]|\([^)]*\))*\))\s*\{' % re.escape(name), re.M)
    found = []
    for p in sources:
        t = read(p).replace('\r\n', '\n')
        for m in pat.finditer(t):
            found.append((p, re.sub(r'\s+', ' ', m.group(1)).strip()))
    return found


plans = {}
for name in names:
    defs = find_definition(name)
    if len(defs) != 1:
        print('SKIP %s: %d definitions %s' % (name, len(defs), [d[0] for d in defs]))
        continue
    src, proto = defs[0]
    rel = src[len('src/'):-2]
    hdr = 'include/%s.h' % rel
    plans.setdefault(hdr, {'src': src, 'protos': []})['protos'].append(proto + ';')

for hdr, plan in plans.items():
    exists = os.path.exists(hdr)
    text = read(hdr).replace('\r\n', '\n') if exists else None
    if exists:
        plan['protos'] = [p for p in plan['protos'] if p not in text]
        if not plan['protos']:
            continue
    types = set()
    for proto in plan['protos']:
        m = re.match(r'(.*?)\b\w+\s*\((.*)\);$', proto)
        parts = [m.group(1)]
        for param in m.group(2).split(','):
            toks = re.findall(r'\b[A-Za-z_]\w*\b', param)
            # the last identifier of a multi-token parameter is its name
            parts.append(' '.join(toks[:-1] if len(toks) > 1 else toks))
        for tok in re.findall(r'\b[A-Za-z_]\w*\b', ' '.join(parts)):
            types.add(tok)
    incs = []
    for t in sorted(types):
        if t in BUILTIN or re.search(r'\b%s\s*\(' % t, ' '.join(plan['protos'])):
            continue
        h = type_header(t)
        if h is None:
            continue
        if h == hdr:
            continue
        inc = '#include "%s"' % h[len('include/'):]
        if inc not in incs:
            incs.append(inc)
    # parameter names are identifiers too; only keep includes that define a type used
    if exists:
        lines = text.split('\n')
        end = max(i for i, l in enumerate(lines) if l.startswith('#endif'))
        new_incs = [i for i in incs if i not in text]
        if new_incs:
            last = max((i for i, l in enumerate(lines) if l.startswith('#include')), default=2)
            lines[last + 1:last + 1] = new_incs
            end += len(new_incs)
        lines[end:end] = plan['protos'] + ['']
        out = '\n'.join(lines)
    else:
        guard = '_' + re.sub(r'\W', '_', hdr[len('include/'):-2]).upper()
        out = '\n'.join(['#ifndef %s' % guard, '#define %s' % guard, '', '#include <dolphin/types.h>'] + incs +
                        [''] + plan['protos'] + ['', '#endif', ''])
    print('=== %s%s' % (hdr, '' if exists else ' (new)'))
    print(out if not exists else '\n'.join(plan['protos'] + incs))
    if APPLY:
        open(hdr, 'w', encoding='latin-1', newline='').write(out)
        src = plan['src']
        st = read(src)
        nl = '\r\n' if '\r\n' in st else '\n'
        inc = '#include "%s"' % hdr[len('include/'):]
        if inc not in st:
            ls = st.split(nl)
            idx = [i for i, l in enumerate(ls) if l.startswith('#include')]
            at = idx[-1] + 1 if idx else 0
            ls[at:at] = [inc]
            open(src, 'w', encoding='latin-1', newline='').write(nl.join(ls))
