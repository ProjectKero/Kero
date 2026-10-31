#!/usr/bin/env python3
"""The reused-variable lever: locals of a function merged into one variable.

    MWCC_ORACLE_ROOT=<oracle with patches/mwcc-webs.patch> python tools/oracle/merge_locals.py FUNC [FUNC ...]
        [--source FILE] [--rounds N] [--beam W] [--workers N] [--out FILE]

A variable that holds several values has several lifetime webs, and
IRO_SplitLifetimes keeps its first web in code order and gives each later
one a new @ temporary (numbered just above the named locals). @ objects are
also the only registers the backend's value numbering reuses a constant in
(ValueNumbering.c, PC_LI: the coalesce window), so a reused variable can give
retail's `mr rA, rB` between two zeros. FindGroundReachFraction matched only
with one counter for its four loops and the surface-bits local reused as the
result (7b70990): three merges, the first of which alone scores worse.

For each pair of locals of the same type (or both plain integers), the second
is removed and its uses renamed to the first: an initializer becomes an
assignment after its declaration block, and when the kept local's scope does
not enclose the other's uses, its declaration moves to the end of the
function's top block. A beam search (--beam states a round, worse steps
allowed) applies merges on top of merges.

A merge is safe when the two values never meet: in the compiler's own use-def
webs for the merged variable (IRO_SplitLifetimes' walk, from the mwcc-webs
hooks that webmap.py reads), no web holds a definition or use that came from
one original local together with one from the other. Only safe merges enter
the beam. The oracle must be built with tools/oracle/patches/mwcc-webs.patch;
its compiled code is the unpatched oracle's (webmap.py --check).
"""
import argparse
import difflib
import multiprocessing as mp
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lever_sweep as ls  # noqa: E402
from _env import Engine, Unit, ROOT, differing  # noqa: E402

INTS = {'s32', 'int', 'u32', 'unsigned int', 'BOOL', 'signed int', 'unsigned'}


def norm(t):
    return re.sub(r'\s+', ' ', t.replace('register ', '')).strip().replace(' *', '*')


def block_of(lines, i):
    """(start, end) line indexes of the innermost { } block holding line i."""
    depth, start = 0, 0
    for k in range(i - 1, -1, -1):
        depth += lines[k].count('}') - lines[k].count('{')
        if depth < 0:
            start = k
            break
    depth, end = 0, len(lines) - 1
    for k in range(i + 1, len(lines)):
        depth += lines[k].count('{') - lines[k].count('}')
        if depth < 0:
            end = k
            break
    return start, end


def decls(lines):
    """name -> (line, type, init) for the single-name, non-array locals."""
    out, seen = {}, set()
    for i, l in enumerate(lines[1:], 1):
        m = ls.is_decl(l)
        if not m or m.group(4) or ',' in m.group(3):
            continue
        name = m.group(3)
        if name in seen:
            out.pop(name, None)  # declared twice: shadowing, leave it alone
            continue
        seen.add(name)
        if 'static' in m.group(2) or 'volatile' in m.group(2):
            continue
        out[name] = (i, m.group(2).strip(), m.group(6))
    return out


def compatible(ta, tb):
    a, b = norm(ta), norm(tb)
    return a == b or (a in INTS and b in INTS)


def has(line, name):
    return re.search(r'(?<![\w.>])' + name + r'\b', line) is not None


