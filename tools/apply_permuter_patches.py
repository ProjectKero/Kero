#!/usr/bin/env python3
# STOP: do not derive the permuter workflow from this script.
# To run the permuter, follow handoffs/autorun/README.md: tools/permuter_autorun.py
# builds and checks scaffolds, runs, judges, cleans up and lands results by itself.
# To work a single function by hand, load the kero-permuter-workflow skill.
# This file is one building block; the rules for trusting and landing a result
# are in those two places, not here.
"""
tools/permuter is a machine-local clone of
https://github.com/simonlindholm/decomp-permuter (gitignored - see
.gitignore, never committed to this repo). We carry local patches on top
of upstream main in tools/patches/permuter/: an opt-in
population/evolutionary search mode, undefining MinGW cpp's built-in
__declspec(x) -> __attribute__((x)) macro, which MWCC rejects, keeping
every function definition (MWCC's deferred inlining inlines any of them
into the target), and
scoring as a compile error any candidate good enough to output that adds
a local which can be read before it is assigned (never landable).
`--max-iterations N` (0006), and mutating the static inline helpers the
target inlines, listed in settings.toml as `also_randomize` (0007).
On Windows, the compiler runs under Git Bash rather than the WSL shim, with
forward-slash paths (0008). Population mode reseeds from source that still
parses: before 0009 every reseed reparsed compiled text in which the
PERM_IGNORE'd asm blocks were already expanded, and the reseeded worker
failed on every candidate from then on.
No include-path patch is needed - tools/permuter_new.py generates base.c
via tools/decompctx.py, which inlines every #include before permuter's
own `cpp` ever sees the file.
Because the clone is gitignored, those patches vanish any time
tools/permuter gets wiped and re-cloned - this script reapplies them.

Run this any time tools/permuter is freshly cloned (or if running the
permuter fails with "must be marked executable", "not a valid Win32
application", or a missing `cpp` executable - all signs a patch got lost).
Safe to re-run: each patch is skipped if its commit message is already
present in `git log`.

Usage: python tools/apply_permuter_patches.py
"""
import sys
from pathlib import Path

from _patch_apply import apply_patches

REPO_ROOT = Path(__file__).resolve().parent.parent
PERMUTER_DIR = REPO_ROOT / "tools" / "permuter"
PATCHES_DIR = REPO_ROOT / "tools" / "patches" / "permuter"

if __name__ == "__main__":
    sys.exit(
        apply_patches(
            PERMUTER_DIR,
            PATCHES_DIR,
            "git clone https://github.com/simonlindholm/decomp-permuter tools/permuter",
        )
    )
