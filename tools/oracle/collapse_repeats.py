#!/usr/bin/env python3
"""Find code a source file writes more than once and try it as one shared
static inline helper: every copy replaced by a call, scored on every function
of the unit. A group that leaves every function as good or better is a
cleanup to land (after a person names the helper and checks it reads
naturally); one that makes a function worse is what retail wrote inline.

    MWCC_ORACLE_ROOT=... python tools/oracle/collapse_repeats.py src/game/File.c [...]
        [--queue handoffs/sweeps/queue.txt] [--min 3] [--workers N] [--out DIR]

Copies are runs of at least --min consecutive statements of one block that
are the same once locals and constants are renamed away (find_shared_code's
normalisation). Where the copies differ (a constant, a different variable,
or with --exprs a whole call argument, typed from the callee's prototype)
the helper takes a parameter; a caller variable the run reads becomes a
parameter of its own type; the run's own declarations stay its locals.
Skipped, as they would need more than a call: runs that assign a caller
variable or take its address, read a struct local by value, or return,
goto, break or continue out of themselves.

For each group the report gives the scores and the helper, and DIR/<n>.py
holds the edit as a variant file (multiscore / apply by hand).
"""
import argparse
import collections
import json
import multiprocessing as mp
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lever_sweep as L  # noqa: E402
from _env import Engine, Unit, ROOT  # noqa: E402

MAX_PARAMS = 4  # most parameters a helper may take (--max-params)
TOK = re.compile(r'0x[0-9A-Fa-f]+[uUlL]*|\d+\.\d*(?:e[-+]?\d+)?f?|\d+[uUlL]*|[A-Za-z_]\w*|->|\+\+|--|<<=|>>=|<<|>>'
                 r'|[-+*/%&|^!=<>]=|&&|\|\||\S')
SCALAR_RE = re.compile(r'^(?:const )?(?:unsigned |signed )?\w+(?: \*+| ?\*+)?$')


def kind(tok, prev, nxt):
    """'V' for a local-like identifier, 'N' for a number, else None (kept)."""
    if re.match(r'\d|0x', tok):
        return 'N'
    if re.match(r'[A-Za-z_]\w*$', tok) and tok not in L.KEYWORDS and prev not in ('.', '->') and nxt != '(' \
            and not tok.startswith(('g_', 'k')) and not re.match(r'[A-Z]', tok) and tok not in L.SCALARS \
            and tok not in ('NULL', 'TRUE', 'FALSE', 'void', 'struct', 'union', 'const', 'static', 'unsigned',
                            'signed', 'inline'):
        return 'V'
    return None


def tokens(text):
    """[(token, start, end, kind)] of comment-free text."""
    toks = [(m.group(0), m.start(), m.end()) for m in TOK.finditer(text)]
    out = []
    for i, (t, a, b) in enumerate(toks):
        prev = toks[i - 1][0] if i else ''
        nxt = toks[i + 1][0] if i + 1 < len(toks) else ''
        out.append((t, a, b, kind(t, prev, nxt)))
    return out


def norm(toks):
    return ' '.join(k or t for t, _, _, k in toks)


def call_args(toks):
    """(callee, argument index, first token, end token) of every argument of
    every outermost call in toks (a call nested in an argument is part of it)."""
    out = []
    i = 0
    while i < len(toks):
        t = toks[i][0]
        if re.match(r'[A-Za-z_]\w*$', t) and t not in L.KEYWORDS and i + 1 < len(toks) and toks[i + 1][0] == '(':
            depth, j, start, arg = 0, i + 1, i + 2, 0
            while j < len(toks):
                c = toks[j][0]
                if c in '([':
                    depth += 1
                elif c in ')]':
                    depth -= 1
                    if depth == 0:
                        if j > start:
                            out.append((t, arg, start, j))
                        break
                elif c == ',' and depth == 1:
                    out.append((t, arg, start, j))
                    arg += 1
                    start = j + 1
                j += 1
            i = j + 1
            continue
        i += 1
    return out


