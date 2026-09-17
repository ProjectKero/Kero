#!/usr/bin/env python3
"""Systematically tests both spellings of the "(x + 0x10000) == SENTINEL"
idiom (== -1U vs == 0xFFFF, and the != forms) against ground truth, one
occurrence at a time, and keeps whichever spelling produces fewer real
raw-byte diffs for the function that occurrence lives in.

Why this exists: neither spelling is universally correct in this codebase
(confirmed both directions - see kero_sentinel_check_0xffff_vs_neg1
memory). Hand-testing each site is slow and error-prone; this automates
the "try both, keep the winner, verify via raw_bytes_match" loop.

Usage:
    python tools/tune_sentinel_spelling.py [file1.c file2.c ...]
    python tools/tune_sentinel_spelling.py --scan     # scan all of src/ for candidate files

Only touches NonMatching functions (skips anything already TRUE 100% -
never risk a working match). Edits are applied ONE occurrence at a time,
rebuilt, measured, and either kept (if strictly better) or reverted
before moving to the next occurrence - so a partial run always leaves the
tree in a consistent, real state.
"""
import argparse
import glob
import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(__file__))
from elfutil import raw_bytes_match  # noqa: E402

PATTERN = re.compile(r"(0x10000\)\s*(==|!=)\s*)(-1U|0xFFFF)")
# Top-level function definitions in this codebase always start at column 0
# and end with "{" (possibly on their own line) - much more robust than
# brace-depth tracking across an arbitrarily large function body.
FUNC_SIG = re.compile(r"^(?:static\s+)?[A-Za-z_][A-Za-z0-9_ \*]*\b([A-Za-z_][A-Za-z0-9_]*)\s*\([^;]*$")


def is_comment_line(line):
    stripped = line.strip()
    return stripped.startswith("*") or stripped.startswith("//") or stripped.startswith("/*")


def find_owning_function(lines, line_idx):
    """Walk backwards from line_idx to find the nearest column-0 function signature."""
    for i in range(line_idx, -1, -1):
        line = lines[i]
        if line.startswith((" ", "\t")):
            continue
        m = FUNC_SIG.match(line.rstrip())
        if m and "{" in "".join(lines[i:line_idx + 1]):
            return m.group(1)
        if line.rstrip() == "}":
            # hit the end of a PRECEDING function - anything above this
            # belongs to a different function, stop searching
            return None
    return None


def obj_paths(src_path):
    rel = os.path.relpath(src_path, "src").replace("\\", "/")
    base = os.path.splitext(rel)[0]
    return (f"build/GKREB2/obj/{base}.o", f"build/GKREB2/src/{base}.o")


def rebuild(src_o_path):
    r = subprocess.run(["ninja", src_o_path], capture_output=True, text=True)
    return r.returncode == 0, r.stdout + r.stderr


def diff_count(obj_o, src_o, symbol):
    ok, diffs = raw_bytes_match(obj_o, src_o, symbol)
    return 0 if ok else len(diffs)


def tune_file(path, dry_run=False):
    text = open(path, encoding="utf-8").read()
    lines = text.split("\n")

    obj_o, src_o = obj_paths(path)
    if not os.path.isfile(obj_o):
        print(f"  SKIP {path}: no object at {obj_o} (not built/split yet)")
        return []

    results = []
    occurrence_lines = [i for i, l in enumerate(lines) if PATTERN.search(l) and not is_comment_line(l)]
    if not occurrence_lines:
        return []

    print(f"== {path} ({len(occurrence_lines)} occurrence(s)) ==")

    for line_idx in occurrence_lines:
        func = find_owning_function(lines, line_idx)
        if func is None:
            print(f"  line {line_idx+1}: could not identify owning function, skipping")
            continue

        ok0, before_diffs = raw_bytes_match(obj_o, src_o, func)
        if ok0:
            print(f"  line {line_idx+1} ({func}): already TRUE 100%, skipping (never touch working code)")
            continue
        before = len(before_diffs)

        orig_line = lines[line_idx]
        m = PATTERN.search(orig_line)
        old_spelling = m.group(3)
        new_spelling = "0xFFFF" if old_spelling == "-1U" else "-1U"
        new_line = PATTERN.sub(lambda mm: mm.group(1) + new_spelling, orig_line, count=1)

        if dry_run:
            print(f"  line {line_idx+1} ({func}): would try {old_spelling} -> {new_spelling} (baseline {before} diffs)")
            continue

        lines[line_idx] = new_line
        open(path, "w", encoding="utf-8", newline="\n").write("\n".join(lines))

        built, log = rebuild(src_o)
        if not built:
            print(f"  line {line_idx+1} ({func}): REBUILD FAILED, reverting\n{log[-2000:]}")
            lines[line_idx] = orig_line
            open(path, "w", encoding="utf-8", newline="\n").write("\n".join(lines))
            continue

        after = diff_count(obj_o, src_o, func)

        if after < before:
            print(f"  line {line_idx+1} ({func}): {old_spelling} -> {new_spelling} KEPT ({before} -> {after} diffs)")
            results.append((path, line_idx + 1, func, old_spelling, new_spelling, before, after, "kept"))
        else:
            lines[line_idx] = orig_line
            open(path, "w", encoding="utf-8", newline="\n").write("\n".join(lines))
            rebuild(src_o)
            verdict = "no change" if after == before else "reverted (regressed)"
            print(f"  line {line_idx+1} ({func}): {old_spelling} -> {new_spelling} tried, {verdict} ({before} -> {after} diffs)")
            results.append((path, line_idx + 1, func, old_spelling, new_spelling, before, after, verdict))

    return results


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("files", nargs="*")
    ap.add_argument("--scan", action="store_true", help="scan all of src/ for candidate files")
    ap.add_argument("--dry-run", action="store_true")
    args = ap.parse_args()

    files = args.files
    if args.scan:
        candidates = []
        for path in glob.glob("src/**/*.c", recursive=True):
            text = open(path, encoding="utf-8", errors="replace").read()
            if PATTERN.search(text):
                candidates.append(path)
        files = sorted(set(files) | set(candidates))

    if not files:
        print("No files given and --scan not passed. Nothing to do.")
        return

    all_results = []
    for f in files:
        all_results.extend(tune_file(f, dry_run=args.dry_run))

    if all_results:
        print("\n== Summary ==")
        for path, line, func, old, new, before, after, verdict in all_results:
            print(f"{path}:{line} {func}: {old}->{new} {before}->{after} [{verdict}]")


if __name__ == "__main__":
    main()
