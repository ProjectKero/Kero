#!/usr/bin/env python3
"""
tools/m2c is a machine-local clone of https://github.com/matt-kempster/m2c
(gitignored - see .gitignore, never committed to this repo). We carry local
patches on top of upstream master for bugs that matter to Kero but aren't
merged upstream yet. Because the clone is gitignored, those patches vanish
any time tools/m2c gets wiped and re-cloned - this script reapplies them.

Run this any time tools/m2c is freshly cloned (or if `m2c_sweep.py` starts
producing worse results than expected - that's usually a sign a patch got
lost). Safe to re-run: each patch is skipped if its commit message is
already present in `git log`.

Usage: python tools/apply_m2c_patches.py
"""
import sys
from pathlib import Path

from _patch_apply import apply_patches

REPO_ROOT = Path(__file__).resolve().parent.parent
M2C_DIR = REPO_ROOT / "tools" / "m2c"
PATCHES_DIR = REPO_ROOT / "tools" / "patches" / "m2c"

if __name__ == "__main__":
    sys.exit(
        apply_patches(
            M2C_DIR, PATCHES_DIR, "git clone https://github.com/matt-kempster/m2c tools/m2c"
        )
    )
