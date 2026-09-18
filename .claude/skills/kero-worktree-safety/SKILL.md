---
name: kero-worktree-safety
description: MUST load before any git worktree removal, agent dispatch involving a worktree, or killing any long-running process (permuter, claude.exe) in the Kero decomp project. Covers the correct junction-safe removal procedure, what's safe to junction, process-kill safety, and multi-session shared-checkout awareness.
---

# Worktree & process safety (Kero decomp)

## Removing a worktree

Always use the project's own tool, never `git worktree remove` directly:

```
python tools/safe_worktree_remove.py <path>   # or --all-merged
```

It unlinks every junction reparse point in the worktree via plain
`os.rmdir` (never touching target contents) BEFORE calling
`git worktree remove` - `git worktree remove` on its own follows a Windows
junction during its recursive delete and wipes the shared TARGET, not just
the junction pointer, even when the junction was verified immediately
beforehand. There is no safe way to call `git worktree remove` directly on
a worktree that might contain a junction.

If `safe_worktree_remove.py` reports it couldn't cleanly unlink a junction,
stop - do not fall back to a manual `git worktree remove`. Leave the
worktree for the harness to reap instead.

## What to junction into a fresh worktree

Only genuinely static/shared toolchain and reference data that no
concurrent session mutates mid-build: `orig/` (retail ISO+extracted data),
`tools/m2c`, `tools/permuter`, `build/binutils`, `build/compilers`,
`build/m2c_sweep`.

**Never junction `build/GKREB2` (or `build/<VERSION>` generally)** - it
holds live per-build obj/asm state that a concurrent session's own `dtk
split` can overwrite mid-build, producing `undefined: 'fn_XXXXXXXX'` link
failures that look like a missing-symbol code bug. Let each worktree run
its own independent `python configure.py && ninja build/GKREB2/main.dol`.

**A fresh worktree has no `.ninja_log`, so `configure.py`'s plain
`ninja` invocation has no history telling it the junctioned
`build/binutils`/`build/compilers` are already up to date - `ninja`'s own
`download_tool` rule then tries to re-extract into those ACL-protected
shared dirs and fails with `PermissionError`.** Fix: pass the junctioned
paths explicitly so `configure.py` treats them as already-provided rather
than something to fetch: `python configure.py --binutils build/binutils
--compilers build/compilers`. Confirmed recurring across many worktree
dispatches this session - always pass these two flags on the FIRST
`configure.py` run in any freshly-junctioned worktree, don't wait to hit
the error first.

To temporarily lift the deny-delete ACL on one of the 5 protected shared
dirs (`orig`, `tools/m2c`, `tools/permuter`, `build/binutils`,
`build/compilers`) for a deliberate repair, use
`python tools/with_dir_unlocked.py <dir> -- <command>` rather than lifting
and reapplying the ACL by hand.

## Recovering a wiped `orig/GKREB2`

`orig/GKREB2` (retail ISO/extracted data) is gitignored and not
re-obtainable except from the user's own backup ISO - ask for its location
rather than assuming a path, and copy-only (`Copy-Item`), never
move/rename/delete/open-for-write the backup file. After copying to
`orig/GKREB2/GKRE01.iso`, verify via `dtk disc verify` against Redump.
`build/compilers`/`build/binutils`/`build/tools` self-heal automatically
via `ninja`/`download_tool.py` - just re-run
`python configure.py && ninja <target>`. `tools/m2c` needs re-cloning
(`git clone --depth 1 https://github.com/matt-kempster/m2c tools/m2c`)
then `python tools/apply_m2c_patches.py`. `tools/permuter` needs
re-cloning plus its 3 manual patches (bash exec, exe-bit check, cpp→mwcc
`-EP`) - no auto-apply script exists yet.

When an agent dispatch prompt says to copy build/orig data into a
worktree, say COPY explicitly, never "move."

## Process-kill safety

Before killing any long-running job:
1. Re-query live state fresh, in the same turn - never reuse a PID
   remembered from earlier in the conversation. A job may have been
   reseeded/relaunched since and gotten a new PID.
2. Check what progress has been saved and whether a live coordinator could
   still flush it on its own before pulling the trigger - the goal is
   knowing what's at risk, not just confirming the right target.

`claude.exe` processes are not analogous to worker processes - never kill
one based on age/StartTime alone; these can be long-lived, pooled host
processes serving multiple sessions over days. To stop a suspected-stuck
agent, use the harness's own mechanisms (`TaskStop`, `SendMessage`) for an
agent you dispatched yourself, never a direct process kill. If a worktree
lock's holder PID is a `claude.exe` process, judge by the worktree's actual
content (branch merged? diffs trivial/superseded?) and use
`git worktree remove --force --force` on that basis, without touching the
OS process.

## Multi-session shared checkout

The user may run multiple Claude Code sessions against the exact same
physical directory (not separate clones) - any commit/checkout/write from
either session is immediately visible to the other. Run `ListAgents`
before dispatching any non-isolated agent and check for peer sessions; if
any exist, treat every write as a live collision risk. Investigate any
unexpected git state (uncommitted changes you don't recognize, `UU`
conflict markers, an unfamiliar recent commit) before touching it - don't
assume it's your own leftover state. A live merge conflict means stop
entirely until whoever is resolving it confirms it's done.

## Path scoping inside a worktree

The sandbox blocks a `git ...` command that targets the shared main
checkout from inside a worktree session, but does not block an arbitrary
non-git command chained the same way. Never prefix any command (git or
not) with `cd <path outside this worktree> &&`, and never pass an absolute
shared-checkout path as a script argument - run project tooling with the
working directory already at the worktree root and pass repo-relative
paths. Verify a batch rename/codegen tool's result with a `grep`/`git
status` scoped to an explicit worktree-absolute path, not just its stdout.

If a shared-checkout file gets touched anyway and the checkout was clean at
HEAD beforehand, restore losslessly per-file via
`git show HEAD:<path> > /c/Dev/Kero/<path>` from inside the worktree (the
git command targets the worktree's own repo; only the shell redirect's
output crosses into the shared path). Do this one file per command, and
verify with `diff --strip-trailing-cr` (a bare `diff` flags every line as
different across CRLF/LF).

## Confirming an agent's reported commit

Before merging a dispatched agent's branch, run
`git log --oneline <branch> ^HEAD` yourself - a detailed final report,
even one stating a commit hash, is not proof the commit exists. If empty,
`SendMessage` the same agent to actually run `git add`/`git commit` rather
than re-dispatching a fresh one; the file edits are typically already on
disk in its worktree.

## Ninja stuck-dirty troubleshooting

`build.ninja`/`objdiff.json`/`.ninja_log`/`.ninja_deps` live at the repo
root, not inside `build/GKREB2/`. Use `ninja -d explain <target>` to get
the real dirty-reason. Full clean-rebuild sequence:
```
rm -f build.ninja objdiff.json .ninja_log .ninja_deps compile_commands.json build/GKREB2/config.json
rm -rf build/GKREB2
python configure.py && ninja build/GKREB2/main.dol
```
Never run `ninja -t clean` against `main.dol`/`main.elf` - it deletes 800+
transitive files including git-cloned tool sources, not just build output.
Capture a build command's own exit code directly rather than piping through
`| tail`, which swallows it.