def skeleton(toks):
    """norm() with every outermost call argument as `E`: copies that differ
    only inside arguments share it."""
    spans = {a: b for _, _, a, b in call_args(toks)}
    out, i = [], 0
    while i < len(toks):
        if i in spans:
            out.append('E')
            i = spans[i]
            continue
        out.append(toks[i][3] or toks[i][0])
        i += 1
    return ' '.join(out)


def items_of(toks, slots):
    """The copy's tokens with each argument span in `slots` as one item."""
    spans = {a: b for a, b in slots}
    out, i = [], 0
    while i < len(toks):
        if i in spans:
            b = spans[i]
            out.append(('E', toks[i][1], toks[b - 1][2], 'E'))
            i = b
            continue
        out.append(toks[i])
        i += 1
    return out


_protos = {}


def arg_type(fname, idx):
    """The declared type of argument idx of fname, from its prototype."""
    if fname not in _protos:
        m = None
        for t in (L.UNIT_TEXT, L.header_text()):
            m = re.search(r'^[ \t]*(?:(?:extern|static|inline)\s+)*[A-Za-z_][\w \t]*?[\s\*]+'
                          + re.escape(fname) + r'\s*\(([^()]*)\)\s*[;{]', t, re.M)
            if m:
                break
        ps = [p.strip() for p in m.group(1).split(',')] if m else None
        _protos[fname] = ps
    ps = _protos[fname]
    if not ps or idx >= len(ps) or '...' in ps:
        return None
    p = re.sub(r'\b(const|volatile|register)\b\s*', '', ps[idx]).strip()
    mm = re.match(r'^(.*?[\s\*])([A-Za-z_]\w*)(\[\])?$', p)
    t = (mm.group(1).strip() + (' *' if mm.group(3) else '')) if mm else p
    return re.sub(r'\s*\*', ' *', t).replace(' * *', ' **').strip()


def function_infos(text):
    """Each function of the file: (name, first line, body line range, lines,
    code lines, known types, blocks of statements)."""
    lines = text.split('\n')
    code = L.code_lines(lines)
    out = []
    for m in re.finditer(r'^[A-Za-z_][^\n;=]*?\b([A-Za-z_]\w*)\(([^;{]*?)\)\s*\{\n', text, re.M):
        name = m.group(1)
        if name in L.KEYWORDS:
            continue
        h = text.count('\n', 0, m.start())
        body = text.count('\n', 0, m.end() - 1)
        try:
            end = next(j for j in range(body + 1, len(lines)) if lines[j].rstrip() == '}')
        except StopIteration:
            continue
        known = {}
        for p in m.group(2).split(','):
            mm = re.match(r'^\s*(.*?[\s\*])([A-Za-z_]\w*)\s*$', p)
            if mm and mm.group(2) != 'void':
                known[mm.group(2)] = mm.group(1).strip()
        arrays = set()
        for j in range(body + 1, end):
            d = L.is_decl(code[j])
            if d and d.group(3) not in known:
                t = d.group(2).strip()
                dims = re.findall(r'\[[^\]]*\]', d.group(4) or '')
                # an array decays to a pointer to its first element: T (*v)[N]... for more dimensions
                known[d.group(3)] = (t + ' (*@)' + ''.join(dims[1:])) if len(dims) > 1 else ((t + ' *') if dims else t)
                if d.group(4):
                    arrays.add(d.group(3))
        blocks = []

        def collect(a, b):
            st = L.parse_stmts(code, a, b)
            blocks.append(st)
            for s in st:
                for x, y in s[3]:
                    collect(x, y)
        collect(body + 1, end)
        out.append(dict(name=name, head=h, body=body, end=end, known=known, arrays=arrays, blocks=blocks))
    return lines, code, out


