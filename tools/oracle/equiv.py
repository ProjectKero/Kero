#!/usr/bin/env python3
"""Apply one source variant in a scratch worktree, build its object there,
and report rawdiff and asm_equiv against retail. The worktree's source is
restored afterwards. Needs no oracle: this is the real build.

    python tools/oracle/equiv.py WORKTREE variants.py VARIANT src/game/VsArena.c DrawVsArenaItemShop

WORKTREE is a git worktree of this repo with a configured build (never
the main checkout: its build is the one you land from).
"""
import os
import runpy
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
wt, vfile, vname, src, func = sys.argv[1:6]
wt = os.path.abspath(wt)
if os.path.realpath(wt) == os.path.realpath(ROOT):
    sys.exit('use a scratch worktree, not the main checkout')
unit = os.path.splitext(src[len('src/'):])[0]
path = os.path.join(wt, src)
orig = open(path, encoding='utf-8').read()
t = orig
for old, new in runpy.run_path(vfile)['VARIANTS'][vname]:
    if t.count(old) != 1:
        sys.exit(f'{t.count(old)} matches for {old[:60]!r}')
    t = t.replace(old, new)
try:
    open(path, 'w', encoding='utf-8', newline='\n').write(t)
    obj = f'build/GKREB2/src/{unit}.o'
    r = subprocess.run(['ninja', obj], cwd=wt, capture_output=True, text=True)
    if r.returncode:
        sys.exit('BUILD FAIL\n' + r.stdout[-2000:])
    retail = os.path.join(ROOT, f'build/GKREB2/obj/{unit}.o')
    ours = os.path.join(wt, obj)
    rd = subprocess.run([sys.executable, os.path.join(ROOT, 'tools/elfutil.py'), 'rawdiff', retail, ours, func],
                        capture_output=True, text=True).stdout.splitlines()
    print(rd[0] if rd else 'rawdiff: no output')
    eq = subprocess.run([sys.executable, os.path.join(ROOT, 'tools/asm_equiv.py'), retail, ours, func],
                        capture_output=True, text=True).stdout.splitlines()
    print('\n'.join(eq[:6]))
finally:
    open(path, 'w', encoding='utf-8', newline='\n').write(orig)
