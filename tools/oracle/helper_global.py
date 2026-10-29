#!/usr/bin/env python3
"""Score another declaration order of a shared inline helper across the whole game.

    python tools/oracle/helper_global.py HELPER PERM [--file include/game/PsVec.h]

PERM names the new order of the helper's declarations by their current
indexes (`02134`: the 1st, 3rd, 2nd, 4th, 5th). When inline_decls.py finds
a per-call-site copy that wins, try its order on the shared helper itself:
526d37c found that CrossVec's own order was wrong and fixed five functions
at once (AimLevelPlayerAlongDirection, BuildBasisFromDirection,
CommitSwingHitReaction, StepRailRide, StartArcChaseCamera). This rewrites
the helper in place, rebuilds every object (`ninja`, which regenerates
report.json), prints each function whose match changed, then restores the
file and rebuilds again. Needs no oracle.
"""
import argparse
import json
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
ROOT = os.path.dirname(os.path.dirname(HERE))

ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
ap.add_argument('helper')
ap.add_argument('perm')
ap.add_argument('--file', default='include/game/PsVec.h')
a = ap.parse_args()

import inline_decls_lib as lib  # noqa: E402


def scores():
    subprocess.run(['ninja'], cwd=ROOT, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    report = json.load(open(os.path.join(ROOT, 'build/GKREB2/report.json'), encoding='utf-8'))
    return {f['name']: f.get('fuzzy_match_percent', 0) for u in report['units'] for f in u.get('functions', [])}


path = os.path.join(ROOT, a.file)
text = open(path, encoding='utf-8').read()
m = re.search(lib.DEF(a.helper), text, re.M)
if not m:
    sys.exit(f'{a.helper}: no inline definition in {a.file}')
s, e = lib.body_span(text, m.start())
defn = text[s:e]
lines, run = lib.decl_lines(defn)
perm = [int(c) for c in a.perm]
if sorted(perm) != list(range(len(run))):
    sys.exit(f'{a.helper} has {len(run)} declarations: {[lines[i].strip() for i in run]}')
new = lines[:]
for slot, j in zip(run, perm):
    new[slot] = lines[run[j]]
before = scores()
try:
    open(path, 'w', encoding='utf-8').write(text[:s] + ''.join(new) + text[e:])
    after = scores()
finally:
    open(path, 'w', encoding='utf-8').write(text)
    scores()
better = sorted((n, before.get(n, 0), p) for n, p in after.items() if p > before.get(n, 0))
worse = sorted((n, before.get(n, 0), p) for n, p in after.items() if p < before.get(n, 0))
print(f'{a.helper} as {[lines[run[j]].strip() for j in perm]}: {len(better)} better, {len(worse)} worse')
for n, b, p in better:
    print(f'   + {n}: {b:.2f} -> {p:.2f}')
for n, b, p in worse:
    print(f'   - {n}: {b:.2f} -> {p:.2f}')
