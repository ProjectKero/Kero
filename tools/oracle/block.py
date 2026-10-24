#!/usr/bin/env python3
"""For each source variant: its score and one basic block's schedule,
before the allocation and (when the block gets the post-allocation pass)
after it, with the scheduler's reason for each pick.

    MWCC_ORACLE_ROOT=... python tools/oracle/block.py main/game/VsArena DrawVsArenaItemShop variants.py 13

Find the block number with dump.py's schedule view (grep the line).
"""
import sys

from _env import Engine, Unit, apply_edits, load_variants, unit_source, ROOT

unit_name, function, vfile = sys.argv[1:4]
block = sys.argv[4] if len(sys.argv) > 4 else '1'

with Engine(project=ROOT) as engine:
    unit = Unit(engine, unit_name)
    src, text = unit_source(unit)
    for name, edits in load_variants(vfile).items():
        t = apply_edits(text, edits, name)
        print(f'######## {name}')
        sc = unit.score({src: t}, symbols=[function], rows=True)
        if not sc.get('score'):
            print('   compile:', str(sc.get('compile', {}).get('console'))[:600])
            continue
        f = sc['score']['functions'][0]
        print(f"   score {f['match_percent']:.2f}% differing {f['stats'].get('differing')}")
        r = engine.call_one('oracle.trace', handle=unit.handle, files={src: t}, function=function,
                            views={'schedule': True, 'text': True})
        on = False
        for l in r.get('text', []):
            if l.startswith(f'-- block {block} ('):
                on = True
                print(l)
                continue
            if on and l.startswith('-- block '):
                on = False
            if on and l.lstrip().startswith(('cycle', 'over')):
                print('  ', l.strip())
        sys.stdout.flush()
