#!/usr/bin/env python3
# STOP: do not derive the permuter workflow from this script.
# To run the permuter, follow handoffs/autorun/README.md: tools/permuter_autorun.py
# builds and checks scaffolds, runs, judges, cleans up and lands results by itself.
# To work a single function by hand, load the kero-permuter-workflow skill.
# This file is one building block; the rules for trusting and landing a result
# are in those two places, not here.
"""Screen permuter candidates before batch-testing them in the real build.

For each output-<score>-<n>/source.c under a permuter work directory, flag
candidates that would not build or would not be landable:

  * new-function / new-inline-definition (a note, not a disqualifier): the
    candidate defines a helper that base.c does not (the permuter's inline
    mutation). Test it like any other candidate; to land it, give the helper
    a real name, named parameters and house style (reusing an existing helper
    with that meaning when there is one, e.g. LengthSqXZ for x * x + z * z),
    declare it before its first call, and confirm the object is unchanged.
  * unreachable-after-return: a statement follows a return in the same block,
    so a store the permuter moved past it never runs.
  * signature: the target's own definition line differs from base.c
    (return type, qualifiers or parameters changed).
  * loses-equivalence (with --equiv): the base compile is proven equivalent
    to retail by tools/asm_equiv.py and the candidate's compile is not. Such a
    candidate can win bytes only by computing something else (a different
    operand pairing, rounding or order), so it must not land.

Usage: python tools/screen_permuter_candidates.py tools/permuter_work/<Func> [--target <Func>] [--equiv]

--equiv compiles every candidate with the scaffold's compile.sh and checks it
against the retail unit object; the base side is debug_compiled_object.o (from the
permuter's --debug run) or a fresh compile of base.c.

Prints one line per candidate: OK (with any notes), or FLAGGED with the
checks it failed. Exit code 0 when no candidate is FLAGGED, 1 otherwise.
"""

import argparse
import glob
import os
import re
import subprocess
import sys
import tempfile

# A function definition starts at column 0 with a return type and a name
# followed by "(", and the body opens on that line or the next "{".
DEF_RE = re.compile(r'^(?:static\s+|inline\s+|volatile\s+|extern\s+)*[A-Za-z_][\w\s\*]*?[\s\*]([A-Za-z_]\w*)\s*\([^;{]*\)\s*\{?\s*$')
INLINE_RE = re.compile(r'^\s*(static\s+)?inline\b', re.MULTILINE)


def norm_sig(line):
    # Brace placement and spacing are not part of the signature.
    return re.sub(r'\s+', ' ', line.replace('{', '')).strip()


def definitions(text):
    names = {}
    lines = text.splitlines()
    for i, line in enumerate(lines):
        m = DEF_RE.match(line)
        if not m:
            continue
        name = m.group(1)
        if name in ('if', 'for', 'while', 'switch', 'return', 'sizeof'):
            continue
        # A definition has its body start on this line or the next non-blank one.
        nxt = next((l for l in lines[i + 1:i + 3] if l.strip()), '')
        if '{' in line or nxt.strip().startswith('{'):
            names.setdefault(name, line.strip())
    return names


def screen(work_dir, target):
    base = open(os.path.join(work_dir, 'base.c'), encoding='utf-8', errors='replace').read()
    base_defs = definitions(base)
    base_target = base_defs.get(target)
    # The candidates carry the permuter's preprocessed preamble (GX stubs etc.),
    # which base.c does not contain; debug_source.c does.
    ref_path = os.path.join(work_dir, 'debug_source.c')
    ref = open(ref_path, encoding='utf-8', errors='replace').read() if os.path.exists(ref_path) else base
    base_words = set(re.findall(r'[A-Za-z_]\w*', ref))
    results = []
    paths = sorted(glob.glob(os.path.join(work_dir, 'output-*', 'source.c')))
    # Without debug_source.c, the permuter's preamble (GX stubs etc.) would read
    # as new definitions; anything every candidate defines is that preamble.
    common = None
    for path in paths:
        names = set(definitions(open(path, encoding='utf-8', errors='replace').read()))
        common = names if common is None else common & names
    if len(paths) > 1:
        base_words |= common
    for path in paths:
        text = open(path, encoding='utf-8', errors='replace').read()
        flags = []
        cand_defs = definitions(text)
        new = sorted(n for n in cand_defs if n not in base_words)
        if new:
            flags.append('new-function: ' + ', '.join(new))
        if INLINE_RE.search(text) and not INLINE_RE.search(base):
            flags.append('new-inline-definition')
        # A statement after a return in the same block never runs: the
        # permuter can move a store past the return and keep the score.
        lines = text.splitlines()
        for i, line in enumerate(lines):
            if re.match(r'^\s*return\b[^;]*;\s*$', line):
                nxt = next((l.strip() for l in lines[i + 1:] if l.strip()), '')
                if nxt and nxt[0] not in '}' and not re.match(r'(case\b|default\b|else\b)', nxt):
                    flags.append('unreachable-after-return: %r' % nxt)
                    break
        cand_target = cand_defs.get(target)
        if base_target is not None and cand_target is not None and norm_sig(cand_target) != norm_sig(base_target):
            flags.append('signature: %r' % cand_target)
        results.append((os.path.relpath(path, work_dir), flags))
    return results


ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

