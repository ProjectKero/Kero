#!/usr/bin/env python3
"""Find code that writes out the body of an inline helper the project already
has (a `static inline void` in a header the file includes, or in the file
itself) and try each such helper called there instead, scored on every
function of the unit. A helper that leaves every function as good or better
is a cleanup to land; one that makes a function worse is code retail wrote
out by hand.

    MWCC_ORACLE_ROOT=... python tools/oracle/use_existing_helpers.py src/game/File.c [...]
        [--workers N] [--out DIR]

A helper's body becomes a pattern: each parameter matches one expression
(the same text at every use), each of the helper's own locals one name, and
every other token itself. A match must cover whole statements. Skipped:
bindings that call a function (the call would run once, not at each use)
and helpers with a return value.

The report (DIR/report.md) gives each helper's matches and scores, and
DIR/<file>_<helper>.py the edit as a variant file.
"""
import argparse
import glob
import json
import multiprocessing as mp
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lever_sweep as L  # noqa: E402
from _env import Engine, Unit, ROOT  # noqa: E402
from collapse_repeats import TOK, _init, _score, function_infos  # noqa: E402

HELPER_RE = re.compile(r'^(?:static inline|PSVEC_INLINE) void\s+(\w+)\(([^)]*)\)\s*\{\n(.*?)^\}', re.M | re.S)
EXPR = r'(?:[^;,(){}\[\]]|\((?:[^;(){}]|\([^;(){}]*\))*\)|\[[^;\[\]]*\])+?'


def strip_comments(text):
    return '\n'.join(L.code_lines(text.split('\n')))


def helpers_in(text, where):
    out = []
    for m in HELPER_RE.finditer(strip_comments(text)):
        name, params, body = m.group(1), m.group(2), m.group(3)
        ps = []
        for p in params.split(','):
            mm = re.match(r'^\s*(.*?[\s\*])([A-Za-z_]\w*)\s*$', p)
            if mm and mm.group(2) != 'void':
                ps.append(mm.group(2))
        lines = [l for l in body.split('\n') if l.strip()]
        if len(lines) < 2:
            continue
        out.append(dict(name=name, params=ps, body='\n'.join(lines), where=where))
    return out


def pattern(h):
    """A regex for the helper's body, or None."""
    body = h['body']
    toks = [m.group(0) for m in TOK.finditer(body)]
    locals_ = {m.group(3) for m in (L.is_decl(l) for l in body.split('\n')) if m}
    params = set(h['params'])
    if not params and not locals_:
        pass
    seen, parts = set(), []
    for i, t in enumerate(toks):
        prev = toks[i - 1] if i else ''
        if t in params and prev not in ('.', '->'):
            g = 'p_' + t
            parts.append(f'(?P={g})' if g in seen else f'(?P<{g}>{EXPR})')
            seen.add(g)
        elif t in locals_ and prev not in ('.', '->'):
            g = 'l_' + t
            parts.append(f'(?P={g})' if g in seen else rf'(?P<{g}>[A-Za-z_]\w*)')
            seen.add(g)
        else:
            e = re.escape(t)
            parts.append(rf'\b{e}\b' if re.match(r'\w', t) else e)
    if not all('p_' + p in seen for p in params):
        return None  # a parameter the body never uses cannot be bound
    return re.compile(r'^(?P<ind>[ \t]*)' + r'\s*'.join(parts) + r'[ \t]*$', re.M)


