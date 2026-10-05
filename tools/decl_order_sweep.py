"""Tries the orderings of a function's leading local declarations and reports
which one compiles closest to retail.

MWCC numbers saved registers (and places stack locals) in the order the
locals are declared, so a register-numbering-only residual can often be closed
by reordering them. This compiles scratch copies only (build/scratch/decl_sweep)
and never touches the source tree unless --apply is given.

usage: python tools/decl_order_sweep.py <unit> <function> [--apply] [--max N]
       <unit> is the source path under src/game without ".c" (OrbitRing), the
       function a definition in it. Declarations with an initializer are kept
       where they are unless the initializer mentions no other local.
"""
import itertools
import math
import os
import random
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)


def compile_command(unit):
    obj = 'build/GKREB2/src/game/%s.o' % unit
    out = subprocess.run(['ninja', '-t', 'commands', obj], capture_output=True, text=True).stdout
    lines = [l for l in out.splitlines() if 'mwcceppc' in l]
    if not lines:
        sys.exit('no compile command for %s' % obj)
    return lines[-1]


def score(cmd_template, src_text, unit, func, tag):
    work = 'build/scratch/decl_sweep'
    os.makedirs(work + '/game', exist_ok=True)
    src = '%s/game/%s_%s.c' % (work, unit, tag)
    obj = '%s/game/%s_%s.o' % (work, unit, tag)
    open(src, 'w', newline='').write(src_text)
    cmd = cmd_template.replace('{SRC}', src).replace('{OBJ}', obj)
    r = subprocess.run(cmd, shell=True, capture_output=True, text=True)
    if not os.path.exists(obj):
        return None
    d = subprocess.run([sys.executable, 'tools/elfutil.py', 'diff', 'build/GKREB2/obj/game/%s.o' % unit, obj, func],
                       capture_output=True, text=True).stdout
    m = re.search(r'(\d+) mismatches', d)
    for p in (src, obj):
        try:
            os.remove(p)
        except OSError:
            pass
    if m:
        return int(m.group(1))
    return 0 if 'IDENTICAL' in d or 'identical' in d else None


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    unit, func = args[0], args[1]
    apply_best = '--apply' in sys.argv
    cap = 120
    if '--max' in sys.argv:
        cap = int(sys.argv[sys.argv.index('--max') + 1])
    path = 'src/game/%s.c' % unit
    raw = open(path, newline='').read()
    crlf = '\r\n' in raw
    text = raw.replace('\r\n', '\n')

    cmd = compile_command(unit)
    m = re.search(r'-c\s+(\S+)\s+-o\s+(\S+)', cmd)
    cmd_template = cmd.replace(m.group(1), '{SRC}', 1).replace(m.group(2), '{OBJ}', 1)

    fm = re.search(r'^[A-Za-z_][^\n;{}]*\b%s\([^)]*\)\s*\{\n' % re.escape(func), text, re.M)
    if not fm:
        sys.exit('function %s not found in %s' % (func, path))
    body_start = fm.end()
    lines = text[body_start:].split('\n')
    pat = re.compile(r'^    [A-Za-z_][\w \*]*?(\w+)(\[[^\]]*\])?( = [^;]+)?;$')
    run = []
    for i, l in enumerate(lines):
        mm = pat.match(l)
        if mm:
            run.append(i)
        else:
            break
    names = [pat.match(lines[i]).group(1) for i in run]
    # an initializer may not mention another local of the run
    keep = []
    for i, n in zip(run, names):
        mm = pat.match(lines[i])
        init = mm.group(3) or ''
        if any(re.search(r'%s' % re.escape(o), init) for o in names if o != n):
            break
        keep.append(i)
    run = keep
    if len(run) < 2:
        sys.exit('fewer than two reorderable leading declarations')
    block = [lines[i] for i in run]
    print('%d declarations: %s' % (len(block), [b.strip() for b in block]))

    def build(order):
        new = lines[:run[0]] + [block[k] for k in order] + lines[run[-1] + 1:]
        return text[:body_start] + '\n'.join(new)

    base = score(cmd_template, text, unit, func, 'base')
    print('baseline mismatches:', base)
    if math.factorial(len(block)) <= cap:
        perms = list(itertools.permutations(range(len(block))))
    else:
        # Too many to list (12 declarations are 479M orderings): draw `cap`
        # random ones instead.
        random.seed(1)
        perms = []
        for _ in range(cap):
            order = list(range(len(block)))
            random.shuffle(order)
            perms.append(tuple(order))
    best = (base if base is not None else 10 ** 9, tuple(range(len(block))))
    for n, order in enumerate(perms):
        s = score(cmd_template, build(order), unit, func, 'p')
        if s is not None and s < best[0]:
            best = (s, order)
            print('  better', s, [block[k].strip() for k in order], flush=True)
        if s == 0:
            break
    print('best', best[0], 'order', [block[k].strip() for k in best[1]])
    if apply_best and best[0] < (base if base is not None else 10 ** 9):
        out = build(best[1])
        open(path, 'w', newline='').write(out.replace('\n', '\r\n') if crlf else out)
        print('applied to', path)


main()