# Things to fix when landing, not reasons to skip a candidate.
NOTES = ('new-function', 'new-inline-definition')


def retail_object(target):
    """The retail unit object holding `target`. The scaffold's target.o is
    assembled from target.s, whose pool constants are undefined symbols, so
    asm_equiv could not compare their values against it."""
    sys.path.insert(0, os.path.join(ROOT, 'tools'))
    import asm_equiv
    return os.path.join(ROOT, 'build', 'GKREB2', 'obj', asm_equiv.unit_of(target) + '.o')


def equivalent(retail, obj, target):
    """True when asm_equiv proves `obj`'s target behaves like retail's."""
    r = subprocess.run([sys.executable, os.path.join(ROOT, 'tools', 'asm_equiv.py'), retail, obj, target],
                       capture_output=True, text=True, cwd=ROOT)
    first = r.stdout.split('\n', 1)[0]
    return ': EQUIVALENT' in first or ': IDENTICAL' in first


def compile_to(work_dir, source, out):
    r = subprocess.run(['bash', os.path.join(work_dir, 'compile.sh'), os.path.abspath(source), '-o', out],
                       capture_output=True, text=True, cwd=ROOT)
    return r.returncode == 0 and os.path.exists(out)


def check_equivalence(work_dir, target, results):
    """Add loses-equivalence flags in place. Returns whether the base is equivalent."""
    tmp = tempfile.mkdtemp(prefix='screen_equiv_')
    retail = retail_object(target)
    base_obj = os.path.join(work_dir, 'debug_compiled_object.o')
    if not os.path.exists(base_obj):
        base_obj = os.path.join(tmp, 'base.o')
        if not compile_to(work_dir, os.path.join(work_dir, 'base.c'), base_obj):
            return None
    if not equivalent(retail, base_obj, target):
        return False
    for rel, flags in results:
        obj = os.path.join(tmp, rel.replace(os.sep, '_') + '.o')
        if not compile_to(work_dir, os.path.join(work_dir, rel), obj):
            flags.append('does-not-compile')
        elif not equivalent(retail, obj, target):
            flags.append('loses-equivalence')
    return True


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('work_dir')
    ap.add_argument('--target', help='target function name (default: the work dir name)')
    ap.add_argument('--equiv', action='store_true',
                    help='flag candidates that lose the base\'s proven equivalence to retail')
    args = ap.parse_args()
    target = args.target or os.path.basename(os.path.normpath(args.work_dir))
    results = screen(args.work_dir, target)
    if not results:
        print('no output-*/source.c candidates in %s' % args.work_dir)
        return 0
    if args.equiv:
        base_eq = check_equivalence(args.work_dir, target, results)
        print('base: %s' % {True: 'equivalent', False: 'not equivalent (no candidate can lose it)',
                            None: 'did not compile'}[base_eq])
    bad = 0
    for rel, flags in results:
        notes = [f for f in flags if f.startswith(NOTES)]
        flags = [f for f in flags if not f.startswith(NOTES)]
        tail = ('  (note: %s; name the helper before landing)' % '; '.join(notes)) if notes else ''
        if flags:
            bad += 1
            print('%s  FLAGGED  %s%s' % (rel, '; '.join(flags), tail))
        else:
            print('%s  OK%s' % (rel, tail))
    print('%d of %d candidates flagged' % (bad, len(results)))
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
