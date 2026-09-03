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
import re
import subprocess
import sys
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parent.parent
M2C_DIR = REPO_ROOT / "tools" / "m2c"
PATCHES_DIR = REPO_ROOT / "tools" / "patches"


def git(*args, cwd=M2C_DIR, check=True):
    return subprocess.run(
        ["git", *args], cwd=cwd, check=check, capture_output=True, text=True
    )


def patch_subject(patch_path: Path) -> str:
    # `git format-patch` wraps a long Subject: across multiple lines,
    # continuing each with leading whitespace until the blank line that
    # ends the header block - join those back into one string. Also strip
    # the "[PATCH]" / "[PATCH n/m]" prefix so this matches the subject as
    # it appears (prefix-free) in `git log` once committed.
    lines = patch_path.read_text(encoding="utf-8").splitlines()
    for i, line in enumerate(lines):
        if not line.startswith("Subject: "):
            continue
        parts = [line[len("Subject: ") :]]
        for cont in lines[i + 1 :]:
            if not cont.startswith((" ", "\t")):
                break
            parts.append(cont.strip())
        subject = " ".join(p.strip() for p in parts)
        subject = re.sub(r"^\[PATCH[^\]]*\]\s*", "", subject)
        return subject.strip()
    raise ValueError(f"{patch_path} has no Subject: line - not a `git format-patch` file")


def already_applied(subject: str) -> bool:
    result = git("log", "--all", "--oneline", "--grep", subject, "-F", check=True)
    return bool(result.stdout.strip())


def main() -> int:
    if not M2C_DIR.is_dir():
        print(f"error: {M2C_DIR} does not exist - clone m2c there first:")
        print("  git clone https://github.com/matt-kempster/m2c tools/m2c")
        return 1
    if not (M2C_DIR / ".git").exists():
        print(f"error: {M2C_DIR} is not a git checkout")
        return 1

    patches = sorted(PATCHES_DIR.glob("*.patch"))
    if not patches:
        print(f"no patches found in {PATCHES_DIR}")
        return 0

    applied = 0
    skipped = 0
    for patch in patches:
        subject = patch_subject(patch)
        if already_applied(subject):
            print(f"skip (already applied): {patch.name}")
            skipped += 1
            continue
        print(f"applying: {patch.name} ({subject})")
        result = git("am", str(patch), check=False)
        if result.returncode != 0:
            print(result.stdout)
            print(result.stderr)
            git("am", "--abort", check=False)
            print(f"error: failed to apply {patch.name} - see output above")
            return 1
        applied += 1

    print(f"done: {applied} applied, {skipped} already present")
    return 0


if __name__ == "__main__":
    sys.exit(main())
