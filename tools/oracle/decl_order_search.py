"""Search a function's local declaration order against the colouring replay.

    MWCC_ORACLE_ROOT=... python tools/oracle/decl_order_search.py FUNC [--class GPR|FPR ...]
        [--iters 20000] [--seeds 3] [--apply]

Named locals are numbered by declaration order (first declared highest; function
level above outer blocks above inner ones). Colouring hands registers out in
reverse number order, so the order of plain declarations picks registers without
changing any instruction. For each register class this reads the function-level
named locals' numbers (numbering.py), hill-climbs over permutations of them scored
by value_partition's exact replay of the compiler's colouring (thousands of orders
a second, nothing compiled), and writes the best order back into the source: each
moved declaration takes the line slot of the local whose number it got.

Declarations with an initializer, several declarators or an array stay where they
are (moving them moves code or memory). The result is compiled and rawdiffed; with
--apply the source keeps it only when the function's rawdiff drops and
tools/asm_equiv.py still proves it equivalent, else the original is restored.
For pointers the replay is not the whole story: declaration order can also change
the scheduling (GetConveyorBeltVelocity: 976 -> 978 instructions), which the
compile check catches.
"""
import argparse
import json
import os
import random
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import value_partition as vp  # noqa: E402
import lever_sweep as ls  # noqa: E402

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
DECL = re.compile(r'^(\s+)([A-Za-z_][\w ]*?[\w\*\s]*?)\b(\w+)\s*;\s*$')
FPTR = re.compile(r'^\s+[\w ]+\(\*(\w+)\)\[\d+\]\s*;\s*$')


def decl_name(line):
    """The declared name of a plain one-declarator, no-initializer, no-array declaration, else None."""
    if '=' in line or ',' in line or line.strip().startswith(('return', 'if', 'for', 'while', '/*', '*')):
        return None
    m = FPTR.match(line)
    if m:
        return m.group(1)
    if '[' in line or '(' in line:
        return None
    m = DECL.match(line)
    return m.group(3) if m else None


def function_span(text, func):
    m = re.search(r'^[^\n;{}]*\b%s\s*\([^)]*\)\s*\{' % re.escape(func), text, re.M)
    if not m:
        sys.exit(f'{func}: definition not found')
    a = m.end()
    lines, i, depth = [], a, 1
    while depth:
        c = text[i]
        depth += c == '{'
        depth -= c == '}'
        i += 1
    return a, i


def header_lines(text, func):
    """(start, end, lines) of the function's top-level declaration block."""
    a, b = function_span(text, func)
    body = text[a:b]
    lines = body.split('\n')
    hdr = []
    for ln in lines[1:]:
        if ln.strip() == '' or decl_name(ln) or re.match(r'^\s+[\w\(\)\*\[\] ,]+(=.*)?;\s*$', ln) and not re.search(r'\w\s*\(', ln.split('=')[0]):
            hdr.append(ln)
            continue
        break
    start = a + len(lines[0]) + 1
    return start, start + len('\n'.join(hdr)), hdr


def build(unit_obj, func):
    r = subprocess.run(['ninja', f'build/GKREB2/src/{unit_obj}.o'], cwd=ROOT, capture_output=True, text=True)
    if r.returncode:
        return None, False
    out = subprocess.run([sys.executable, 'tools/elfutil.py', 'rawdiff', f'build/GKREB2/obj/{unit_obj}.o',
                          f'build/GKREB2/src/{unit_obj}.o', func], cwd=ROOT, capture_output=True, text=True).stdout
    m = re.search(r'(\d+) real', out)
    n = 0 if 'IDENTICAL' in out.split('\n')[0] else (int(m.group(1)) if m else None)
    eq = subprocess.run([sys.executable, 'tools/asm_equiv.py', f'build/GKREB2/obj/{unit_obj}.o',
                         f'build/GKREB2/src/{unit_obj}.o', func], cwd=ROOT, capture_output=True, text=True).stdout
    return n, ('EQUIVALENT' in eq or 'IDENTICAL' in eq)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('func')
    ap.add_argument('--class', dest='classes', action='append')
    ap.add_argument('--iters', type=int, default=20000)
    ap.add_argument('--seeds', type=int, default=3)
    ap.add_argument('--apply', action='store_true')
    a = ap.parse_args()
    func = a.func
    unit_name = ls.unit_of(func)
    rep = json.load(open(os.path.join(ROOT, 'build/GKREB2/report.json'), encoding='utf-8'))
    unit_obj = unit_name.split('/', 1)[1]
    src = os.path.join(ROOT, 'src', unit_obj + '.c')
    original = open(src, encoding='utf-8', newline='').read()
    base_n, base_eq = build(unit_obj, func)
    print(f'{func}: base rawdiff {base_n} ({"equivalent" if base_eq else "not equivalent"})', flush=True)
    best_text, best_n = original, base_n
    for cls in a.classes or ['GPR', 'FPR']:
        text = best_text
        start, end, hdr = header_lines(text, func)
        slots = {decl_name(ln): i for i, ln in enumerate(hdr) if decl_name(ln)}
        lab = vp.labels(func, cls, source=None)
        num = {name: n for n, (kind, name, where, instr) in lab.items() if kind == 'local' and name in slots}
        if len(num) < 2:
            print(f'  {cls}: {len(num)} movable named locals, skipped')
            continue
        g, targets, split, info = vp.load(func, cls)
        names = sorted(num, key=lambda x: num[x])
        numbers = [num[x] for x in names]

        def wrong(perm):
            m = dict(zip(numbers, perm))
            h = g.copy()
            h.nodes = {m.get(n, n): {m.get(b, b) for b in s} for n, s in g.nodes.items()}
            h.cost = {m.get(n, n): c for n, c in g.cost.items()}
            t = {m.get(n, n): c for n, c in targets.items()}
            return sum(1 for n, c in h.colour().items() if n in t and t[n] != c)

        base_w = wrong(numbers)
        best = (base_w, list(numbers))
        for seed in range(a.seeds):
            rnd = random.Random(seed)
            cur = (base_w, list(numbers))
            for _ in range(a.iters):
                perm = list(cur[1])
                for _ in range(rnd.randint(1, 3)):
                    i, j = rnd.sample(range(len(perm)), 2)
                    perm[i], perm[j] = perm[j], perm[i]
                w = wrong(perm)
                if w <= cur[0]:
                    cur = (w, perm)
            if cur[0] < best[0]:
                best = cur
        print(f'  {cls}: {len(names)} locals, replay wrong {base_w} -> {best[0]}', flush=True)
        if best[0] >= base_w:
            continue
        # name X gets number best[1][k]; the slot of the local that had that number
        owner = {n: x for x, n in zip(names, numbers)}
        new_hdr = list(hdr)
        for x, newnum in zip(names, best[1]):
            new_hdr[slots[owner[newnum]]] = hdr[slots[x]]
        cand = text[:start] + '\n'.join(new_hdr) + text[end:]
        open(src, 'w', encoding='utf-8', newline='').write(cand)
        n, eq = build(unit_obj, func)
        print(f'  {cls}: compiled rawdiff {n} ({"equivalent" if eq else "NOT equivalent"})', flush=True)
        if n is not None and eq and (best_n is None or n < best_n):
            best_text, best_n = cand, n
    final = best_text if a.apply else original
    open(src, 'w', encoding='utf-8', newline='').write(final)
    build(unit_obj, func)
    print(f'{func}: best rawdiff {best_n}' + (' (applied)' if a.apply and best_text != original else ''))


if __name__ == '__main__':
    main()