def included(text, header):
    rel = os.path.relpath(header, os.path.join(ROOT, 'include')).replace('\\', '/')
    return re.search(r'#include\s+["<]' + re.escape(rel) + r'[">]', text) is not None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('files', nargs='+')
    ap.add_argument('--workers', type=int, default=max(1, min(16, (os.cpu_count() or 2) - 2)))
    ap.add_argument('--out', default=os.path.join(ROOT, 'build', 'use_helpers'))
    args = ap.parse_args()
    rep = json.load(open(os.path.join(ROOT, 'build/GKREB2/report.json'), encoding='utf-8'))
    unit_of_src, names_of = {}, {}
    for u in rep['units']:
        unit_of_src['src/' + u['name'].split('/', 1)[1] + '.c'] = u['name']
        names_of[u['name']] = [f['name'] for f in u.get('functions', [])]
    headers = {}
    for p in glob.glob(os.path.join(ROOT, 'include', '**', '*.h'), recursive=True):
        if os.path.isfile(p):
            headers[p] = helpers_in(open(p, encoding='utf-8', errors='replace').read(), p)
    os.makedirs(args.out, exist_ok=True)
    report = []
    for path in [f.replace('\\', '/') for f in args.files]:
        unit = unit_of_src.get(path)
        if unit is None:
            continue
        text = open(os.path.join(ROOT, path), encoding='utf-8').read()
        code = strip_comments(text)
        cands = helpers_in(text, path)
        for hp, hs in headers.items():
            if hs and included(text, hp):
                cands += hs
        lines, code_l, fns = function_infos(text)
        jobs, built = [('base', text, path, names_of[unit])], {}
        for h in cands:
            pat = pattern(h)
            if pat is None:
                continue
            matches = []
            for f in fns:
                if f['name'] == h['name']:
                    continue
                a = sum(len(x) + 1 for x in code_l[:f['body'] + 1])
                b = sum(len(x) + 1 for x in code_l[:f['end']])
                for m in pat.finditer(code, a, b):
                    binds = [m.group('p_' + p).strip() for p in h['params']]
                    if any(re.search(r'\b(?!sizeof\b)[A-Za-z_]\w*\s*\(', x) for x in binds):
                        continue
                    matches.append((m.start(), m.end(), m.group('ind'), binds, f['name']))
            if not matches:
                continue
            # rewrite on the original text: comment stripping keeps line numbers
            lo = text.split('\n')
            new_lines = list(lo)
            for s, e, ind, binds, fname in sorted(matches, key=lambda x: -x[0]):
                ls, le = code.count('\n', 0, s), code.count('\n', 0, e)
                new_lines[ls:le + 1] = [f'{ind}{h["name"]}({", ".join(binds)});']
            new = '\n'.join(new_lines)
            key = f'{h["name"]}'
            built[key] = (h, matches, new)
            jobs.append((key, new, path, names_of[unit]))
        if len(jobs) == 1:
            continue
        print(f'{path}: {len(jobs) - 1} helpers to score', flush=True)
        with mp.Pool(min(args.workers, len(jobs)), initializer=_init, initargs=(unit,)) as pool:
            scores = dict(pool.map(_score, jobs, chunksize=1))
        base = scores['base'] or {}
        for key, (h, matches, new) in built.items():
            s = scores.get(key)
            where = ', '.join(sorted({m[4] for m in matches}))
            if s is None:
                report.append(f'- {path}: {key} ({len(matches)} sites in {where}): does not compile')
                continue
            worse = {k: (base.get(k), v) for k, v in s.items() if v is None or (base.get(k) is not None and v > base[k])}
            better = {k: (base.get(k), v) for k, v in s.items() if v is not None and base.get(k) is not None and v < base[k]}
            verdict = 'BETTER' if better and not worse else ('NEUTRAL' if not worse else 'WORSE')
            vf = os.path.join(args.out, os.path.basename(path)[:-2] + '_' + key + '.py')
            with open(vf, 'w', encoding='utf-8') as fh:
                fh.write('VARIANTS = ' + repr({'base': [], key: [(text, new)]}) + '\n')
            line = f'- {verdict} {path}: {key} from {os.path.relpath(h["where"], ROOT)} ({len(matches)} sites in {where})'
            if worse:
                line += f'; worse {worse}'
            if better:
                line += f'; better {better}'
            report.append(line)
            print(line, flush=True)
    out = os.path.join(args.out, 'report.md')
    with open(out, 'w', encoding='utf-8', newline='\n') as fh:
        fh.write('# use_existing_helpers\n\n' + '\n'.join(report) + '\n')
    print(f'wrote {os.path.relpath(out, ROOT)}')


if __name__ == '__main__':
    main()
