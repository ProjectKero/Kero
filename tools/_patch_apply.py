"""
Shared logic for reapplying Kero-local patches onto a machine-local,
gitignored clone of an external tool (tools/m2c, tools/permuter, ...).

Those clones aren't tracked by this repo's git history, so any local fix we
carry on top of upstream vanishes if the clone ever gets wiped/re-cloned -
which has happened more than once (see kero_worktree_junction_data_loss in
project memory). Each external tool gets a real `git format-patch` file
under tools/patches/<tool>/ and a thin CLI (apply_m2c_patches.py,
apply_permuter_patches.py, ...) that calls `apply_patches()` below to
reapply them. Safe to re-run: each patch is skipped if its commit subject
is already present in the clone's `git log`.
"""
import re
import subprocess
import sys
from pathlib import Path

from with_dir_unlocked import unlocked


def _git(repo_dir: Path, *args, check=True):
    return subprocess.run(
        ["git", *args], cwd=repo_dir, check=check, capture_output=True, text=True
    )


def _patch_subject(patch_path: Path) -> str:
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


def _already_applied(repo_dir: Path, subject: str) -> bool:
    result = _git(repo_dir, "log", "--format=%s", check=True)
    return subject in result.stdout.splitlines()


def _superseded_to_revert(repo_dir: Path, patches_dir: Path):
    """(subject, sha) of each superseded patch still applied and not yet
    reverted."""
    listing = patches_dir / "superseded.txt"
    if not listing.is_file():
        return []
    found = _git(repo_dir, "log", "--format=%H %s", check=True).stdout.splitlines()
    pending = []
    for subject in listing.read_text(encoding="utf-8").splitlines():
        subject = subject.strip()
        if not subject or subject.startswith("#"):
            continue
        shas = [line.split(" ", 1)[0] for line in found if line.split(" ", 1)[1:] == [subject]]
        reverted = any(
            line.split(" ", 1)[1:] == [f'Revert "{subject}"'] for line in found
        )
        if shas and not reverted:
            pending.append((subject, shas[0]))
    return pending


def _revert_superseded(repo_dir: Path, patches_dir: Path) -> int:
    """Revert commits of patches that a later patch replaced. Each line of
    patches_dir/superseded.txt is the subject of such a patch. A matching
    commit on the current branch is reverted once (git records the revert
    as `Revert "<subject>"`, which is how a rerun knows it's done)."""
    for subject, sha in _superseded_to_revert(repo_dir, patches_dir):
        print(f"reverting superseded patch: {subject}")
        result = _git(repo_dir, "revert", "--no-edit", sha, check=False)
        if result.returncode != 0:
            print(result.stdout)
            print(result.stderr)
            _git(repo_dir, "revert", "--abort", check=False)
            print(f"error: could not revert {subject} - see output above")
            return 1
    return 0


def apply_patches(repo_dir: Path, patches_dir: Path, clone_hint: str) -> int:
    """Reapply every *.patch in patches_dir onto repo_dir. Returns a process
    exit code (0 on success). clone_hint is the `git clone ...` command
    printed if repo_dir doesn't exist yet."""
    if not repo_dir.is_dir():
        print(f"error: {repo_dir} does not exist - clone it there first:")
        print(f"  {clone_hint}")
        return 1
    if not (repo_dir / ".git").exists():
        print(f"error: {repo_dir} is not a git checkout")
        return 1

    patches = sorted(patches_dir.glob("*.patch"))
    if not patches:
        print(f"no patches found in {patches_dir}")
        return 0

    listing = patches_dir / "superseded.txt"
    superseded = set()
    if listing.is_file():
        superseded = {s.strip() for s in listing.read_text(encoding="utf-8").splitlines()
                      if s.strip() and not s.startswith("#")}
    todo = []
    skipped = 0
    for patch in patches:
        subject = _patch_subject(patch)
        if subject in superseded:
            # a fresh clone never needs it: a later patch replaces it
            print(f"skip (superseded): {patch.name}")
        elif _already_applied(repo_dir, subject):
            print(f"skip (already applied): {patch.name}")
            skipped += 1
        else:
            todo.append((patch, subject))
    stale_am = (repo_dir / ".git" / "rebase-apply").exists()
    if not todo and not stale_am and not _superseded_to_revert(repo_dir, patches_dir):
        print(f"done: 0 applied, {skipped} already present")
        return 0

    # tools/permuter and tools/m2c carry a deny-delete ACL on Windows, and
    # git must delete its own lock files to commit, so every change to the
    # clone runs with the ACL lifted (and always reapplied).
    with unlocked([repo_dir]):
        if stale_am:
            # A `git am` an earlier run could not finish (e.g. under the ACL).
            # --quit, not --abort: --abort would also reset HEAD to where
            # that run started.
            print("dropping a stale `git am` left in the clone")
            _git(repo_dir, "am", "--quit", check=False)
        if _revert_superseded(repo_dir, patches_dir) != 0:
            return 1
        applied = 0
        for patch, subject in todo:
            print(f"applying: {patch.name} ({subject})")
            result = _git(repo_dir, "am", str(patch), check=False)
            if result.returncode != 0:
                print(result.stdout)
                print(result.stderr)
                _git(repo_dir, "am", "--abort", check=False)
                print(f"error: failed to apply {patch.name} - see output above")
                return 1
            applied += 1

    print(f"done: {applied} applied, {skipped} already present")
    return 0
