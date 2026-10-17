#!/usr/bin/env python3
"""Screen permuter candidates before batch-testing them in the real build.

For each output-<score>-<n>/source.c under a permuter work directory, flag
candidates that would not build or would not be landable:

  * new-function: a function definition in the candidate that base.c does not
    define (the permuter's inline mutation emits these; their calls then fail
    with "function has no prototype").
  * unreachable-after-return: a statement follows a return in the same block,
    so a store the permuter moved past it never runs.
  * signature: the target's own definition line differs from base.c
    (return type, qualifiers or parameters changed).

Usage: python tools/screen_permuter_candidates.py tools/permuter_work/<Func> [--target <Func>]

Prints one line per candidate: OK, or the flags it failed. Exit code 0 when
every candidate is OK, 1 otherwise.
"""

import argparse
import glob
import os
import re
import sys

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
    for path in sorted(glob.glob(os.path.join(work_dir, 'output-*', 'source.c'))):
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


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('work_dir')
    ap.add_argument('--target', help='target function name (default: the work dir name)')
    args = ap.parse_args()
    target = args.target or os.path.basename(os.path.normpath(args.work_dir))
    results = screen(args.work_dir, target)
    if not results:
        print('no output-*/source.c candidates in %s' % args.work_dir)
        return 0
    bad = 0
    for rel, flags in results:
        if flags:
            bad += 1
            print('%s  FLAGGED  %s' % (rel, '; '.join(flags)))
        else:
            print('%s  OK' % rel)
    print('%d of %d candidates flagged' % (bad, len(results)))
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