def find_groups(text, min_len, only=None, exprs=False):
    lines, code, fns = function_infos(text)
    occ = collections.defaultdict(list)
    for fi, f in enumerate(fns):
        for st in f['blocks']:
            for s0 in range(len(st)):
                if st[s0][2] == 'label':
                    continue
                n_real = 0
                for s1 in range(s0, len(st)):
                    if st[s1][2] == 'label':
                        break
                    if st[s1][2] != 'decl':
                        n_real += 1
                    if s1 - s0 + 1 < min_len or n_real == 0 or st[s1][2] == 'decl':
                        continue
                    a, b = st[s0][0], st[s1][1]
                    rtext = '\n'.join(code[a:b + 1])
                    toks = tokens(rtext)
                    occ[norm(toks)].append((fi, a, b, s1 - s0 + 1))
                    if exprs:
                        occ['E:' + skeleton(toks)].append((fi, a, b, s1 - s0 + 1))
    groups, seen = [], set()
    for key, oc in occ.items():
        # distinct, non-overlapping copies
        oc = sorted(set(oc))
        keep = []
        for o in oc:
            if all(o[0] != k[0] or o[2] < k[1] or o[1] > k[2] for k in keep):
                keep.append(o)
        if len(keep) < 2:
            continue
        if only and not any(fns[o[0]]['name'] in only for o in keep):
            continue
        if tuple(keep) in seen:
            continue  # the skeleton found the same copies as the exact key
        seen.add(tuple(keep))
        groups.append((key, keep))
    # keep maximal groups: drop one whose every copy sits inside a longer group's copies
    groups.sort(key=lambda g: -(g[1][0][2] - g[1][0][1]))
    final = []
    for key, oc in groups:
        covered = any(len(oc2) >= len(oc) and all(any(o[0] == p[0] and p[1] <= o[1] and o[2] <= p[2] for p in oc2)
                                                     for o in oc) for _, oc2 in final)
        if not covered:
            final.append((key, oc))
    return lines, code, fns, final


def literal_type(t):
    if re.match(r'\d+\.\d*(?:e[-+]?\d+)?f$', t):
        return 'f32'
    if re.match(r'\d+\.\d*', t):
        return 'f64'
    return 's32'


