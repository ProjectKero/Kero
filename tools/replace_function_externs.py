"""Replaces block- or file-scope `extern` function declarations in src/**/*.c
with an #include of the header that declares the function.

usage: python tools/replace_function_externs.py [--apply] [files...]

Default files: src/game (library code keeps the externs its original source had).

Without --apply it only reports. For every `extern <ret> Name(<params>);`
line it looks for exactly one header under include/ that declares Name as
a function. The line is removed and `#include "<header>"` is added after
the file's last #include (once). Externs with no header, or with several
candidate headers, are listed so a header can be made or chosen by hand.
A declaration whose text differs from the header's (ignoring whitespace
and parameter names is NOT attempted) is reported as a MISMATCH and left
alone: the canonical signature has to be settled first.
"""
import os
import re
import sys

APPLY = '--apply' in sys.argv
args = [a for a in sys.argv[1:] if a != '--apply']

EXTERN_FN = re.compile(r'^[ \t]*extern\s+([^;(]*?)\b(\w+)\s*\(([^;]*)\)\s*;[^\n]*\n', re.M)


def strip_comments(t):
    return re.sub(r'/\*.*?\*/|//[^\n]*', ' ', t, flags=re.S)


def norm_params(p):
    p = re.sub(r'\s+', ' ', p.strip())
    return re.sub(r'\s*([*,()\[\]])\s*', r'\1', p)


def param_types(p):
    """Parameter list with the trailing parameter names dropped."""
    p = norm_params(p)
    if p in ('', 'void'):
        return 'void'
    out = []
    depth = 0
    cur = ''
    for ch in p:
        if ch == ',' and depth == 0:
            out.append(cur)
            cur = ''
            continue
        depth += ch in '(['
        depth -= ch in ')]'
        cur += ch
    out.append(cur)
    types = []
    for a in out:
        a = a.strip()
        if a == '...' or '(' in a:
            types.append(a)
            continue
        m = re.match(r'^(.*?[\s*])(\w+)((?:\[[^\]]*\])*)$', a)
        if m and m.group(1).strip() not in ('', 'struct', 'unsigned', 'signed', 'const'):
            a = m.group(1).strip() + m.group(3)
        types.append(re.sub(r'\s+', ' ', a).replace(' *', '*'))
    return ','.join(types)


headers = {}
for dp, _, fs in os.walk('include'):
    for f in fs:
        if f.endswith('.h'):
            p = os.path.join(dp, f).replace(os.sep, '/')
            headers[p] = strip_comments(open(p, encoding='latin-1').read())


def find_decls(name):
    pat = re.compile(r'(?:^|[;}\n])\s*(?:extern\s+)?([\w\s\*]*?)\b%s\s*\(([^;{]*)\)\s*;' % re.escape(name))
    found = []
    for p, t in headers.items():
        for m in pat.finditer(t):
            if re.search(r'\b(typedef|return)\b', m.group(1)):
                continue
            found.append((p, m.group(1), m.group(2)))
    return found


def include_name(h):
    return h[len('include/'):]


files = args
if not files:
    files = []
    for dp, _, fs in os.walk('src/game'):
        for f in fs:
            if f.endswith('.c'):
                files.append(os.path.join(dp, f).replace(os.sep, '/'))

missing = {}
total = 0
for path in sorted(files):
    raw = open(path, encoding='latin-1', newline='').read()
    nl = '\r\n' if '\r\n' in raw else '\n'
    text = raw.replace('\r\n', '\n')
    incs = []
    removed = []
    for m in EXTERN_FN.finditer(text):
        ret, name, params = m.group(1), m.group(2), m.group(3)
        if '(*' in m.group(0):
            continue
        rest = strip_comments(text.replace(m.group(0), '', 1))
        if not re.search(r'\b%s\b' % re.escape(name), rest):
            removed.append(m.group(0))  # declared but never used
            continue
        called = re.search(r'\b%s\s*\(' % re.escape(name), rest)
        decls = find_decls(name)
        hs = sorted({d[0] for d in decls})
        if len(hs) != 1:
            missing.setdefault(name, []).append((path, m.group(0).strip(), hs))
            continue
        h, hret, hparams = decls[0]
        # a file that only takes the function's address (a data table)
        # can use the header's signature whatever its placeholder said
        if called and (norm_params(ret) != norm_params(hret.replace('extern', '')) or
                                           param_types(params) != param_types(hparams)):
            print('MISMATCH %s: %s  vs header %s: %s %s(%s)' % (path, m.group(0).strip(), h, hret.strip(), name, hparams.strip()))
            continue
        removed.append(m.group(0))
        if include_name(h) not in incs:
            incs.append(include_name(h))
    if not removed:
        continue
    total += len(removed)
    print('%s: %d externs -> %s' % (path, len(removed), ', '.join(incs)))
    if APPLY:
        for r in removed:
            text = text.replace(r, '', 1)
        lines = text.split('\n')
        have = set(l.strip() for l in lines if l.startswith('#include'))
        new = ['#include "%s"' % i for i in incs
               if '#include "%s"' % i not in have and '#include <%s>' % i not in have]
        idx = [i for i, l in enumerate(lines) if l.startswith('#include')]
        at = idx[-1] + 1 if idx else 0
        lines[at:at] = new
        text = '\n'.join(lines)
        open(path, 'w', encoding='latin-1', newline='').write(text.replace('\n', nl))

print('replaced' if APPLY else 'replaceable', total)
print('no single header for %d functions:' % len(missing))
for name, sites in sorted(missing.items()):
    for path, line, hs in sites:
        print('  %s  %s  %s' % (name, path, hs or 'NO HEADER'))
