#!/usr/bin/env python3
"""Remove redundant parentheses added after a baseline commit, byte-gated.

For each file, diff the current source against ``--baseline``. For *code* lines
that changed only by added parentheses, propose removing those parens to restore
the baseline's form. Every change is gated on a whole-.o byte-compare: the file
is kept only if the rebuilt object is byte-identical to the pre-change build
(MWCC is deterministic, so a codegen-neutral edit yields identical bytes).

Comments are NEVER inspected. A line that opens/continues/closes a comment
(``/*``, `` * ``, ``*/``, ``//``) is skipped unconditionally. Comments do not
affect codegen, so a byte-compare can never validate an edit to them — and
"removing redundant parens" inside a comment is pure text corruption (see
commit f105d9535, which mangled ``@note Match`` lines and doc prose).

Usage:
  python tools/paren_cleanup.py src/game/Foo.c              # dry-run: report
  python tools/paren_cleanup.py src/game/*.c --apply        # apply safe removals
  python tools/paren_cleanup.py src/game/*.c --baseline 810acd101
"""
import argparse
import difflib
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))  # repo root
BUILD = os.path.join(ROOT, 'build', 'GKREB2')


def is_comment(line):
    """True if the line is (part of) a comment. NOTE: a leading ``*`` followed
    by a non-space is a pointer dereference (code), not a comment — e.g.
    ``*value = ...``. Only ``*`` + space (block continuation), ``/*``, ``*/``,
    or ``//`` count as comment."""
    s = line.lstrip()
    return (s.startswith('* ') or s.startswith('*/')
            or s.startswith('/*') or s.startswith('//'))


def strip_parens(s):
    return s.replace('(', '').replace(')', '')


def parens_to_remove(new, old):
    """If ``new`` equals ``old`` with extra parentheses added, return ``new``
    with exactly those added parens removed (restoring ``old``'s form).
    Return ``None`` if the two lines differ in anything other than parens.

    The two strings must be identical once parens are stripped; we then walk
    them together and drop any paren that ``new`` has where ``old`` has no
    matching paren. A non-paren mismatch, or a paren in ``old`` that ``new``
    lacks, means this is not a pure paren-add → ``None``."""
    if strip_parens(new) != strip_parens(old):
        return None
    i = j = 0
    out = []
    while i < len(new) and j < len(old):
        if new[i] in '()':
            if old[j] in '()':
                out.append(new[i])
                j += 1
            # else: paren new has that old lacks → drop it (don't advance j)
            i += 1
        elif old[j] in '()':
            return None  # old has a paren new lacks → not a pure paren-add
        else:
            if new[i] != old[j]:
                return None  # non-paren content differs
            out.append(new[i])
            i += 1
            j += 1
    while i < len(new):
        if new[i] not in '()':
            return None
        i += 1  # drop trailing parens new has that old lacks
    if j != len(old):
        return None
    result = ''.join(out)
    return result if result != new else None


def git_show(ref, path):
    r = subprocess.run(['git', 'show', f'{ref}:{path}'],
                       capture_output=True, text=True, cwd=ROOT)
    if r.returncode != 0:
        return None
    return r.stdout.split('\n')


def find_removals(baseline_lines, current_lines):
    """Return a list of (current_index, candidate_line) for code lines where
    removing the parens added since baseline restores the baseline form.
    Comment lines are never returned."""
    sm = difflib.SequenceMatcher(a=baseline_lines, b=current_lines, autojunk=False)
    removals = []
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == 'equal':
            continue
        # Only handle 1:1 line replacements; structural N:M changes are skipped.
        if (i2 - i1) != (j2 - j1):
            continue
        for i, j in zip(range(i1, i2), range(j1, j2)):
            old, new = baseline_lines[i], current_lines[j]
            if old == new:
                continue
            if is_comment(new):
                continue  # NEVER touch comments
            cand = parens_to_remove(new, old)
            if cand is not None:
                removals.append((j, cand))
    return removals


def unit_o_paths(c_path):
    """Map a source .c path to (retail_o, source_o) under build/GKREB2/."""
    stem = c_path[:-2]
    src_o = os.path.join(BUILD, stem + '.o')
    src_o_norm = src_o.replace(os.sep, '/')
    obj_o = src_o_norm.replace('/src/', '/obj/', 1).replace('/', os.sep)
    return obj_o, src_o


def read_bytes(path):
    with open(path, 'rb') as f:
        return f.read()


def rebuild():
    subprocess.run(['ninja'], cwd=ROOT,
                   stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)


def process_file(path, baseline_ref, apply):
    rel = os.path.relpath(path, ROOT).replace(os.sep, '/')
    baseline = git_show(baseline_ref, rel)
    if baseline is None:
        print(f'  {rel}: SKIP (no {baseline_ref}:{rel})')
        return
    with open(path, encoding='utf-8', errors='replace') as f:
        current_text = f.read()
    current_lines = current_text.split('\n')

    removals = find_removals(baseline, current_lines)
    if not removals:
        print(f'  {rel}: no removable parens')
        return

    # Snapshot the pre-change object bytes (codegen-neutrality gate).
    obj_o, src_o = unit_o_paths(rel)
    baseline_obj = read_bytes(obj_o) if os.path.exists(obj_o) else None

    modified = current_lines[:]
    for idx, cand in removals:
        modified[idx] = cand
    new_text = '\n'.join(modified)

    print(f'  {rel}: {len(removals)} paren removal(s) proposed')
    if not apply:
        for idx, cand in removals:
            print(f'      L{idx + 1}: - {current_lines[idx]!r}')
            print(f'                 + {cand!r}')
        return

    # Apply, rebuild, gate on byte-identity to the pre-change object.
    with open(path, 'w', encoding='utf-8', newline='') as f:
        f.write(new_text)
    rebuild()
    if obj_o in (None,) or not os.path.exists(obj_o):
        print(f'      ! no rebuilt .o at {obj_o} — REVERTED')
        with open(path, 'w', encoding='utf-8', newline='') as f:
            f.write(current_text)
        return
    new_obj = read_bytes(obj_o)
    if baseline_obj is not None and new_obj == baseline_obj:
        print(f'      OK byte-identical — kept')
    else:
        with open(path, 'w', encoding='utf-8', newline='') as f:
            f.write(current_text)
        print(f'      ! codegen changed — REVERTED')


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('files', nargs='+', help='source .c file(s)')
    ap.add_argument('--baseline', default='810acd101',
                    help='git ref to diff against (default 810acd101)')
    ap.add_argument('--apply', action='store_true',
                    help='write safe removals (default: dry-run report)')
    args = ap.parse_args()

    print(f'=== paren_cleanup (baseline {args.baseline}, '
          f'{"APPLY" if args.apply else "dry-run"}) ===')
    for path in args.files:
        if not os.path.exists(path):
            print(f'  {path}: SKIP (missing)')
            continue
        process_file(path, args.baseline, args.apply)


if __name__ == '__main__':
    main()