def build(lines, code, fns, oc, num):
    """The helper text and per-copy replacement, or (None, reason)."""
    texts = ['\n'.join(code[a:b + 1]) for _, a, b, _ in oc]
    toks = [tokens(t) for t in texts]
    for fi, a, b, _ in oc:
        if not L.jumps_ok(lines, code, a, b):
            return None, 'jumps out'
    # names the copies declare themselves stay locals
    own = [{m.group(3) for m in (L.is_decl(code[j]) for j in range(a, b + 1)) if m} for _, a, b, _ in oc]
    # ...and must not be read after the copy (the helper would drop their values)
    for c, (fi, a, b, _) in enumerate(oc):
        top = {m.group(3) for m in (L.is_decl(code[j]) for j in range(a, b + 1)
                                    if L.indent(lines[j]) == L.indent(lines[a])) if m}
        rest = '\n'.join(code[b + 1:fns[fi]['end']])
        live = [v for v in top if L.uses(rest, v)]
        if live:
            return None, f'{", ".join(live)}: used after the copy'
    # call arguments that differ between the copies become whole parameters
    review = []
    if len({norm(t) for t in toks}) > 1:
        args = [call_args(t) for t in toks]
        if len({len(a) for a in args}) != 1 or any([(x[0], x[1]) for x in a] != [(x[0], x[1]) for x in args[0]] for a in args):
            return None, 'calls differ'
        slots = [[] for _ in toks]
        for k in range(len(args[0])):
            spans = [norm(toks[c][a[k][2]:a[k][3]]) for c, a in enumerate(args)]
            if len(set(spans)) == 1:
                continue
            for c, a in enumerate(args):
                slots[c].append((a[k][2], a[k][3]))
        items = [items_of(t, s) for t, s in zip(toks, slots)]
        callee = [(x[0], x[1]) for x in args[0] if (x[2], x[3]) in set(slots[0])]
        if len({len(x) for x in items}) != 1 or len({norm(x) for x in items}) != 1:
            return None, 'copies do not line up'
    else:
        items, callee = toks, []
    n = len(items[0])
    params = []          # (name, type, [arg per copy])
    slot_of = {}         # (tuple of values) -> param index
    subst = {}           # item index in copy 0 -> param name
    e_seen = exprs = 0
    for i in range(n):
        k = items[0][i][3]
        if k == 'E':
            vals = tuple(texts[c][items[c][i][1]:items[c][i][2]].strip() for c in range(len(oc)))
            fname, aidx = callee[e_seen]
            e_seen += 1
            typ = arg_type(fname, aidx)
            if typ is None:
                return None, f'{fname}: no prototype for argument {aidx}'
            for c, v in enumerate(vals):
                if re.search(r'(?<!sizeof)\b[A-Za-z_]\w*\s*\(', v):
                    return None, f'{v}: an argument that calls'
                names = L.idents(v)
                if names & own[c]:
                    return None, f'{v}: uses a local of the run'
                before = texts[c][:items[c][i][1]]
                for nm in names:
                    if re.search(r'(?<![\w.>])' + re.escape(nm) + L.ASSIGN, before) or \
                            re.search(r'(\+\+|--)\s*' + re.escape(nm) + r'\b', before) or L.addr_taken(before, nm):
                        return None, f'{v}: {nm} is written earlier in the run'
                if re.search(r'->|\[|\*', v) and re.search(r'\b[A-Za-z_]\w*\s*\(', before):
                    review.append(v)
            if all(re.match(r'^[A-Z][A-Z0-9_]*$', v) for v in vals):
                return None, f'{"/".join(vals)}: different named constants (a different meaning)'
            if vals not in slot_of:
                exprs += 1
                if exprs > 2 or len(params) >= MAX_PARAMS:
                    return None, 'too many parameters to read naturally'
                pname = f'arg{len([p for p in params if p[0].startswith("arg")])}'
                slot_of[vals] = len(params)
                params.append((pname, typ, list(vals)))
            subst[i] = params[slot_of[vals]][0]
            continue
        vals = tuple(it[i][0] for it in items)
        if k is None:
            continue
        if k == 'V' and all(v in own[c] for c, v in enumerate(vals)):
            if len(set(vals)) != 1:
                return None, 'locals named differently'
            continue
        if k == 'V':
            types = []
            for c, v in enumerate(vals):
                f = fns[oc[c][0]]
                if v not in f['known']:
                    return None, f'{v}: not a local or parameter'
                types.append(f['known'][v])
                body = texts[c]
                if re.search(r'(?<![\w.>])' + re.escape(v) + L.ASSIGN, body) or \
                        re.search(r'(\+\+|--)\s*' + re.escape(v) + r'\b', body) or L.addr_taken(body, v):
                    return None, f'{v}: assigned or address taken'
                if not (types[-1].endswith('*') or '@' in types[-1] or types[-1] in L.SCALARS) or v in f['arrays']:
                    if v not in f['arrays']:
                        return None, f'{v}: a struct by value'
            if len(set(types)) != 1:
                return None, f'{vals}: types differ'
            typ = types[0]
        else:
            if len(set(vals)) == 1:
                continue  # the same constant in every copy stays in the helper
            typ = literal_type(vals[0]) if all(literal_type(v) == literal_type(vals[0]) for v in vals) else None
            if typ is None:
                return None, 'constants of different types'
        if vals not in slot_of:
            if len(params) >= MAX_PARAMS:
                return None, 'too many parameters to read naturally'
            pname = vals[0] if k == 'V' and len(set(vals)) == 1 else \
                (vals[0] if k == 'V' else f'arg{len([p for p in params if p[0].startswith("arg")])}')
            while pname in [p[0] for p in params]:
                pname += '_'
            slot_of[vals] = len(params)
            params.append((pname, typ, list(vals)))
        subst[i] = params[slot_of[vals]][0]
    # helper body: copy 0's text with the parameter slots renamed
    body = texts[0]
    for i in sorted(subst, reverse=True):
        _, a, b, _ = items[0][i]
        body = body[:a] + subst[i] + body[b:]
    ind = L.indent(lines[oc[0][1]])
    hb = [x[ind - 4:] if x.startswith(' ' * (ind - 4)) else x for x in body.split('\n')]
    hname = f'SharedBlock{num}'
    sig = ', '.join(t.replace('@', p) if '@' in t else f'{t}{"" if t.endswith("*") else " "}{p}'
                    for p, t, _ in params) or 'void'
    note = f' REVIEW: evaluated before the run\'s calls: {"; ".join(sorted(set(review)))}.' if review else ''
    helper = [f'/* TODO: name and describe ({len(oc)} copies).{note} */', f'static inline void {hname}({sig}) {{'] + hb + ['}', '']
    calls = [f'{" " * L.indent(lines[a])}{hname}({", ".join(p[2][c] for p in params)});'
             for c, (_, a, _, _) in enumerate(oc)]
    PARAMS[hname] = params
    return (hname, helper, calls), None


