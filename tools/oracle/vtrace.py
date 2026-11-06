#!/usr/bin/env python3
"""For each source variant: its score, the registers that differ from
retail (trace.target), and when some do, the renumberings that would fix
them (trace.search: single changes, and EXACT orders).

    MWCC_ORACLE_ROOT=... python tools/oracle/vtrace.py main/game/CourseMesh BuildCourseMeshNode variants.py [GPR] [FPR]
"""
import sys

from _env import differing, Engine, Trace, Unit, apply_edits, load_variants, unit_source, ROOT

unit_name, function, vfile = sys.argv[1:4]
classes = sys.argv[4:] or ['GPR', 'FPR']

with Engine(project=ROOT) as engine:
    unit = Unit(engine, unit_name)
    src, text = unit_source(unit)
    for name, edits in load_variants(vfile).items():
        t = apply_edits(text, edits, name)
        print(f'######## {name}')
        score = unit.score({src: t}, symbols=[function], rows=True)
        if not score.get('score'):
            print('   compile:', str(score.get('compile', {}).get('console'))[:1500])
            continue
        f = score['score']['functions'][0]
        print(f"   score: {f['match_percent']:.2f}% differing {differing(f)}")
        trace = Trace(engine, unit, files={src: t}, function=function)
        for cls in classes:
            tg = trace.target(function, cls, text=True)
            lines = [l for l in tg.get('text', []) if 'pairing' not in l]
            print('\n'.join(lines[:14]))
            if any(' wrong:' in l and ' 0 wrong' not in l for l in lines):
                s = trace.search(function, cls, text=True, iterations=8000)
                keep = [l for l in s.get('text', []) if 'wrong: number' in l or 'EXACT' in l
                        or l.startswith('      number') or 'numbered, lowest' in l]
                print('\n'.join(keep[:12]))
        sys.stdout.flush()
