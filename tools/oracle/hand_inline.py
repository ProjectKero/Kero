#!/usr/bin/env python3
"""The hand-inlined helper lever: one call of a paired-single asm helper
(PsVec.h, FastSqrt.h) written out in the caller, its `register` locals declared
among the caller's own locals, scored with the oracle.

    MWCC_ORACLE_ROOT=... python tools/oracle/hand_inline.py FUNC [FUNC ...] [--workers N] [--out FILE] [--all]

An inline's locals are labelled as `@` temporaries after the caller's named
locals, so no declaration order of the shared helper can number one of them
among the locals. Retail sometimes wrote the asm in the caller instead:
EvaluateLoopingCatmullRomSpline matched only with BlendVec4's asm written out
and `pxy, pz, accxy, accz` declared after its `b0..b3` (f562206).

For each statement `Helper(args);` or `x = Helper(args);` in FUNC, the asm
goes in place of the call; an argument that is a local or parameter is used
directly (its declaration gains `register`, which the asm needs), any other
argument goes through a new register local assigned just before the asm, and
a helper's `return r;` becomes `x = r;`. The helper's locals (and those
argument locals) are declared at every position of FUNC's top declaration
block, in every order of the helper's locals. Wins are checked with
tools/asm_equiv.py and only equivalent ones are reported unless --all. To land
one, keep the call under `#else` for the non-MWCC build, as
CatmullRomSpline.c does.

--macro instead writes the helper as a block at the call site (a statement
macro: its registers, and copies of non-variable arguments, are block locals),
the shape EvaluateLoopingCatmullRomSpline matched with (BLEND_VEC4, ace3bcb).
Over the other 93 functions under 100% neither mode found a win (2026-10-29).
"""
import argparse
import difflib
import itertools
import multiprocessing as mp
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lever_sweep as ls  # noqa: E402
from _env import Engine, Unit, ROOT, asm_equivalent  # noqa: E402

HEADERS = ['include/game/PsVec.h', 'include/game/FastSqrt.h']
DEF_RE = re.compile(r'^(?:PSVEC_INLINE|static inline)\s+([\w ]+?\**)\s*\b(\w+)\(([^)]*)\)\s*\{\n', re.M)
IDENT = re.compile(r'^[A-Za-z_]\w*$')


def asm_helpers():
    """{name: (return type, [(type, param)], [(type, local, init)], asm text, return var)}."""
    out = {}
    for h in HEADERS:
        text = open(os.path.join(ROOT, h), encoding='utf-8').read()
        for m in DEF_RE.finditer(text):
            end = text.find('\n}\n', m.end())
            body = text[m.end():end]
            if 'asm {' not in body:
                continue
            mw = body.split('#else')[0]
            params = []
            for p in m.group(3).split(','):
                p = re.sub(r'\bregister\s+', '', p.strip())
                pm = re.match(r'^(.*?)(\w+)$', p)
                if not pm:
                    break
                params.append((pm.group(1).strip(), pm.group(2)))
            else:
                locs = []
                for lm in re.finditer(r'^\s+register\s+([^;=,]*?)\s*\b(\w+)\s*(?:=\s*([^;]+))?;', mw, re.M):
                    for name in [lm.group(2)]:
                        locs.append((lm.group(1).strip(), name, lm.group(3)))
                for lm in re.finditer(r'^\s+register\s+(\w+)\s+(\w+(?:\s*,\s*\w+)+);', mw, re.M):
                    for name in [n.strip() for n in lm.group(2).split(',')]:
                        locs.append((lm.group(1), name, None))
                a = mw.index('asm {')
                close = mw.find('\n    }', a)
                if close < 0:
                    continue
                close += len('\n    }')
                ret = re.search(r'return\s+(\w+);', mw[close:])
                out[m.group(2)] = (m.group(1).strip(), params, locs, mw[a:close], ret.group(1) if ret else None)
    return out


def split_args(s):
    parts, depth, cur = [], 0, ''
    for c in s:
        if c in '([':
            depth += 1
        elif c in ')]':
            depth -= 1
        if c == ',' and depth == 0:
            parts.append(cur.strip())
            cur = ''
        else:
            cur += c
    parts.append(cur.strip())
    return parts