def merge(fn, keep, drop, origin):
    """(fn with `drop` merged into `keep`, new origin) or None. origin gives, per
    line of fn, the set of variable names whose occurrence on that line came
    from which original local ({name: original})."""
    lines = fn.split('\n')
    ds = decls(lines)
    if keep not in ds or drop not in ds:
        return None
    flat = fn.replace(' ', '')
    if '&' + drop in flat or '&' + keep in flat:
        return None  # an address-taken local is never split
    ka, kt, kinit = ds[keep]
    da, _, dinit = ds[drop]
    uses = [i for i, l in enumerate(lines) if has(l, drop) and i != da]
    kb = block_of(lines, ka)
    out = [(l, dict(o)) for l, o in zip(lines, origin)]
    moves = [(da, drop, dinit)]
    if not all(kb[0] <= u <= kb[1] for u in uses):
        if ka == 1 or kb[0] == 0 and all(ls.is_decl(lines[k]) for k in range(1, ka + 1)):
            return None
        moves.append((ka, keep, kinit))
    moved_keep = len(moves) == 2
    for i, name, init in sorted(moves, key=lambda m: -m[0]):
        j = i
        while j + 1 < len(out) and ls.is_decl(out[j + 1][0]):
            j += 1
        indent = re.match(r'\s*', out[i][0]).group(0)
        org = out[i][1]
        if init:
            out.insert(j + 1, (f'{indent}{name} = {init};', dict(org)))
        del out[i]
    if moved_keep:
        tindent = re.match(r'\s*', lines[1]).group(0)
        k = 1
        while k + 1 < len(out) and ls.is_decl(out[k + 1][0]):
            k += 1
        out.insert(k + 1, (f'{tindent}{kt} {keep};', {keep: origin[ka].get(keep, keep)}))
    new = [out[0]]
    for l, o in out[1:]:
        if has(l, drop):
            o = dict(o)
            src = o.pop(drop, drop)
            o[keep] = src if keep not in o or o[keep] == src else None  # None: both on one line
            l = re.sub(r'(?<![\w.>])' + drop + r'\b', keep, l)
        new.append((l, o))
    return '\n'.join(l for l, _ in new), [o for _, o in new]


MULTI_RE = re.compile(r'^(\s+)((?:register |unsigned |signed |struct |const )*[A-Za-z_]\w*)\s+'
                      r'(\**\s*[A-Za-z_]\w*(?:\s*,\s*\**\s*[A-Za-z_]\w*)+)\s*;\s*$')


def split_multi(fn):
    """`T a, *b;` lines (no initializers) written one name per line, so each can merge."""
    out = []
    for l in fn.split('\n'):
        m = MULTI_RE.match(l)
        if m and m.group(2).split()[-1] not in ls.KEYWORDS:
            for part in m.group(3).split(','):
                part = part.strip()
                stars = part[:len(part) - len(part.lstrip('*'))]
                out.append(f'{m.group(1)}{m.group(2)} {stars}{part.lstrip("*").strip()};')
        else:
            out.append(l)
    return '\n'.join(out)


def initial_origin(fn):
    ds = decls(fn.split('\n'))
    return [{n: n for n in ds if has(l, n)} for l in fn.split('\n')]


def variants(text, func, origin=None):
    a, b = ls.function_span(text, func)
    fn = text[a:b]
    origin = origin or initial_origin(fn)
    ds = decls(fn.split('\n'))
    for keep in ds:
        for drop in ds:
            if keep == drop or not compatible(ds[keep][1], ds[drop][1]):
                continue
            r = merge(fn, keep, drop, origin)
            if r and r[0] != fn:
                yield f'{drop} -> {keep}', text[:a] + r[0] + text[b:], keep, r[1]


_engine = _unit = None


def _init(unit_name):
    global _engine, _unit
    _engine = Engine(project=ROOT).__enter__()
    _unit = Unit(_engine, unit_name)


def _score(job):
    """(differing, digest of our instructions) or None."""
    name, text, src_path, func = job
    try:
        sc = _unit.score({src_path: text}, symbols=[func], rows=True)
        if not sc.get('score'):
            return name, None
        fn = sc['score']['functions'][0]
        ours = tuple(((r.get('ours') or {}).get('instruction') or {}).get('formatted', '') for r in fn['rows'])
        return name, (differing(fn), hash(ours))
    except Exception:
        return name, None


def _safe(job):
    """Whether no web of `keep` mixes two original locals (None: no webs reported)."""
    name, text, src_path, func, keep, origin = job
    try:
        r = _engine.call_one('oracle.trace', handle=_unit.handle, files={src_path: text}, function=func,
                             views={'raw': True}, streams={'locals': True})
    except Exception:
        return name, False
    a, _ = ls.function_span(text, func)
    line0 = text[:a].count('\n') + 1
    webs = {}
    for line in r.get('raw', []):
        if not line.startswith('wb.'):
            continue
        kind, rest = line.split(' ', 1)
        f = dict(kv.split('=', 1) for kv in rest.split() if '=' in kv)
        if f.get('link', func) != func:
            continue
        n = int(f['n'])
        if kind == 'wb.web':
            webs[n] = {'var': f['var'], 'lines': []}
        elif kind in ('wb.def', 'wb.use') and n in webs and int(f['at']) >= 0:
            webs[n]['lines'].append(int(f['line']))
    mine = [w for w in webs.values() if w['var'] == keep]
    if not mine:
        return name, None
    for w in mine:
        srcs = set()
        for ln in w['lines']:
            i = ln - line0
            if 0 <= i < len(origin):
                srcs.add(origin[i].get(keep, '?'))
        if None in srcs or len(srcs - {'?'}) > 1:
            return name, False
    return name, True