PARAMS = {}  # helper name -> its (name, type, [argument per copy]) parameters


def existing_call(lines, code, fns, oc, hname):
    """When one copy is the whole body of a void function whose parameters are
    exactly that copy's free variables, that function already is the helper:
    (its name, the copy's index, a call for each other copy), else None."""
    params = PARAMS.get(hname) or []
    for c, (fi, a, b, _) in enumerate(oc):
        f = fns[fi]
        if any(code[j].strip() for j in list(range(f['body'] + 1, a)) + list(range(b + 1, f['end']))):
            continue
        head = ' '.join(code[f['head']:f['body'] + 1])
        if not re.match(r'^\s*(?:static\s+)?void\s+' + re.escape(f['name']) + r'\s*\(', head):
            continue
        sig = head[head.index('(') + 1:head.index(')')]
        names = [] if sig.strip() in ('', 'void') else \
            [re.match(r'^.*?([A-Za-z_]\w*)\s*$', p).group(1) for p in sig.split(',')]
        if sorted(p[2][c] for p in params) != sorted(names) or len(params) != len(names):
            continue
        by_name = {p[2][c]: p for p in params}
        calls = {}
        for d, (_, a2, _, _) in enumerate(oc):
            if d != c:
                calls[d] = f'{" " * L.indent(lines[a2])}{f["name"]}({", ".join(by_name[n][2][d] for n in names)});'
        return f['name'], c, calls
    return None


def apply(text, lines, fns, oc, helper, calls):
    new = list(lines)
    for (fi, a, b, _), call in sorted(zip(oc, calls), key=lambda x: -x[0][1]):
        new[a:b + 1] = [call]
    first = min(fns[o[0]]['head'] for o in oc)
    # before the first user's doc comment
    at = first
    while at > 0 and (new[at - 1].startswith((' *', '/*', '*/')) or new[at - 1].rstrip().endswith('*/')):
        at -= 1
    return '\n'.join(new[:at] + helper + new[at:])


_unit = None


def _init(unit_name):
    global _unit
    eng = Engine(project=ROOT).__enter__()
    _unit = Unit(eng, unit_name)


