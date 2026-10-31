#!/usr/bin/env python3
"""Find code that writes out the body of an inline helper (one returning a value, or void).

    python tools/oracle/find_helper_bodies.py src/game/File.c [...]

use_existing_helpers.py rewrites and scores `static inline void` helpers. A
helper that returns a value (DistSqXZ, a getter) cannot be dropped in the
same way, since the caller uses the result, so this only reports: each
helper's statements before its `return X;` become a pattern (parameters
match any expression, the helper's locals any name), and every place a
function of FILE has those statements in a row is listed with the bindings.
TickFly matched by calling DistSqXZ where FrogInFlyReach wrote its body out.
"""
import argparse
import glob
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import use_existing_helpers as U  # noqa: E402
from _env import ROOT  # noqa: E402

HELPER_RE = re.compile(r'^(?:static inline|PSVEC_INLINE)\s+[\w \*]+?\b(\w+)\(([^)]*)\)\s*\{\n(.*?)^\}',
                       re.M | re.S)


def helpers_in(text, where):
    out = []
    for m in HELPER_RE.finditer(U.strip_comments(text)):
        name, params, body = m.group(1), m.group(2), m.group(3)
        lines = [l for l in body.split('\n') if l.strip()]
        if len(lines) < 3:
            continue
        ret = re.match(r'\s*return\s+(\w+)\s*;', lines[-1])
        if not ret and 'return' in body:
            continue
        if ret:
            lines = lines[:-1]
        if any('#' in l or 'asm' in l for l in lines):
            continue
        ps = []
        for p in params.split(','):
            mm = re.match(r'^\s*(.*?[\s\*])([A-Za-z_]\w*)\s*$', p)
            if mm and mm.group(2) != 'void':
                ps.append(mm.group(2))
        out.append(dict(name=name, params=ps, body='\n'.join(lines), where=where,
                        result=ret.group(1) if ret else ''))
    return out


def statements(h):
    """Per statement of the helper (before its return) a regex: a parameter used as `p->f` also matches
    `expr.f`, a local any name (group l_NAME), and `T x = e;` also `x = e;`; a bare `T x;` is dropped."""
    locals_ = {m.group(3) for m in (U.L.is_decl(l) for l in h['body'].split('\n')) if m}
    params = set(h['params'])
    out = []
    for l in h['body'].split('\n'):
        d = re.match(r'^\s*[A-Za-z_][\w \*]*?[\s\*](\w+)\s*(=.*)?;\s*$', l)
        if d and d.group(1) in locals_:
            if not d.group(2):
                continue
            l = f'{d.group(1)} {d.group(2)};'
        toks = [m.group(0) for m in U.TOK.finditer(l)]
        parts, i, seen = [], 0, set()
        while i < len(toks):
            t = toks[i]
            prev = toks[i - 1] if i else ''
            if t in params and prev not in ('.', '->'):
                k = len(parts)
                if i + 1 < len(toks) and toks[i + 1] == '->':
                    # `p->f` is `(e)->f` or, for p = &e, `e.f`: bound as the pointer's text
                    parts.append(rf'(?:(?P<a_{t}_{k}>{U.EXPR})\s*->|(?P<d_{t}_{k}>{U.EXPR})\s*\.)')
                    i += 2
                    continue
                parts.append(f'(?P<v_{t}_{k}>{U.EXPR})')
            elif t in locals_ and prev not in ('.', '->'):
                g = 'l_' + t
                parts.append(f'(?P={g})' if g in seen else rf'(?P<{g}>[A-Za-z_]\w*)')
                seen.add(g)
            else:
                e = re.escape(t)
                parts.append(rf'\b{e}\b' if re.match(r'\w', t) else e)
            i += 1
        if parts:
            out.append(re.compile(r'^\s*(?:[A-Za-z_][\w \*]*?[\s\*])?' + r'\s*'.join(parts) + r'\s*$'))
    return out


def assign(pats, stmts, binds):
    """Match each pattern to a distinct statement with consistent local names (any order)."""
    if not pats:
        return binds
    for j, st in enumerate(stmts):
        m = pats[0].match(st)
        if not m:
            continue
        g = {k: v for k, v in m.groupdict().items() if k.startswith('l_')}
        for k, v in m.groupdict().items():
            if v is None or k[:2] not in ('a_', 'd_', 'v_'):
                continue
            name = 'p_' + k[2:].rsplit('_', 1)[0]
            e = ' '.join(v.split())
            ptr = e if k[0] != 'd' else '&' + e  # e.f is (&e)->f
            if ptr.startswith('&(') and ptr.endswith(')'):
                ptr = '&' + ptr[2:-1]
            if g.get(name, ptr) != ptr:
                break
            g[name] = ptr
        else:
            if not any(binds.get(k, v) != v for k, v in g.items()):
                r = assign(pats[1:], stmts[:j] + stmts[j + 1:], {**binds, **g})
                if r is not None:
                    return r
        continue
        if any(binds.get(k, v) != v for k, v in g.items()):
            continue
        r = assign(pats[1:], stmts[:j] + stmts[j + 1:], {**binds, **g})
        if r is not None:
            return r
    return None


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('files', nargs='+')
    a = ap.parse_args()
    headers = {}
    for p in glob.glob(os.path.join(ROOT, 'include', '**', '*.h'), recursive=True):
        headers[p] = helpers_in(open(p, encoding='utf-8', errors='replace').read(), p)
    for path in a.files:
        text = open(os.path.join(ROOT, path), encoding='utf-8').read()
        code = U.strip_comments(text)
        cands = helpers_in(text, path)
        for hp, hs in headers.items():
            cands += hs  # included or not: a helper the file could include
        # statements in code order, with their line
        stmts, pos = [], 0
        for m in re.finditer(r'[^;{}]*;', code):
            stmts.append((code.count('\n', 0, m.start() + len(m.group(0)) - len(m.group(0).lstrip())) + 1,
                          ' '.join(m.group(0).split())))
        for h in cands:
            pats = statements(h)
            if len(pats) < 3:
                continue
            n = len(pats)
            last = -1
            for i in range(len(stmts) - n + 1):
                win = [st for _, st in stmts[i:i + n]]
                if i <= last:
                    continue
                r = assign(pats, win, {})
                if r is None:
                    continue
                if any(re.search(r'\b' + h['name'] + r'\s*\(', w) for w in win):
                    continue
                d = re.search(r'\b' + h['name'] + r'\([^;{]*\)\s*\{', code)
                if d and h['where'] == path and d.start() < code.find(win[0], d.start()) < code.find('\n}', d.start()):
                    continue  # the helper's own body
                last = i + n - 1
                where = os.path.relpath(h['where'], ROOT)
                res = r.get('l_' + h['result'], '?')
                print(f'{path}:{stmts[i][0]}: {h["name"]} ({where}) written out, result in {res}: '
                      + ' '.join(win)[:110])


if __name__ == '__main__':
    main()
