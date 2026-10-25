"""Shared setup for the mwcc-tools oracle scripts in this directory.

MWCC_ORACLE_ROOT must name a built PrimeDecomp/mwcc-tools checkout (see
the kero-register-tiebreak skill, "Oracle scripts", for the setup).
Variant files are Python files defining

    VARIANTS = {'name': [(old_text, new_text), ...], ...}

where each old_text occurs exactly once in the unit's source; an empty
list is the source as it is.
"""
import os
import re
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


def _positional_seq(rows, side):
    ins = [((r.get(side) or {}).get('instruction') or {}) for r in rows]
    ins = [i for i in ins if i.get('formatted')]
    base = ins[0]['address'] if ins else 0
    out = []
    for i in ins:
        x = re.sub(r'@\d+', '@', i['formatted'])
        x = re.sub(r'\b(b\w*\s+(?:cr\d, )?)0x([0-9a-f]+)',
                   lambda m: '%s+%x' % (m.group(1), int(m.group(2), 16) - base), x)
        out.append(x)
    return out


def differing(fn):
    """A scored function's differing count, comparable to `elfutil.py rawdiff`.

    The oracle's own stats['differing'] comes from an aligned diff: when a
    variant emits more or fewer instructions than the target, the alignment
    hides the shift and the count can be far below rawdiff (HandleHelpPopupInput:
    one dropped instruction, differing 15, rawdiff 137). For those, count by
    position instead, the way rawdiff does. Needs the score's rows.
    """
    stats = fn['stats']
    if stats.get('emitted') == stats.get('original') or 'rows' not in fn:
        return stats.get('differing')
    t, o = _positional_seq(fn['rows'], 'target'), _positional_seq(fn['rows'], 'ours')
    return sum(1 for a, b in zip(t, o) if a != b) + abs(len(t) - len(o))
