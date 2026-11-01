#!/usr/bin/env python3
"""Find functions whose `void *` return value is only ever used as one pointer type.

Every prototype in include/game/*.h that returns `void *` is rewritten, in a
scratch copy of the header, to return a pointer to its own empty struct.
Compiling each unit in src/game with the scratch headers first on the include
path makes the compiler reject every place the result is stored or passed
as something else, and the error text names that type:
"illegal implicit conversion from 'struct Ret12_ *' to 'struct Actor *'".
Explicit casts of the result are collected by text, since a cast hides the
conversion from the compiler.

    python tools/scan_void_returns.py [-j 6] [--out build/void_returns.json]

Nothing in the tree is modified. A function whose callers all agree on one
type is a candidate for returning it; check the definition's own return
statements before retyping.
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

DECL = re.compile(r'^(?P<pre>(?:extern\s+)?)void\s*\*\s*(?P<name>[A-Za-z_]\w*)\s*\((?P<params>[^;{]*)\)\s*;', re.M)
CONV = re.compile(r"illegal implicit conversion from\s+'struct Ret(\d+)_\s*\*'\s+to\s+'([^']*)'", re.S)
CAST = re.compile(r'\(\s*([A-Za-z_][\w ]*?\s*\*+)\s*\)\s*([A-Za-z_]\w*)\s*\(')


def patch_headers(tmp):
    probes = {}
    n = 0
    for path in sorted(glob.glob(os.path.join(ROOT, 'include/game/*.h'))):
        text = open(path, encoding='latin-1', newline='').read()
        edits = []
        for m in DECL.finditer(text):
            n += 1
            probes[n] = (m.group('name'), os.path.basename(path))
            edits.append((m.start(), m.end(), '%sstruct Ret%d_ *%s(%s);' % (m.group('pre'), n, m.group('name'), m.group('params'))))
        if not edits:
            continue
        for a, b, rep in reversed(edits):
            text = text[:a] + rep + text[b:]
        fwd = ''.join('struct Ret%d_;\n' % k for k, v in probes.items() if v[1] == os.path.basename(path))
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
    args[args.index('-maxerrors') + 1] = '0'
    j = args.index('-i')
    args[j:j] = ['-i', tmp]
    args[args.index('-o') + 1] = tmp
    r = subprocess.run(args, cwd=ROOT, capture_output=True, text=True)
    text = r.stdout + r.stderr
    found = []
    for block in text.split('### ')[1:]:
        m = CONV.search(block.replace('\n#', ' '))
        if m:
            found.append((int(m.group(1)), ' '.join(m.group(2).split())))
    return rel, found, ''


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('-j', type=int, default=6)
    ap.add_argument('--out', default='build/void_returns.json')
    a = ap.parse_args()
    units = sorted(os.path.relpath(f, ROOT).replace(os.sep, '/') for f in glob.glob(os.path.join(ROOT, 'src/game/*.c')))
    with tempfile.TemporaryDirectory() as tmp:
        probes = patch_headers(tmp)
        sys.stderr.write('%d void * returns probed\n' % len(probes))
        results = defaultdict(lambda: defaultdict(int))
        names = {v[0]: k for k, v in probes.items()}
        with Pool(a.j) as p:
            for rel, found, err in p.imap_unordered(scan_unit, [(u, tmp) for u in units]):
                if err:
                    sys.stderr.write('%s: %s\n' % (rel, err))
                for pid, ty in found:
                    results[probes[pid][0]][ty] += 1
        for f in glob.glob(os.path.join(ROOT, 'src/game/*.c')):
            for m in CAST.finditer(open(f, encoding='latin-1').read()):
                if m.group(2) in names:
                    results[m.group(2)]['cast ' + ' '.join(m.group(1).split())] += 1
    out = {k: dict(v) for k, v in results.items()}
    with open(os.path.join(ROOT, a.out), 'w') as f:
        json.dump(out, f, indent=1, sort_keys=True)
    for k, v in sorted(out.items(), key=lambda kv: (len(kv[1]), -sum(kv[1].values()))):
        print('%s: %s' % (k, ', '.join('%s x%d' % t for t in sorted(v.items(), key=lambda t: -t[1]))))


if __name__ == '__main__':
    main()