def search(func, text, unit_name, src_path, workers, rounds, beam):
    with mp.Pool(workers, initializer=_init, initargs=(unit_name,)) as pool:
        b = dict(pool.map(_score, [('base', text, src_path, func)]))['base']
        if b is None:
            return None, []
        base = b[0]
        states = [(base, [], text, None)]
        seen, found, codes = {text}, [], {b[1]}
        for r in range(rounds):
            cands = []
            for _, path, t, org in states:
                for n, v, keep, o in variants(t, func, org):
                    if v not in seen:
                        seen.add(v)
                        cands.append((path + [n], v, keep, o))
            scores = dict(pool.map(_score, [(' + '.join(p), v, src_path, func) for p, v, _, _ in cands], chunksize=2))
            ranked = []
            for p, v, k, o in sorted(cands, key=lambda c: (scores.get(' + '.join(c[0])) or (1 << 30, 0))[0]):
                s = scores.get(' + '.join(p))
                if s is None or s[1] in codes:
                    continue  # does not compile, or compiles to code already seen (the base's included)
                codes.add(s[1])
                ranked.append((s[0], p, v, k, o))
            print(f'   round {r + 1}: {len(cands)} merges, {len(ranked)} change the code', flush=True)
            # safety, best first, until the beam is full
            nxt = []
            for i in range(0, len(ranked), workers * 2):
                chunk = ranked[i:i + workers * 2]
                safe = dict(pool.map(_safe, [(' + '.join(p), v, src_path, func, k, o) for s, p, v, k, o in chunk]))
                for s, p, v, k, o in chunk:
                    ok = safe.get(' + '.join(p))
                    print(f'   round {r + 1} {" + ".join(p)}: {base} -> {s}'
                          f'{"" if ok else " (unsafe)" if ok is False else " (no webs)"}', flush=True)
                    if ok:
                        nxt.append((s, p, v, o))
                        if s < base:
                            found.append((s, p, v))
                if len(nxt) >= beam:
                    break
            if not nxt or any(s == 0 for s, _, _ in found):
                break
            states = nxt[:beam]
    found.sort(key=lambda x: x[0])
    return base, found


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('funcs', nargs='+')
    ap.add_argument('--source', help='start from this text of the unit instead of the file on disk')
    ap.add_argument('--rounds', type=int, default=3)
    ap.add_argument('--beam', type=int, default=6)
    ap.add_argument('--workers', type=int, default=max(1, (os.cpu_count() or 2)))
    ap.add_argument('--out')
    args = ap.parse_args()
    report = []
    for func in args.funcs:
        unit_name = ls.unit_of(func)
        with Engine(project=ROOT) as engine:
            src_path = Unit(engine, unit_name).info['source']
        text = open(args.source or os.path.join(ROOT, src_path), encoding='utf-8').read()
        a, b = ls.function_span(text, func)
        text = text[:a] + split_multi(text[a:b]) + text[b:]
        base, found = search(func, text, unit_name, src_path, args.workers, args.rounds, args.beam)
        if base is None:
            print(f'{func}: the base does not compile', flush=True)
            continue
        best = found[0][0] if found else '-'
        print(f'{func}: base {base}, best {best}' + (f' ({" + ".join(found[0][1])})' if found else ''), flush=True)
        if found:
            report.append(f'## {func} ({unit_name}): {base} -> {best}\n')
            for s, moves, t in found[:3]:
                d = ''.join(difflib.unified_diff(text.splitlines(True), t.splitlines(True), n=1))
                report.append(f'differing {s} ({" + ".join(moves)})\n\n```diff\n{d}```\n')
    if args.out:
        with open(args.out, 'w', encoding='utf-8', newline='\n') as fh:
            fh.write('# merge_locals: locals merged into one reused variable\n\n' + ('\n'.join(report) or 'No wins.\n'))


if __name__ == '__main__':
    main()
