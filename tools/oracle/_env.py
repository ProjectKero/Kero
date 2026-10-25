"""Shared setup for the mwcc-tools oracle scripts in this directory.

MWCC_ORACLE_ROOT must name a built PrimeDecomp/mwcc-tools checkout (see
the kero-register-tiebreak skill, "Oracle scripts", for the setup).
Variant files are Python files defining

    VARIANTS = {'name': [(old_text, new_text), ...], ...}

where each old_text occurs exactly once in the unit's source; an empty
list is the source as it is.
"""
import os
import runpy
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
MWCC = os.environ.get('MWCC_ORACLE_ROOT')
if not MWCC or not os.path.isdir(os.path.join(MWCC, 'python')):
    sys.exit('set MWCC_ORACLE_ROOT to a built PrimeDecomp/mwcc-tools checkout '
             '(see .claude/skills/kero-register-tiebreak/SKILL.md, "Oracle scripts")')
sys.path.insert(0, os.path.join(MWCC, 'python'))
os.environ.setdefault('MWCC_WIBO', os.path.join(MWCC, 'build/tools/wibo'))

from mwcc_tools import Engine, Trace, Unit  # noqa: E402,F401


def load_variants(path):
    return runpy.run_path(path)['VARIANTS']


def apply_edits(text, edits, name=''):
    for old, new in edits:
        if text.count(old) != 1:
            sys.exit(f'{name}: {text.count(old)} matches for {old[:60]!r}')
        text = text.replace(old, new)
    return text


def unit_source(unit):
    src = unit.info['source']
    return src, open(os.path.join(ROOT, src), encoding='utf-8').read()
