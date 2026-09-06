"""Safely remove a git worktree that may contain NTFS junctions to shared
project directories (orig/, tools/m2c, tools/permuter, build/binutils,
build/compilers - see kero_worktree_process_safety_playbook memory).

WHY THIS EXISTS: `git worktree remove` (and any generic recursive delete,
including `rm -rf`/PowerShell `Remove-Item -Recurse`) can, depending on
the underlying platform delete implementation, follow a directory
junction instead of just unlinking it - recursively deleting the REAL
shared target directory's contents instead of just removing the link.
This has caused multiple real data-loss incidents in this project
(wiped orig/GKREB2 and build/compilers on 2026-09-06, among earlier
ones). The fix: unlink every reparse point inside a worktree FIRST (a
plain rmdir on a junction only removes the link, never the target),
THEN let git remove the now-junction-free worktree directory.

This is now the ONLY sanctioned way to remove an agent worktree in this
project - never call `git worktree remove` directly on a worktree that
might contain junctions (which is all of them, by convention).

Usage:
    python tools/safe_worktree_remove.py <worktree-path> [--delete-branch]
    python tools/safe_worktree_remove.py --all-merged [--delete-branch]
        (removes every worktree whose branch is fully merged into the
        current branch and not locked - the routine "agent finished,
        already merged, clean up" case)
"""
import argparse
import os
import subprocess
import sys

REPARSE_ATTR = 0x400  # FILE_ATTRIBUTE_REPARSE_POINT


def is_reparse_point(path: str) -> bool:
    try:
        attrs = os.stat(path, follow_symlinks=False).st_file_attributes
    except (AttributeError, OSError):
        return False
    return bool(attrs & REPARSE_ATTR)


def find_junctions(root: str):
    """Yield every reparse-point directory under root, without descending
    into one once found (a junction's own contents belong to its target,
    not this worktree - never walk into it)."""
    for dirpath, dirnames, _ in os.walk(root):
        keep = []
        for d in dirnames:
            full = os.path.join(dirpath, d)
            if is_reparse_point(full):
                yield full
            else:
                keep.append(d)
        dirnames[:] = keep


def unlink_junctions(worktree_path: str, dry_run: bool = False):
    junctions = list(find_junctions(worktree_path))
    for j in junctions:
        if dry_run:
            print(f"[dry-run] would unlink junction: {j}")
            continue
        # Plain rmdir on a junction removes ONLY the reparse point/link,
        # never the target's contents - this is standard, documented
        # Windows behavior (unlike a recursive delete of the parent tree,
        # which is what actually caused the incidents this tool exists
        # to prevent).
        os.rmdir(j)
        print(f"unlinked junction: {j}")
    return junctions


def remove_worktree(path: str, delete_branch: bool = False, dry_run: bool = False, force: bool = False):
    path = os.path.abspath(path)
    if not os.path.isdir(path):
        print(f"error: {path} is not a directory (already removed?)")
        return False

    branch = None
    try:
        branch = subprocess.run(
            ["git", "-C", path, "branch", "--show-current"],
            capture_output=True, text=True, check=True,
        ).stdout.strip()
    except subprocess.CalledProcessError:
        pass

    junctions = unlink_junctions(path, dry_run=dry_run)
    print(f"{'[dry-run] would remove' if dry_run else 'removing'} worktree {path} "
          f"({len(junctions)} junction(s) {'found' if dry_run else 'unlinked'})")

    if dry_run:
        return True

    cmd = ["git", "worktree", "remove", path]
    if force:
        # --force --force: also override a stale "claude agent" lock left
        # behind after a dispatched agent completes (a known harness gotcha -
        # the lock isn't evidence of an active agent, see
        # kero_worktree_process_safety_playbook's process-kill section).
        # Only pass this after already confirming (git log/status, done by
        # the caller) that the branch is merged and the tree is clean -
        # this flag does NOT bypass the junction-unlink safety above, which
        # always runs first regardless.
        cmd += ["--force", "--force"]
    result = subprocess.run(cmd, capture_output=True, text=True)
    if result.returncode != 0:
        print(f"FAILED: git worktree remove {path}\n{result.stderr}")
        return False

    if delete_branch and branch:
        result = subprocess.run(["git", "branch", "-d", branch], capture_output=True, text=True)
        print(result.stdout.strip() or result.stderr.strip())

    return True


def list_worktrees():
    """Return [(branch, path, locked)] for every worktree, main included."""
    out = subprocess.run(["git", "worktree", "list", "--porcelain"], capture_output=True, text=True).stdout
    entries = []
    wt = br = None
    locked = False
    for line in out.splitlines() + [""]:
        if line.startswith("worktree "):
            wt = line.split(" ", 1)[1]
        elif line.startswith("branch "):
            br = line.split(" ", 1)[1].replace("refs/heads/", "")
        elif line.startswith("locked"):
            locked = True
        elif line == "":
            if wt and br:
                entries.append((br, wt, locked))
            wt = br = None
            locked = False
    return entries


def all_merged(delete_branch: bool, dry_run: bool, force_locked: bool, into: str = "main"):
    merged_raw = subprocess.run(["git", "branch", "--merged", into], capture_output=True, text=True).stdout
    merged = {b.strip().lstrip("+ ").strip() for b in merged_raw.splitlines()} - {into}

    ok, fail = 0, 0
    for branch, path, locked in list_worktrees():
        if branch == into or branch not in merged:
            continue
        if locked and not force_locked:
            print(f"skip (locked - pass --force-locked once you've confirmed it's stale): {path}")
            continue
        if remove_worktree(path, delete_branch=delete_branch, dry_run=dry_run, force=locked):
            ok += 1
        else:
            fail += 1
    print(f"done: {ok} removed, {fail} failed/skipped")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("worktree_path", nargs="?", help="path to a single worktree to remove")
    ap.add_argument("--all-merged", action="store_true", help="remove every merged, unlocked worktree")
    ap.add_argument("--delete-branch", action="store_true", help="also delete the worktree's branch (git branch -d, refuses if unmerged)")
    ap.add_argument("--dry-run", action="store_true", help="show what would happen, change nothing")
    ap.add_argument("--force", action="store_true", help="single worktree: override a stale lock (git worktree remove --force --force). Only use after confirming via git log/status the branch is merged and the tree is clean.")
    ap.add_argument("--force-locked", action="store_true", help="--all-merged: also remove merged worktrees that are still locked (a completed agent's lock often isn't released - see kero_worktree_process_safety_playbook). Merged-into-main is already confirmed for these by definition; only overrides the lock, not the junction-unlink safety.")
    args = ap.parse_args()

    if args.all_merged:
        all_merged(args.delete_branch, args.dry_run, args.force_locked)
    elif args.worktree_path:
        ok = remove_worktree(args.worktree_path, delete_branch=args.delete_branch, dry_run=args.dry_run, force=args.force)
        sys.exit(0 if ok else 1)
    else:
        ap.print_help()
        sys.exit(1)


if __name__ == "__main__":
    main()
