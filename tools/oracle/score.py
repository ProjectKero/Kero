#!/usr/bin/env python3
"""Score source variants with the oracle's in-process compile (about 0.4 s a
variant, no ninja): the differing-byte count of one function per variant.
Fast enough to sweep thousands of variants; check the best with equiv.py.

    MWCC_ORACLE_ROOT=... python tools/oracle/score.py main/game/Unit Func variants.py [NAME ...]
"""
import sys
import time

from _env import Engine, Unit, apply_edits, load_variants, unit_source, ROOT

unit_name, function, vfile = sys.argv[1:4]
names = sys.argv[4:]
with Engine(project=ROOT) as engine:
    unit = Unit(engine, unit_name)
    src, text = unit_source(unit)
    variants = load_variants(vfile)
    for name in names or list(variants):
        t0 = time.time()
        t = apply_edits(text, variants[name], name)
        sc = unit.score({src: t}, symbols=[function], rows=True)
        if not sc.get('score'):
            print(f'{name}: compile failed', flush=True)
            continue
        f = sc['score']['functions'][0]
        print(f"{name}: differing {f['stats'].get('differing')} ({time.time() - t0:.1f}s)", flush=True)
