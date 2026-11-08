"""Shared setup for the mwcc-tools oracle scripts in this directory.

MWCC_ORACLE_ROOT must name a built PrimeDecomp/mwcc-tools checkout (see
the kero-mwcc-register-numbering skill, "The oracle", for the setup).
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
             '(see .claude/skills/kero-mwcc-register-numbering/SKILL.md, "The oracle")')
sys.path.insert(0, os.path.join(MWCC, 'python'))
os.environ.setdefault('MWCC_WIBO', os.path.join(MWCC, 'build/tools/wibo'))

from mwcc_tools import Engine, Trace, Unit  # noqa: E402,F401


def load_variants(path):
    return runpy.run_path(path)['VARIANTS']


def apply_edits(text, edits, name=''):
    if callable(edits):
        return edits(text)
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

    The oracle's own stats['differing'] comes from an aligned diff, which
    undercounts whenever instructions move: with one dropped instruction the
    alignment hides the shift (HandleHelpPopupInput: differing 15, rawdiff
    137), and with the same count but a reordered schedule it pairs the moved
    instructions up (DrawDentedShapePrimitive variant: differing 171, rawdiff
    245). Count by position, the way rawdiff does, whenever the score has
    rows; fall back to the stat only without them.
    """
    stats = fn['stats']
    if 'rows' not in fn:
        return stats.get('differing')
    rows = fn['rows']
    t, o = _positional_seq(rows, 'target'), _positional_seq(rows, 'ours')
    # Text pairs objdiff itself matched (diff_kind none): the same instruction
    # with a relocation it resolved to one target under two symbol names
    # (`g_rect@ha` against `...data.0@ha`), which rawdiff also counts equal.
    same = set()
    for r in rows:
        a, b = r.get('target') or {}, r.get('ours') or {}
        if a.get('diff_kind') == 'none' and b.get('diff_kind') == 'none':
            pa, pb = _positional_seq([r], 'target'), _positional_seq([r], 'ours')
            if pa and pb:
                same.add((pa[0], pb[0]))
    return sum(1 for a, b in zip(t, o) if a != b and (a, b) not in same) + abs(len(t) - len(o))


def asm_equivalent(unit, src_path, text, func):
    """Whether FUNC compiled from TEXT passes tools/asm_equiv.py against retail
    (same instruction stream except registers, and every read sees the same
    value). Compiles one object through the oracle; about a second."""
    import subprocess
    import sys
    import tempfile
    retail = os.path.join(ROOT, 'build/GKREB2/obj', unit.name.split('/', 1)[1] + '.o')
    fd, obj = tempfile.mkstemp(suffix='.o', prefix='equiv_')
    os.close(fd)
    try:
        r = unit.compile({src_path: text}, object_path=obj)
        if r.get('status') != 'ok':
            return False
        out = subprocess.run([sys.executable, os.path.join(ROOT, 'tools/asm_equiv.py'), retail, obj, func],
                             capture_output=True, text=True).stdout
        return out.split('\n', 1)[0].split(': ', 1)[-1].startswith(('EQUIVALENT', 'IDENTICAL'))
    finally:
        os.unlink(obj)
