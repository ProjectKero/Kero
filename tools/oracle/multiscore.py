#!/usr/bin/env python3
"""Score source variants on several functions at once, in parallel: one
oracle engine per worker, each taking every Nth variant. Prints one line a
variant, `name F1=differing F2=differing ...`, as they finish; a variant
whose edits do not apply or that fails to compile says so and the run goes
on. Score a matching sibling alongside the target to catch a shared helper
that breaks it.

    MWCC_ORACLE_ROOT=... python tools/oracle/multiscore.py main/game/Unit F1,F2 variants.py [-j 16] [NAME ...]

Sort the output with `sort -t= -k2 -n` (first function's count).
"""
import argparse
import multiprocessing
import sys

from _env import Engine, Unit, apply_edits, load_variants, unit_source, ROOT


def work(args):
    unit_name, funcs, vfile, names, out = args
    try:
        with Engine(project=ROOT) as engine:
            unit = Unit(engine, unit_name)
            src, text = unit_source(unit)
            variants = load_variants(vfile)
            for name in names:
                try:
                    t = apply_edits(text, variants[name], name)
                except BaseException as e:  # an edit that does not apply (apply_edits exits: SystemExit)
                    out.put('%s edit failed: %s' % (name, str(e)[:120]))
                    continue
                sc = unit.score({src: t}, symbols=funcs, rows=True)
                if not sc.get('score'):
                    out.put('%s compile failed: %s' % (name, str(sc.get('compile', {}).get('console'))[:200]))
                    continue
                out.put(name + ' ' + ' '.join('%s=%s' % (f['name'], f['stats'].get('differing'))
                                              for f in sc['score']['functions']))
    except BaseException as e:  # any other failure: say so, rather than leave main() waiting for ever
        out.put('worker failed: %s: %s' % (type(e).__name__, str(e)[:200]))
    finally:
        out.put(None)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('unit')
    ap.add_argument('funcs')
    ap.add_argument('vfile')
    ap.add_argument('names', nargs='*')
    ap.add_argument('-j', type=int, default=8)
    a = ap.parse_intermixed_args()
    names = a.names or list(load_variants(a.vfile))
    jobs = max(1, min(a.j, len(names)))
    out = multiprocessing.Manager().Queue()
    with multiprocessing.Pool(jobs) as pool:
        pool.map_async(work, [(a.unit, a.funcs.split(','), a.vfile, names[i::jobs], out) for i in range(jobs)])
        done = 0
        while done < jobs:
            line = out.get()
            if line is None:
                done += 1
            else:
                print(line, flush=True)


if __name__ == '__main__':
    sys.exit(main())
