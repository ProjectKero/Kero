#!/usr/bin/env python3
"""The inline-depth lever: move a helper call one inline pass earlier or later.

    MWCC_ORACLE_ROOT=... python tools/oracle/inline_depth.py FUNC [FUNC ...] [--source FILE]
        [--workers N] [--out FILE]

CInline expands a function breadth-first (inline_statement_list): each pass
expands the calls in the statements, and calls inside an expanded body wait
for the next pass. Inline objects are numbered later-created lower, so the
depth at which a helper's body is expanded decides where its locals and
parameter objects fall among the other inlines'. Two matches came from this
alone: UpdateJumpToFlyMovementState called AdvanceTrackCursorAtVia directly
instead of through a one-line NextTrackNodeVia (0adf07b), and
UpdateTrajectoryFallbackSearchMovementState went through a
StandUprightInPose wrapper at two sites (7a0557b).

For each call in FUNC of a helper the compiler can inline (a header's inline,
the unit's static inline or plain static functions):

  flatten  the helper is a forwarder, `[return] G(params);` or
           `T v; G(..., &v, ...); return v;`: the call site calls G itself
           with the arguments put in for the parameters (a declaration
           `T x = H(...)` becomes `T x;` and the call goes after the block's
           declarations)
  defer    the call goes through a new forwarder `H_Deferred` defined just
           before FUNC, which only calls H

each at one call site, then at every site of the same helper. Each variant is
scored on every function of the unit; the report lists the variants that
lower FUNC's differing count, with what they do to the unit's other functions.
A flatten keeps the arguments' text: a parameter used twice in the forwarder
must have a side-effect-free argument (variants that would duplicate a call or
an increment are skipped). A defer win means retail had a wrapper there: name
it after what it does before landing.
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

IDENT = r'[A-Za-z_]\w*'


def split_args(s):
    """Top-level comma split of an argument list."""
    out, depth, cur = [], 0, ''
    for ch in s:
        if ch in '([{':
            depth += 1
        elif ch in ')]}':
            depth -= 1
        if ch == ',' and depth == 0:
            out.append(cur.strip())
            cur = ''
        else:
            cur += ch
    if cur.strip():
        out.append(cur.strip())
    return out


def param_names(params):
    names = []
    for p in split_args(params):
        if p in ('void', '...'):
            continue
        m = re.search(r'(' + IDENT + r')\s*(\[[^\]]*\])?$', p)
        names.append(m.group(1) if m else None)
    return names


# A plain static function is inlined too when it is small enough (StandUpright).
STATIC_DEF = re.compile(r'^static (?!inline\b)([^;{()=]+?)\b([A-Za-z_]\w*)\(([^;{]*?)\)\s*\{\n', re.M | re.S)


def helpers(unit_text):
    """{name: (definition text, params, return type, body)} of every helper the unit can inline."""
    defs = {}
    for text, pattern in [(ls.header_text(), ls.HEADER_INLINE_DEF), (unit_text, STATIC_DEF),
                          (unit_text, ls.INLINE_DEF)]:
        for name, a, b, ret, params in ls.inline_helpers(text, pattern):
            d = text[a:b]
            body = d[d.index('{') + 1:d.rindex('}')]
            defs[name] = (d, params, ret, body)
    return defs


def strip_comments(s):
    return re.sub(r'/\*.*?\*/', '', s, flags=re.S)


def forwarder(body):
    """('call', G, args, returns) or ('out', G, args, local, type) when body is a forwarder."""
    b = strip_comments(body).strip()
    if '#' in b:
        return None
    m = re.fullmatch(r'(return\s+)?(' + IDENT + r')\s*\((.*)\)\s*;', b, re.S)
    if m and ';' not in m.group(3) and m.group(2) not in ls.KEYWORDS:
        return ('call', m.group(2), m.group(3), bool(m.group(1)))
    m = re.fullmatch(r'([^;=]+?)\s*\b(' + IDENT + r')\s*;\s*(' + IDENT + r')\s*\((.*)\)\s*;\s*return\s+(' + IDENT + r')\s*;',
                     b, re.S)
    if m and m.group(2) == m.group(5) and ';' not in m.group(4) and m.group(3) not in ls.KEYWORDS:
        return ('out', m.group(3), m.group(4), m.group(2), m.group(1).strip())
    return None


def calls(fn, name):
    """(start, open paren, end) of each call of name in fn."""
    for m in re.finditer(r'(?<![\w.>])' + name + r'\s*\(', fn):
        depth, i = 1, m.end()
        while depth and i < len(fn):
            depth += {'(': 1, ')': -1}.get(fn[i], 0)
            i += 1
        yield m.start(), m.end(), i


def risky(arg):
    return bool(re.search(r'\(|\+\+|--|(?<![=!<>])=(?!=)', arg))


def substitute(gargs, names, args):
    """gargs with each parameter replaced by its argument, or None when that would duplicate a side effect."""
    out = gargs
    for p, a in zip(names, args):
        if p is None:
            return None
        n = len(re.findall(r'\b' + p + r'\b', gargs))
        if n > 1 and risky(a):
            return None
        if n == 0 and risky(a):
            return None  # the call would drop the argument's side effect
        simple = re.fullmatch(r'&?\s*' + IDENT + r'(\s*(->|\.)\s*' + IDENT + r'|\[[^\]]*\])*', a)
        out = re.sub(r'\b' + p + r'\b', lambda _m, a=a, s=simple: a if s else f'({a})', out)
    return out


def statement_bounds(fn, start):
    """Start of the line and end (after ';') of the statement holding position start."""
    ls_ = fn.rfind('\n', 0, start) + 1
    end = fn.find(';', start)
    return ls_, end + 1


def flatten_site(fn, site, name, info):
    """The function text with one call of the forwarder name flattened, or None."""
    _, params, _, body = info
    fw = forwarder(body)
    if not fw:
        return None
    s, o, e = site
    args = split_args(fn[o:e - 1])
    names = param_names(params)
    if len(args) != len(names):
        return None
    if fw[0] == 'call':
        g = substitute(fw[2], names, args)
        return None if g is None else fn[:s] + f'{fw[1]}({g})' + fn[e:]
    _, gname, gargs, local, _ = fw
    a, b = statement_bounds(fn, s)
    stmt = fn[a:b]
    ind = re.match(r'\s*', stmt).group(0)
    m = re.fullmatch(r'\s*(?:(.+?[\s\*]))?(' + IDENT + r')\s*=\s*' + name + r'\s*\(.*\)\s*;', stmt, re.S)
    if not m:
        return None
    x = m.group(2)
    g = substitute(re.sub(r'\b' + local + r'\b', x, gargs), names, args)
    if g is None:
        return None
    call = f'{ind}{gname}({g});'
    if not m.group(1):
        return fn[:a] + call + fn[b:]
    decl = f'{ind}{m.group(1).strip()} {x};'
    # the call goes after the declarations that follow in the same block
    lines = fn[b:].split('\n')
    k = 1
    while k < len(lines) and ls.is_decl(lines[k]):
        k += 1
    while k > 1 and lines[k - 1].strip() == '':
        k -= 1
    lines[k:k] = ['', call] + ([] if k < len(lines) and lines[k].strip() == '' else [''])
    return fn[:a] + decl + '\n'.join(lines)


def defer_site(fn, site, name):
    s, o, e = site
    return fn[:s] + f'{name}_Deferred(' + fn[o:]


def deferred_def(name, info):
    d, params, ret, _ = info
    names = param_names(params)
    if None in names:
        return None
    r = '' if ret.strip() == 'void' else 'return '
    return f'static inline {ret.strip()} {name}_Deferred({params}) {{\n    {r}{name}({", ".join(names)});\n}}\n\n'


def variants(text, func):
    a, b = ls.function_span(text, func)
    # the doc comment above FUNC stays with it: wrappers go before the comment
    c = text.rfind('/**', 0, a)
    head = c if c >= 0 and '*/' in text[c:a] and text[text.index('*/', c) + 2:a].strip() == '' else a
    fn = text[a:b]
    defs = helpers(text)
    for name in sorted(n for n in defs if n != func and not n.endswith('_Deferred')):
        sites = list(calls(fn, name))
        if not sites:
            continue
        info = defs[name]
        groups = [[i] for i in range(len(sites))] + ([list(range(len(sites)))] if len(sites) > 1 else [])
        for g in groups:
            tag = f'site {g[0] + 1}' if len(g) == 1 else 'all sites'
            # flatten: apply from the last site back so earlier positions stay valid
            f2 = fn
            for i in sorted(g, reverse=True):
                site = list(calls(f2, name))[i]
                f2 = flatten_site(f2, site, name, info) if f2 is not None else None
                if f2 is None:
                    break
            if f2 is not None and f2 != fn:
                yield f'flatten {name} {tag}', text[:a] + f2 + text[b:]
            w = deferred_def(name, info)
            if w and f'{name}_Deferred(' in text[:head]:
                w = ''  # an earlier round already defined the wrapper
            if w is not None:
                f3 = fn
                for i in sorted(g, reverse=True):
                    f3 = defer_site(f3, list(calls(f3, name))[i], name)
                yield f'defer {name} {tag}', text[:head] + w + text[head:a] + f3 + text[b:]


_engine = _unit = None


def _init(unit_name):
    global _engine, _unit
    _engine = Engine(project=ROOT).__enter__()
    _unit = Unit(_engine, unit_name)


def _score(job):
    name, text, src_path = job
    try:
        sc = _unit.score({src_path: text}, rows=True)
        return name, {f['name']: differing(f) for f in sc['score']['functions']}
    except Exception:
        return name, None


def search(func, text, unit_name, src_path, workers, rounds):
    """Greedy climb: each round scores every variant of the current best text.
    Returns (base scores, [(score, moves, text, others)] best first)."""
    start = None
    path, cur, rows = [], text, []
    with mp.Pool(workers, initializer=_init, initargs=(unit_name,)) as pool:
        for r in range(rounds):
            cands = [('base', cur)] + list(variants(cur, func))
            scores = dict(pool.map(_score, [(n, t, src_path) for n, t in cands]))
            base = scores['base']
            if base is None or base.get(func) is None:
                print(f'{func}: the base does not compile', flush=True)
                return None, []
            start = start or base
            found = []
            for n, t in cands[1:]:
                s = scores.get(n)
                if s is None or s.get(func) is None:
                    print(f'   {n}: does not compile', flush=True)
                    continue
                others = {k: (start.get(k), v) for k, v in s.items() if k != func and v != start.get(k)}
                print(f'   round {r + 1} {n}: {base[func]} -> {s[func]}' + (f'; others {others}' if others else ''),
                      flush=True)
                if s[func] < base[func]:
                    found.append((s[func], path + [n], t, others))
            if not found:
                break
            found.sort(key=lambda x: x[0])
            rows = found + rows
            path, cur = found[0][1], found[0][2]
    rows.sort(key=lambda x: x[0])
    return start, rows


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('funcs', nargs='+')
    ap.add_argument('--source', help='score this text of the unit instead of the file on disk')
    ap.add_argument('--workers', type=int, default=max(1, (os.cpu_count() or 2)))
    ap.add_argument('--rounds', type=int, default=1, help='climb from the best variant this many times')
    ap.add_argument('--out')
    args = ap.parse_args()
    report = []
    for func in args.funcs:
        unit_name = ls.unit_of(func)
        with Engine(project=ROOT) as engine:
            src_path = Unit(engine, unit_name).info['source']
        text = open(args.source or os.path.join(ROOT, src_path), encoding='utf-8').read()
        base, rows = search(func, text, unit_name, src_path, args.workers, args.rounds)
        if base is None:
            continue
        best = rows[0][0] if rows else '-'
        print(f'{func}: base {base[func]}, best {best}' + (f' ({" + ".join(rows[0][1])})' if rows else ''),
              flush=True)
        if rows:
            report.append(f'## {func} ({unit_name}): {base[func]} -> {best}\n')
            for s, moves, t, others in rows[:4]:
                d = ''.join(difflib.unified_diff(text.splitlines(True), t.splitlines(True), n=1))
                note = f'; other functions {others}' if others else ''
                report.append(f'differing {s} ({" + ".join(moves)}{note})\n\n```diff\n{d}```\n')
    if args.out:
        with open(args.out, 'w', encoding='utf-8', newline='\n') as fh:
            fh.write('# inline_depth: helper calls one inline pass earlier or later\n\n'
                     + ('\n'.join(report) or 'No wins.\n'))


if __name__ == '__main__':
    main()
