#!/usr/bin/env python3
"""The named-intermediate lever: part of an expression computed into a new
local first, in every spelling, scored with the oracle.

    MWCC_ORACLE_ROOT=... python tools/oracle/name_subexpr.py FUNC [FUNC ...] [--workers N] [--out FILE]

lever_sweep's `inline` lever removes a local; nothing in it adds one for a
value the source writes as part of a longer expression. Retail sometimes
named that value: StartArcChaseCamera's `rise = h + 1 - eye.y` matched only as
`apexHeight = h; apexHeight += 1; rise = apexHeight - eye.y` (bdff88b). The
new local is numbered with the named locals instead of as a code generation
temporary, which changes which register it can share.

For every single-line statement `lhs = e;` and `if (e) {` in the function:

  prefix   the first k operands of a top-level + - chain of e, as
           `t = o0 op o1 ...;` then `lhs = t op ...;`, and the same with the
           prefix built by compound assignments (`t = o0; t += o1;`)
  group    a parenthesized group or call argument of e that holds an operator,
           as `t = group;` before the statement

The new local is declared first or last in the function's top declaration
block, as the left-hand side's type when it is a local, else f32 and s32.
It prints every variant that beats the function's base score, best first;
with --out it also writes them as a report; --equiv keeps only wins that
still pass tools/asm_equiv.py. Check the semantics (no alias
between the moved computation and the code it now precedes) before landing.
"""
import argparse
import multiprocessing as mp
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lever_sweep as ls  # noqa: E402
from _env import Engine, Unit, ROOT  # noqa: E402

NAME = 'named'
STMT_RE = re.compile(r'^(\s+)([A-Za-z_][\w.\->\[\]()* ]*?)\s*=\s*([^=].*);\s*$')
CALL_RE = re.compile(r'^(\s+)(?:return )?([A-Za-z_][\w.\->\[\]]*\(.*\)|(?<=return ).+);\s*$')
IF_RE = re.compile(r'^(\s+)if \((.*)\) \{\s*$')


def top_split(e, ops):
    """Split e at top-level binary operators in ops: ([operands], [ops])."""
    parts, opers, depth, start, i = [], [], 0, 0, 0
    while i < len(e):
        c = e[i]
        if c in '([':
            depth += 1
        elif c in ')]':
            depth -= 1
        elif depth == 0 and c in ops and i > start:
            prev = e[:i].rstrip()
            # binary only: the previous token ends an operand, and not `->`
            if prev and (prev[-1].isalnum() or prev[-1] in ')]_.') and e[i:i + 2] != '->' \
                    and not re.search(r'\d[eE]$', prev):
                parts.append(e[start:i].strip())
                opers.append(c)
                start = i + 1
        i += 1
    parts.append(e[start:].strip())
    return parts, opers


def groups(e):
    """Spans (a, b) of paren contents and call arguments that hold an operator."""
    out, stack = [], []
    for i, c in enumerate(e):
        if c == '(':
            stack.append(i)
        elif c == ')' and stack:
            a = stack.pop()
            # a cast is `(type)`: no operator, so it never qualifies below
            pieces, pos = [], a + 1
            depth = 0
            for j in range(a + 1, i):
                if e[j] in '([':
                    depth += 1
                elif e[j] in ')]':
                    depth -= 1
                elif e[j] == ',' and depth == 0:
                    pieces.append((pos, j))
                    pos = j + 1
            pieces.append((pos, i))
            for pa, pb in pieces:
                s = e[pa:pb]
                if len(top_split(s.strip(), '+-*/')[0]) > 1:
                    lead = len(s) - len(s.lstrip())
                    out.append((pa + lead, pb - (len(s) - len(s.rstrip()))))
    return out


def local_types(fn):
    types = {}
    for l in fn.split('\n'):
        m = ls.is_decl(l)
        if m and not m.group(4):
            types[m.group(3)] = m.group(2).strip()
    return types


