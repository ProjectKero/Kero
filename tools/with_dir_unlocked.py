"""Run a command with the deny-delete ACL on one or more canonical shared
directories temporarily lifted, then ALWAYS reapply it afterward - success,
failure, or Ctrl+C.

WHY THIS EXISTS: orig/, tools/m2c, tools/permuter, build/binutils, and
build/compilers all carry a deny-delete ACL (see
kero_worktree_process_safety_playbook memory) as a hard guardrail against
the junction-following recursive-delete data loss that's hit this project 6
times. That's the right default, but it means any DELIBERATE repair/rebuild
of one of these directories (re-cloning a gitignored tool after verifying a
patch reapplies cleanly, redownloading a wiped toolchain) needs the ACL
lifted first - a manual "icacls /remove:d ... ; do the thing ; icacls
/deny ..." dance that's easy to get half-right under time pressure (forget
the reapply step and the directory is unprotected until someone notices).

This wrapper makes that atomic: the ACL comes back no matter what happens
in between, via try/finally - there is no code path where forgetting to
reapply it is possible.

Usage:
    python tools/with_dir_unlocked.py <dir> [<dir2> ...] -- <command> [args...]

Example (re-verify a permuter patch reapplies cleanly on a fresh clone):
    python tools/with_dir_unlocked.py tools/permuter -- \
        bash -c "rm -rf tools/permuter && git clone https://github.com/simonlindholm/decomp-permuter tools/permuter && python tools/apply_permuter_patches.py"

Only meaningful on Windows (the ACL mechanism is icacls-based); on other
platforms this just runs the command as-is with a warning.
"""
import os
import subprocess
import sys

CANONICAL_DIRS = {"orig", "tools/m2c", "tools/permuter", "build/binutils", "build/compilers"}


def _icacls(path: str, *args: str):
    return subprocess.run(["icacls", path, *args], capture_output=True, text=True)


def _current_user() -> str:
    result = subprocess.run(["whoami"], capture_output=True, text=True)
    # whoami prints DOMAIN\user; icacls wants just the user part reliably
    # across this project's own machine, but passing the full DOMAIN\user
    # form works too - keep whatever whoami gave us.
    return result.stdout.strip()


def main():
    argv = sys.argv[1:]
    if "--" not in argv:
        print("usage: python tools/with_dir_unlocked.py <dir> [<dir2> ...] -- <command> [args...]")
        sys.exit(1)
    sep = argv.index("--")
    dirs = argv[:sep]
    command = argv[sep + 1:]
    if not dirs or not command:
        print("usage: python tools/with_dir_unlocked.py <dir> [<dir2> ...] -- <command> [args...]")
        sys.exit(1)

    for d in dirs:
        norm = d.replace("\\", "/").rstrip("/")
        if norm not in CANONICAL_DIRS:
            print(f"warning: {d} is not one of the known canonical protected dirs "
                  f"({sorted(CANONICAL_DIRS)}) - proceeding anyway, but double-check this is intentional.")

    if os.name != "nt":
        print("note: not Windows, the ACL mechanism doesn't apply here - running command as-is.")
        sys.exit(subprocess.run(command).returncode)

    user = _current_user()
    lifted = []
    try:
        for d in dirs:
            result = _icacls(d, "/remove:d", user)
            if result.returncode != 0:
                print(f"warning: could not lift ACL on {d} (may not have had one): {result.stderr.strip()}")
            else:
                lifted.append(d)

        print(f"running: {' '.join(command)}")
        result = subprocess.run(command)
        return_code = result.returncode
    finally:
        for d in lifted:
            reapply = _icacls(d, "/deny", f"{user}:(OI)(CI)(DE,DC)")
            status = "reapplied" if reapply.returncode == 0 else f"FAILED: {reapply.stderr.strip()}"
            print(f"ACL on {d}: {status}")

    sys.exit(return_code)


if __name__ == "__main__":
    main()
