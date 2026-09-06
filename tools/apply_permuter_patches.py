#!/usr/bin/env python3
"""
tools/permuter is a machine-local clone of
https://github.com/simonlindholm/decomp-permuter (gitignored - see
.gitignore, never committed to this repo). We carry one local patch on top
of upstream main, adding an opt-in population/evolutionary search mode
(see tools/patches/permuter/0001-population-evolutionary-mode.patch).
No preprocessing/include-path patch is needed - tools/permuter_new.py
generates base.c via tools/decompctx.py, which inlines every #include
before permuter's own `cpp` ever sees the file, so there's nothing left
for it to resolve on any platform.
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