def candidates(fn):
    lines = fn.split('\n')
    blocks = ls.decl_blocks(lines)
    # the function's own declaration block, or none (declare before line 1)
    top = blocks[0] if blocks and blocks[0][0] == 1 else [1, 0]
    ind = '    '
    types = local_types(fn)
    n = 0

    def emit(i, ind_s, pre_stmts, new_line, ty):
        nonlocal n
        for where in ('first', 'last') if top[-1] else ('first',):
            ls_ = list(lines)
            ls_[i] = new_line
            for s in reversed(pre_stmts):
                ls_.insert(i, ind_s + s)
            pos = top[0] if where == 'first' else top[-1] + 1
            ls_.insert(pos, f'{ind}{ty} {NAME};')
            n += 1
            yield f'{n}:{where}:{i + 1}', '\n'.join(ls_)

    def emit_decl(i, pre_decl, new_line):
        nonlocal n
        ls_ = list(lines)
        ls_[i] = new_line
        ls_.insert(i, pre_decl)
        n += 1
        yield f'{n}:decl:{i + 1}', '\n'.join(ls_)

    for i, l in enumerate(lines):
        d = ls.is_decl(l) if i else None
        if d and d.group(6) and not d.group(4):
            # `T x = e;`: the named value declared (and initialized) just before it
            ind_s, ty, e = d.group(1), d.group(2).strip(), d.group(6).strip()
            head = l[:l.index('=', len(ind_s) + len(d.group(2)) + len(d.group(3)))] + '= '
            spans = list(groups(e))
            parts, opers = top_split(e, '+-')
            pos = 0
            for part in parts:
                at = e.index(part, pos)
                pos = at + len(part)
                if len(parts) > 1 and len(top_split(part, '*/')[0]) > 1:
                    spans.append((at, at + len(part)))
            for k in range(2, len(parts)):
                spans.append((0, e.index(parts[k - 1]) + len(parts[k - 1])))
            for a, b in spans:
                for t in dict.fromkeys([ty, 'f32', 's32']):
                    yield from emit_decl(i, f'{ind_s}{t} {NAME} = {e[a:b]};', f'{head}{e[:a]}{NAME}{e[b:]};')
            continue
        if i <= max(top[-1], 0) or d:
            continue
        m = STMT_RE.match(l)
        is_if = False
        wrap = None
        mc = CALL_RE.match(l)
        if mc and ls.simple_stmt(l) and not m:
            # a call statement or return: only its groups and arguments
            ind_s, lhs, e = mc.group(1), None, mc.group(2).strip()
            wrap, tys, is_if = mc.group(0)[len(ind_s):].split(e)[0], ['f32', 's32'], True
        elif m and ls.simple_stmt(l):
            ind_s, lhs, e = m.group(1), m.group(2).strip(), m.group(3).strip()
            if lhs.split()[0] in ls.KEYWORDS or e.endswith(','):
                continue
            tys = [types[lhs]] if lhs in types else ['f32', 's32']
        else:
            m = IF_RE.match(l)
            if not m:
                continue
            ind_s, lhs, e, is_if = m.group(1), None, m.group(2).strip(), True
            tys = ['f32', 's32']
        # prefix chains of a top-level + - sum (statements only)
        if not is_if:
            parts, opers = top_split(e, '+-')
            for k in range(2, len(parts)):
                for ty in tys:
                    rest = ''.join(f' {opers[j - 1]} {parts[j]}' for j in range(k, len(parts)))
                    new = f'{ind_s}{lhs} = {NAME}{rest};'
                    for j0 in range(1, k + 1):
                        first = ' '.join([parts[0]] + [f'{opers[j - 1]} {parts[j]}' for j in range(1, j0)])
                        pre = [f'{NAME} = {first};'] + [f'{NAME} {opers[j - 1]}= {parts[j]};' for j in range(j0, k)]
                        yield from emit(i, ind_s, pre, new, ty)
            # a statement that updates lhs right after defining it: the first
            # definition becomes the named local too (StartArcChaseCamera)
            prev = STMT_RE.match(lines[i - 1]) if i else None
            if parts[0] == lhs and prev and prev.group(2).strip() == lhs and lhs not in prev.group(3):
                for k in range(2, len(parts) + 1):
                    for ty in tys:
                        rest = ''.join(f' {opers[j - 1]} {parts[j]}' for j in range(k, len(parts)))
                        for j0 in range(1, k + 1):
                            first = ' '.join([NAME] + [f'{opers[j - 1]} {parts[j]}' for j in range(1, j0)])
                            pre = [f'{NAME} = {prev.group(3).strip()};']
                            pre += [f'{NAME} = {first};'] if j0 > 1 else []
                            pre += [f'{NAME} {opers[j - 1]}= {parts[j]};' for j in range(j0, k)]
                            saved = lines[i - 1]
                            lines[i - 1] = ind_s + pre[0]
                            try:
                                yield from emit(i, ind_s, pre[1:], f'{ind_s}{lhs} = {NAME}{rest};', ty)
                            finally:
                                lines[i - 1] = saved
        spans = list(groups(e))
        if not is_if:
            parts, opers = top_split(e, '+-')
            pos = 0
            for part in parts:
                at = e.index(part, pos)
                pos = at + len(part)
                if len(parts) > 1 and len(top_split(part, '*/')[0]) > 1:
                    spans.append((at, at + len(part)))
        # parenthesized groups, call arguments and product terms
        for a, b in spans:
            sub = e[a:b]
            for ty in tys:
                ne = e[:a] + NAME + e[b:]
                if wrap is not None:
                    new = f'{ind_s}{wrap}{ne};'
                else:
                    new = f'{ind_s}if ({ne}) {{' if is_if else f'{ind_s}{lhs} = {ne};'
                yield from emit(i, ind_s, [f'{NAME} = {sub};'], new, ty)
                parts, opers = top_split(sub, '+-')
                for j0 in range(1, len(parts)):
                    first = ' '.join([parts[0]] + [f'{opers[j - 1]} {parts[j]}' for j in range(1, j0)])
                    pre = [f'{NAME} = {first};'] + [f'{NAME} {opers[j - 1]}= {parts[j]};' for j in range(j0, len(parts))]
                    yield from emit(i, ind_s, pre, new, ty)


