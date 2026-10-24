#!/usr/bin/env python3
"""Compile a unit's current source with other basic-block limits and
rawdiff one function against retail for each. Code generation starts a
new block at a statement once the block holds more than 100 raw
instructions (mwcc-tools docs/oracle/blocks.md); when another limit
matches retail where 100 does not, retail's source cut the block
elsewhere, and the fix is that many more or fewer raw instructions
before the cut, not a schedule change.

    MWCC_ORACLE_ROOT=... python tools/oracle/cutlim.py main/game/ParticlePools BuildRibbonPool 100 90 60 none

A limit is 0-127 or `none` (never cut). `{'blocks': True}` in dump.py
shows where this source's cuts fall and each block's raw count.
"""
import os
import subprocess
import sys
import tempfile

from _env import Engine, Unit, ROOT

unit_name, func = sys.argv[1:3]
limits = sys.argv[3:] or ['100', 'none', '90', '80', '60', '40']
retail = os.path.join(ROOT, 'build/GKREB2/obj', unit_name.split('/', 1)[1] + '.o')
with Engine(project=ROOT) as engine, tempfile.TemporaryDirectory() as tmp:
    info = Unit(engine, unit_name).info
    for lim in limits:
        out = os.path.join(tmp, f'cut_{lim}.o')
        engine.call_one('oracle.trace', source=info['source'], flags=info['flags'], directory=info['directory'],
                        version=info['version'], function=func, views={'text': True}, cut_limit=lim,
                        object_path=out)
        rd = subprocess.run([sys.executable, os.path.join(ROOT, 'tools/elfutil.py'), 'rawdiff', retail, out, func],
                            capture_output=True, text=True).stdout.splitlines()
        print(f'{lim:>5}: {rd[0] if rd else "no output"}', flush=True)