def _score(job):
    name, text, src, names = job
    try:
        sc = _unit.score({src: text}, symbols=names, rows=True)
        return name, {x['name']: x['stats'].get('differing') for x in (sc.get('score') or {}).get('functions', [])}
    except Exception:
        return name, None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('files', nargs='*')
    ap.add_argument('--queue', help='also every source file of the functions listed in this queue')
    ap.add_argument('--min', type=int, default=3, help='fewest statements in a copy')
    ap.add_argument('--exprs', action='store_true',
                    help='also copies that differ inside call arguments (each such argument a parameter)')
    ap.add_argument('--workers', type=int, default=max(1, min(16, (os.cpu_count() or 2) - 2)))
    ap.add_argument('--out', default=os.path.join(ROOT, 'build', 'collapse'))
    ap.add_argument('--max-params', type=int, default=MAX_PARAMS, help='most parameters a helper may take')
    args = ap.parse_args()
    globals()['MAX_PARAMS'] = args.max_params
    rep = json.load(open(os.path.join(ROOT, 'build/GKREB2/report.json'), encoding='utf-8'))
    unit_of_src, names_of = {}, {}
    for u in rep['units']:
        src = 'src/' + u['name'].split('/', 1)[1] + '.c'
        unit_of_src[src] = u['name']
        names_of[u['name']] = [f['name'] for f in u.get('functions', [])]
    files = [f.replace('\\', '/') for f in args.files]
    only = None
    if args.queue:
        unit_of_fn = {f: u['name'] for u in rep['units'] for f in names_of[u['name']]}
        q = [l.split('#')[0].strip() for l in open(os.path.join(ROOT, args.queue), encoding='utf-8')]
        q = [x for x in q if x]
        only = set(q)
        for fn in q:
            s = 'src/' + unit_of_fn[fn].split('/', 1)[1] + '.c'
            if s not in files:
                files.append(s)
    os.makedirs(args.out, exist_ok=True)
    report = []
    num = 0
    for path in files:
        unit = unit_of_src.get(path)
        if unit is None:
            print(f'{path}: no unit in report.json')
            continue
        text = open(os.path.join(ROOT, path), encoding='utf-8').read()
        L.UNIT_TEXT = text
        lines, code, fns, groups = find_groups(text, args.min, only, args.exprs)
        jobs, built = [('base', text, path, names_of[unit])], {}
        for key, oc in groups:
            res, why = build(lines, code, fns, oc, num + 1)
            where = ', '.join(f'{fns[o[0]]["name"]}:{o[1] + 1}' for o in oc)
            if res is None:
                report.append(f'- {path}: {len(oc)} copies at {where}: skipped ({why})')
                continue
            num += 1
            hname, helper, calls = res
            new = apply(text, lines, fns, oc, helper, calls)
            built[hname] = (where, helper, text, new)
            jobs.append((hname, new, path, names_of[unit]))
            ex = existing_call(lines, code, fns, oc, hname)
            if ex:
                fname, keep, ecalls = ex
                nl = list(lines)
                for d, (fi, a, b, _) in sorted(enumerate(oc), key=lambda x: -x[1][1]):
                    if d != keep:
                        nl[a:b + 1] = [ecalls[d]]
                key2 = f'{hname}_call_{fname}'
                built[key2] = (where, [f'/* rule 2: call the existing {fname} at the other copies */'], text, '\n'.join(nl))
                jobs.append((key2, '\n'.join(nl), path, names_of[unit]))
        print(f'{path}: {len(groups)} groups, {len(jobs) - 1} to score', flush=True)
        if len(jobs) == 1:
            continue
        with mp.Pool(min(args.workers, len(jobs)), initializer=_init, initargs=(unit,)) as pool:
            scores = dict(pool.map(_score, jobs, chunksize=1))
        base = scores['base'] or {}
        for hname, (where, helper, old, new) in built.items():
            s = scores.get(hname)
            if s is None:
                report.append(f'- {path}: {hname} at {where}: does not compile')
                continue
            worse = {k: (base.get(k), v) for k, v in s.items() if v is None or (base.get(k) is not None and v > base[k])}
            better = {k: (base.get(k), v) for k, v in s.items() if v is not None and base.get(k) is not None and v < base[k]}
            verdict = 'BETTER' if better and not worse else ('NEUTRAL' if not worse else 'WORSE')
            vf = os.path.join(args.out, f'{hname}.py')
            with open(vf, 'w', encoding='utf-8') as fh:
                fh.write('VARIANTS = ' + repr({'base': [], hname: [(old, new)]}) + '\n')
            line = f'- {verdict} {path}: {hname} at {where}'
            if worse:
                line += f'; worse {worse}'
            if better:
                line += f'; better {better}'
            report.append(line + (f'\n\n```c\n' + '\n'.join(helper) + '```\n' if verdict != 'WORSE' else ''))
            print(line.split('\n')[0], flush=True)
    out = os.path.join(args.out, 'report.md')
    with open(out, 'w', encoding='utf-8', newline='\n') as fh:
        fh.write('# collapse_repeats\n\n' + '\n'.join(report) + '\n')
    print(f'wrote {os.path.relpath(out, ROOT)}')


if __name__ == '__main__':
    main()