def run(func, pool, workers, equiv=False):
    unit_name = ls.unit_of(func)
    with Engine(project=ROOT) as engine:
        src_path = Unit(engine, unit_name).info['source']
    text = open(os.path.join(ROOT, src_path), encoding='utf-8').read()
    a, b = ls.function_span(text, func)
    base_fn = text[a:b]
    cands = [('base', base_fn, text)] + [(nm, f, text[:a] + f + text[b:]) for nm, f in candidates(base_fn)]
    # the same inside every static inline helper of the unit that FUNC reaches
    defs = {h[0]: h for h in ls.inline_helpers(text)}
    for h in sorted(ls.called_helpers(base_fn, {k: text[v[1]:v[2]] for k, v in defs.items()})):
        if h in defs and h != func:
            _, ha, hb, _, _ = defs[h]
            for nm, f in candidates(text[ha:hb]):
                cands.append((f'{h}:{nm}', f, text[:ha] + f + text[hb:]))
    jobs = [(nm, t, src_path, func) for nm, f, t in cands]
    scores = dict(pool[unit_name].map(ls._score, jobs, chunksize=4))
    base = scores['base']
    wins = sorted((s, nm, t) for nm, f, t in cands[1:]
                  if (s := scores.get(nm)) is not None and base is not None and s < base)
    if equiv and wins:
        from _env import asm_equivalent
        with Engine(project=ROOT) as engine:
            unit = Unit(engine, unit_name)
            wins = [w for w in wins if asm_equivalent(unit, src_path, w[2], func)]
    return unit_name, base, len(cands) - 1, wins, text


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('funcs', nargs='+')
    ap.add_argument('--workers', type=int, default=max(1, (os.cpu_count() or 2)))
    ap.add_argument('--out')
    ap.add_argument('--equiv', action='store_true', help='report only wins that pass tools/asm_equiv.py')
    args = ap.parse_args()
    import difflib
    report = []
    pools = {}

    class Pools(dict):
        def __missing__(self, unit_name):
            for p in self.values():
                p.close()
            self.clear()
            p = mp.Pool(args.workers, initializer=ls._init, initargs=(unit_name,))
            self[unit_name] = p
            return p
    pools = Pools()
    for func in args.funcs:
        unit_name, base, count, wins, base_text = run(func, pools, args.workers, args.equiv)
        best = wins[0][0] if wins else None
        print(f'{func}: base {base}, {count} variants, best {best if wins else "-"}', flush=True)
        if wins:
            report.append(f'## {func} ({unit_name}): {base} -> {best}\n')
            seen = set()
            for s, nm, f in wins[:4]:
                d = ''.join(difflib.unified_diff(base_text.splitlines(True), f.splitlines(True), n=1))
                if d in seen:
                    continue
                seen.add(d)
                report.append(f'differing {s} ({nm})\n\n```diff\n{d}```\n')
    for p in pools.values():
        p.close()
    if args.out:
        with open(args.out, 'w', encoding='utf-8', newline='\n') as fh:
            fh.write('# name_subexpr: named-intermediate lever\n\n' + ('\n'.join(report) or 'No wins.\n'))


if __name__ == '__main__':
    main()
