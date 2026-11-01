#!/usr/bin/env python3
"""Find functions whose `void *` parameter is only ever passed one pointer type.

Every `void *` parameter of a prototype in include/game/*.h is rewritten, in a
scratch copy of the header, to a pointer to its own empty struct. Compiling
each unit in src/game with the scratch headers first on the include path then
makes the compiler reject every call that passes something else, and the
error text names the type that was passed: "illegal implicit conversion from
'struct Actor *' to 'struct Pr12_ *'". The types seen per parameter are
collected, and a parameter whose callers all agree is a candidate for that
type.

    python tools/scan_void_params.py [-j 6] [--out build/void_params.json]
    python tools/scan_void_params.py --report build/void_params.json

Nothing in the tree is modified. Review the report: a parameter that is
`void *` because it is a dispatch-table slot, or because callers pass
different types through a cast, is not a candidate; one that every caller
casts the same way, or passes a bare `T *`, usually is.
"""
import argparse
import glob
import json
import os
import re
import shlex
import subprocess
import sys
import tempfile
from collections import defaultdict
from multiprocessing import Pool

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

DECL = re.compile(r'^(?P<head>(?:extern\s+)?[A-Za-z_][\w \*]*?\b)(?P<name>[A-Za-z_]\w*)\s*\((?P<params>[^;{)]*(?:\([^)]*\)[^;{)]*)*)\)\s*;', re.M)
VOIDP = re.compile(r'^(?P<const>const\s+)?void\s*\*\s*(?P<name>\w*)$')
ERR_LINE = re.compile(r"^#\s+(\d+):", re.M)
CONV = re.compile(r"illegal implicit conversion from\s+'([^']*)'\s+to\s+'struct Pr(\d+)_\s*\*'", re.S)


def split_params(text):
    out, depth, cur = [], 0, ''
    for c in text:
        if c == '(':
            depth += 1
        elif c == ')':
            depth -= 1
        if c == ',' and depth == 0:
            out.append(cur)
            cur = ''
        else:
            cur += c
    out.append(cur)
    return out


def patch_headers(tmp):
    """Writes the patched headers; returns {probe id: (function, index, header)}."""
    probes = {}
    n = 0
    for path in sorted(glob.glob(os.path.join(ROOT, 'include/game/*.h'))):
        text = open(path, encoding='latin-1', newline='').read()
        edits = []
        for m in DECL.finditer(text):
            if m.group('head').strip().startswith(('typedef', 'return')):
                continue
            ps = split_params(m.group('params'))
            new = []
            changed = False
            for i, p in enumerate(ps):
                q = VOIDP.match(p.strip())
                if q and not q.group('const'):
                    n += 1
                    probes[n] = (m.group('name'), i, os.path.basename(path))
                    new.append(' struct Pr%d_ *%s' % (n, q.group('name')))
                    changed = True
                else:
                    new.append(p)
            if changed:
                edits.append((m.start('params'), m.end('params'), ','.join(new)))
        if not edits:
            continue
        for a, b, rep in reversed(edits):
            text = text[:a] + rep + text[b:]
        fwd = ''.join('struct Pr%d_;\n' % k for k, v in probes.items() if v[2] == os.path.basename(path))
        # after the include guard's #define so the forward declarations see no redefinition
        m = re.search(r'#define\s+\w+\s*\n', text)
        cut = m.end() if m else 0
        text = text[:cut] + fwd + text[cut:]
        os.makedirs(os.path.join(tmp, 'game'), exist_ok=True)
        with open(os.path.join(tmp, 'game', os.path.basename(path)), 'w', encoding='latin-1', newline='') as f:
            f.write(text)
    return probes


def compile_cmd(rel):
    obj = 'build/GKREB2/' + rel[:-2] + '.o'
    out = subprocess.run(['ninja', '-t', 'commands', obj], cwd=ROOT, capture_output=True, text=True).stdout
    line = out.strip().splitlines()[-1].split(' && ')[0]
    args = [a for a in shlex.split(line.replace('\\', '/')) if a != '-MMD']
    args[0] = os.path.join(ROOT, args[0])
    return args


def scan_unit(job):
    rel, tmp = job
    try:
        args = compile_cmd(rel)
    except Exception as e:
        return rel, [], 'no compile command: %s' % e
    i = args.index('-maxerrors')
    args[i + 1] = '0'
    j = args.index('-i')
    args[j:j] = ['-i', tmp]
    args[args.index(rel)] = rel
    args[args.index('-o') + 1] = tmp
    r = subprocess.run(args, cwd=ROOT, capture_output=True, text=True)
    text = r.stdout + r.stderr
    found = []
    for block in text.split('### ')[1:]:
        m = CONV.search(block.replace('\n#', ' '))
        if not m:
            continue
        ty = ' '.join(m.group(1).split())
        if ty in ('struct  *', 'struct *'):
            src = re.search(r'#\s+(\d+):\s*(.*)', block)
            ty = 'anon-struct* @ %s:%s' % (rel, src.group(1) if src else '?')
        found.append((int(m.group(2)), ty))
    return rel, found, ''


def report(path):
    data = json.load(open(path))
    rows = []
    for key, v in data.items():
        types = v['types']
        if not types:
            continue
        rows.append((len(types), -sum(types.values()), key, types))
    rows.sort()
    for n, tot, key, types in rows:
        print('%s: %s' % (key, ', '.join('%s x%d' % t for t in sorted(types.items(), key=lambda t: -t[1]))))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('-j', type=int, default=6)
    ap.add_argument('--out', default='build/void_params.json')
    ap.add_argument('--report')
    a = ap.parse_args()
    if a.report:
        report(a.report)
        return
    units = sorted(os.path.relpath(f, ROOT).replace(os.sep, '/') for f in glob.glob(os.path.join(ROOT, 'src/game/*.c')))
    with tempfile.TemporaryDirectory() as tmp:
        probes = patch_headers(tmp)
        sys.stderr.write('%d void * parameters probed\n' % len(probes))
        results = defaultdict(lambda: {'types': defaultdict(int)})
        for k, (fn, idx, hdr) in probes.items():
            results['%s#%d (%s)' % (fn, idx, hdr)]
        with Pool(a.j) as p:
            for rel, found, err in p.imap_unordered(scan_unit, [(u, tmp) for u in units]):
                if err:
                    sys.stderr.write('%s: %s\n' % (rel, err))
                for pid, ty in found:
                    fn, idx, hdr = probes[pid]
                    results['%s#%d (%s)' % (fn, idx, hdr)]['types'][ty] += 1
    out = {k: {'types': dict(v['types'])} for k, v in results.items()}
    with open(os.path.join(ROOT, a.out), 'w') as f:
        json.dump(out, f, indent=1, sort_keys=True)
    report(os.path.join(ROOT, a.out))


if __name__ == '__main__':
    main()