def make_register(fn, name):
    """fn with `name`'s declaration (a local or a parameter) given `register`; None if not found."""
    lines = fn.split('\n')
    head = lines[0]
    pm = re.search(r'([(,]\s*)((?:const\s+)?[\w ]+?\**\s*\b' + re.escape(name) + r')\s*(?=[,)])', head)
    if pm:
        if 'register' in pm.group(2):
            return fn
        lines[0] = head[:pm.start(2)] + 'register ' + head[pm.start(2):]
        return '\n'.join(lines)
    decl = re.compile(r'^(\s+)(?:const\s+)?(?:unsigned\s+|signed\s+|struct\s+)?([A-Za-z_]\w*)\s+'
                      r'(?:[\w\s*\[\],]*?[\s,*])?' + re.escape(name) + r'\s*(?:\[[^\]]*\])?\s*[,;=]')
    for i, l in enumerate(lines[1:], 1):
        d = decl.match(l)
        if d and d.group(2) not in ls.KEYWORDS and d.group(2) != 'return':
            if 'register' in l:
                return fn
            ind = d.group(1)
            lines[i] = ind + 'register ' + l[len(ind):]
            return '\n'.join(lines)
    return None


def candidates(fn, helpers, macro=False):
    lines = fn.split('\n')
    blocks = ls.decl_blocks(lines)
    top = blocks[0] if blocks and blocks[0][0] == 1 else [1]
    if not (blocks and blocks[0][0] == 1):
        top_positions = [1]
    else:
        top_positions = list(range(top[0], top[-1] + 2))
    words = set(re.findall(r'\b\w+\b', fn))
    n = 0
    for i, l in enumerate(lines):
        m = re.match(r'^(\s+)(?:([\w.\->\[\]]+)\s*=\s*)?(\w+)\((.*)\);\s*$', l)
        if not m or m.group(3) not in helpers:
            continue
        ind, lhs, hname, argtext = m.group(1), m.group(2), m.group(3), m.group(4)
        rtype, params, locs, asm, ret = helpers[hname]
        args = split_args(argtext)
        if len(args) != len(params) or (lhs and not ret):
            continue
        f = fn
        rename, pre, temps = {}, [], []
        ok = True
        for (ptype, pname), arg in zip(params, args):
            if IDENT.match(arg) and arg in words:
                g = make_register(f, arg)
                if g is not None:
                    f = g
                    rename[pname] = arg
                    continue
            tname = pname if pname not in words else pname + 'Arg'
            temps.append(f'register {ptype} {tname};' if not ptype.endswith('*') else f'register {ptype}{tname};')
            pre.append(f'{tname} = {arg};')
            rename[pname] = tname
        if not ok:
            continue
        lnames = []
        for ltype, lname, init in locs:
            nn = lname if lname not in words else lname + 'In'
            rename[lname] = nn
            lnames.append((ltype, nn, init))
        body = asm
        for old, new in rename.items():
            body = re.sub(r'(?<![\w.])' + re.escape(old) + r'\b', new, body)
        body = '\n'.join(ind + b[4:] if b.startswith('    ') else ind + b for b in body.split('\n'))
        inits = []
        for ltype, nn, init in lnames:
            if init:
                e = init
                for old, new in rename.items():
                    e = re.sub(r'(?<![\w.])' + re.escape(old) + r'\b', new, e)
                inits.append(f'{ind}{nn} = {e};')
        perms = list(itertools.permutations(lnames)) if len(lnames) <= 4 else [tuple(lnames)]
        if macro:
            # The helper as a statement macro: a block at the call site whose
            # register locals (and copies of non-variable arguments) are block
            # locals of FUNC.
            ib = ind + '    '
            body2 = '\n'.join('    ' + b for b in body.split('\n'))
            tdecl = [f'{ib}{t[:-1]} = {p.split(" = ", 1)[1]}' for t, p in zip(temps, pre)]
            for perm in perms:
                for tfirst in ([True, False] if tdecl else [True]):
                    ldecl = [f'{ib}register {t}{nn};' if t.endswith('*') else f'{ib}register {t} {nn};'
                             for t, nn, _ in perm]
                    decl = tdecl + ldecl if tfirst else ldecl + tdecl
                    stmt = [ind + '{'] + decl + ['    ' + x for x in inits] + [body2]
                    if lhs:
                        stmt.append(f'{ib}{lhs} = {rename.get(ret, ret)};')
                    stmt.append(ind + '}')
                    flines = f.split('\n')
                    flines[i] = '\n'.join(stmt)
                    n += 1
                    yield (f'{hname}@{i + 1}:macro:{"t" if tfirst else "l"}:{"".join(x[1][0] for x in perm)}#{n}',
                           '\n'.join(flines))
            continue
        stmt = [ind + p for p in pre] + inits + [body]
        if lhs:
            stmt.append(f'{ind}{lhs} = {rename.get(ret, ret)};')
        flines = f.split('\n')
        flines[i] = '\n'.join(stmt)
        for pos in top_positions:
            for perm in perms:
                decl = ['    ' + t for t in temps] + [
                    f'    register {t}{nn};' if t.endswith('*') else f'    register {t} {nn};' for t, nn, _ in perm]
                out = flines[:pos] + decl + flines[pos:]
                n += 1
                yield f'{hname}@{i + 1}:pos{pos}:{"".join(x[1][0] for x in perm)}#{n}', '\n'.join(out)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('funcs', nargs='+')
    ap.add_argument('--workers', type=int, default=max(1, os.cpu_count() or 2))
    ap.add_argument('--out')
    ap.add_argument('--macro', action='store_true', help='write the helper as a block (statement macro) at the call site')
    ap.add_argument('--all', action='store_true', help='report wins that fail asm_equiv too')
    args = ap.parse_args()
    helpers = asm_helpers()
    report = []
    pool, pool_unit = None, None
    for func in args.funcs:
        unit_name = ls.unit_of(func)
        if unit_name != pool_unit:
            if pool:
                pool.close()
            pool = mp.Pool(args.workers, initializer=ls._init, initargs=(unit_name,))
            pool_unit = unit_name
        with Engine(project=ROOT) as engine:
            src_path = Unit(engine, unit_name).info['source']
        text = open(os.path.join(ROOT, src_path), encoding='utf-8').read()
        a, b = ls.function_span(text, func)
        fn = text[a:b]
        cands = [('base', fn)] + list(candidates(fn, helpers, args.macro))
        jobs = [(nm, text[:a] + f + text[b:], src_path, func) for nm, f in cands]
        scores = dict(pool.map(ls._score, jobs, chunksize=4))
        base = scores['base']
        wins = sorted((s, nm, f) for nm, f in cands[1:] if (s := scores.get(nm)) is not None and base is not None
                      and s < base)
        if wins and not args.all:
            with Engine(project=ROOT) as engine:
                unit = Unit(engine, unit_name)
                kept = []
                for w in wins:
                    if asm_equivalent(unit, src_path, text[:a] + w[2] + text[b:], func):
                        kept.append(w)
                        if len(kept) >= 3:
                            break
                wins = kept
        print(f'{func}: base {base}, {len(cands) - 1} variants, best {wins[0][0] if wins else "-"}'
              f'{" " + wins[0][1] if wins else ""}', flush=True)
        if wins:
            report.append(f'## {func} ({unit_name}): {base} -> {wins[0][0]}\n')
            for s, nm, f in wins[:2]:
                d = ''.join(difflib.unified_diff(fn.splitlines(True), f.splitlines(True), n=1))
                report.append(f'differing {s} ({nm})\n\n```diff\n{d}```\n')
    if pool:
        pool.close()
    if args.out:
        with open(args.out, 'w', encoding='utf-8', newline='\n') as fh:
            fh.write('# hand_inline: asm helpers written out in the caller\n\n' + ('\n'.join(report) or 'No wins.\n'))


if __name__ == '__main__':
    main()
