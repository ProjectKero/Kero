#!/usr/bin/env python3
"""Score hand-written variants with a compiler-internal metric (metrics.py)
as well as the differing count: the instrument for grinding a residual whose
cause is known. Prints, for each variant, the differing count and the
metric's distance for each target separately, then the smallest.

    MWCC_ORACLE_ROOT=... python tools/oracle/metric_score.py main/game/Unit Func variants.py 'cut:before=TEXT|none=TEXT' [NAME ...]

A target whose anchor text a variant no longer contains prints None.
"""
import os
import sys
import tempfile

from _env import Engine, Unit, apply_edits, differing as fn_differing, load_variants, unit_source, ROOT
import metrics

unit_name, func, vfile, spec = sys.argv[1:5]
names = sys.argv[5:]
metric = metrics.Metric(spec)
fd, scratch = tempfile.mkstemp(suffix='.c', prefix='metric_')
os.close(fd)
try:
    with Engine(project=ROOT) as engine:
        unit = Unit(engine, unit_name)
        src, text = unit_source(unit)
        variants = load_variants(vfile)
        for name in names or list(variants):
            try:
                t = apply_edits(text, variants[name], name)
            except Exception as e:  # an edit that does not apply
                print(f'{name}: edit failed: {str(e)[:120]}', flush=True)
                continue
            sc = unit.score({src: t}, symbols=[func], rows=True)
            if not sc.get('score'):
                print(f'{name}: compile failed', flush=True)
                continue
            differing = fn_differing(sc['score']['functions'][0])
            stmts = metrics.statement_counts(engine, unit.info, src, t, func, scratch)
            with open(scratch, encoding='utf-8') as fh:
                reduced = fh.read()
            per = [metrics.cut_distance(stmts, reduced, [target]) for target in metric.targets]
            found = [d for d in per if d is not None]
            print(f'{name}: differing {differing}, distances {per}, min {min(found) if found else None}', flush=True)
finally:
    os.remove(scratch)
