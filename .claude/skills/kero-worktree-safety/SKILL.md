---
name: kero-worktree-safety
description: MUST load before any git worktree removal, agent dispatch involving a worktree, or killing any long-running process (permuter, claude.exe) in the Kero decomp project. Covers the junction-removal data-loss trap (6+ confirmed real incidents), what's safe to junction, process-kill safety, and multi-session shared-checkout awareness.
---

# Worktree & process safety (Kero decomp)

## Junction removal - SEVERE, 6+ confirmed real data-loss incidents

**Read this before ANY `git worktree remove`.**

`git worktree remove` (force or not) follows a Windows junction reparse
point during its OWN recursive delete and wipes the shared TARGET, not just
the junction pointer - confirmed true even when the junction was explicitly
verified immediately beforehand. Verifying proves removal is unsafe-by-
default; it does NOT make `git worktree remove --force` safe to run
afterward. An `rm -f` failure of ANY kind on a worktree subdirectory before
removal (e.g. "Is a directory" instead of a clean unlink) is a hard stop,
not a speed bump to reason past.

**ALWAYS use the tool, never call `git worktree remove` by hand:**

```
python tools/safe_worktree_remove.py <path>   # or --all-merged
```

It walks the worktree tree, unlinks every reparse point it finds (generic
scan, not a hardcoded list) via plain `os.rmdir` (never touches target
contents), THEN calls `git worktree remove`. This exists because the
manual "correct procedure" was written down after 5 incidents and STILL
didn't prevent a 7th - documentation alone doesn't survive not being
consulted under time pressure. Use the tool every time, no exceptions.

**Manual procedure, ONLY if the tool is somehow unavailable:**
1. Detect every top-level junction: `Get-Item '<path>' | Select-Object
   LinkType,Target` on every subdirectory.
2. Unlink each individually with plain `rmdir <path>` (Windows `rmdir`
   correctly unlinks a junction without touching its target) - never
   `Remove-Item -Recurse`.
3. Confirm each is actually gone (should error "not found" or show a plain
   directory, never `Junction`).
4. ONLY THEN call `git worktree remove` (`--force` if it reports a lock).
5. If a junction can't be cleanly unlinked for any reason, do NOT proceed -
   leave the whole worktree for the harness to reap.

## What to junction into a fresh worktree

ONLY genuinely static/shared toolchain and reference data no concurrent
session mutates mid-build: `orig/` (retail ISO+extracted data),
`tools/m2c`, `tools/permuter`, `build/binutils`, `build/compilers`.
`build/m2c_sweep` (read-mostly scan cache) is also fine.

**NEVER junction `build/GKREB2` (or `build/<VERSION>` generally).** That
directory holds LIVE per-build obj/asm state - a concurrent session's own
`dtk split` silently overwrites it out from under you, causing real
`undefined: 'fn_XXXXXXXX'` link failures that look like a missing-symbol
code bug but are actually cross-session build-directory contention. Let
each worktree run its own independent
`python configure.py && ninja build/GKREB2/main.dol` from scratch, even
though it's slower.

When a deliberate repair needs to WIPE one of the 5 protected dirs
(`orig`, `tools/m2c`, `tools/permuter`, `build/binutils`,
`build/compilers` - these have deny-delete ACLs applied): use
`python tools/with_dir_unlocked.py <dir> -- <command>` rather than manually
lifting/reapplying ACLs by hand - manual lift-then-reapply is a 2-step dance
that's easy to get half-right under time pressure.

## Recovery if a junction wipe happens anyway

`orig/GKREB2` (retail ISO/extracted data) is gitignored and NOT trivially
re-obtainable - the ONLY recovery source is the user's own backup ISO. Ask
the user for its location rather than assuming a path; **copy-only, NEVER
move/rename/delete/open-for-write** that file. After copying to
`orig/GKREB2/GKRE01.iso`, verify via `dtk disc verify` against Redump
before trusting it. `build/compilers`/`build/binutils`/`build/tools`
self-heal automatically via `ninja`/`download_tool.py` lazy-download rules -
just re-run `python configure.py && ninja <target>`. `tools/m2c` needs
re-cloning (`git clone --depth 1 https://github.com/matt-kempster/m2c
tools/m2c`) then `python tools/apply_m2c_patches.py` to reapply the local
jtbl fix. `tools/permuter` needs re-cloning plus its own 3 manual patches
(bash exec, exe-bit check, cpp→mwcc `-EP`) - no auto-apply script exists
for it yet.

A related but distinct incident: an agent MOVED (not copied) shared
`orig`/`build` data out of the main checkout into its own worktree,
breaking main until caught - any dispatch prompt that says "copy build/orig
data in if missing" must say "COPY, never move" explicitly.

## Process-kill safety

**Two separate rules, both required before killing any long-running job -
getting the PID right is not enough on its own:**

1. **Never reuse a PID recorded earlier in the conversation - always
   re-query live state immediately before the kill.** A job may have been
   reseeded/relaunched since, getting a new PID without the old one being
   retired from memory. Run a fresh process query in the SAME turn as the
   kill, and use the PID it returns right then.
2. **Check what progress a job has made and whether it's saved BEFORE
   killing it, every time, no exceptions** - even when the PID is
   confirmed correct. Killing the wrong (or even the right) job mid-search
   can orphan workers whose in-flight results were never persisted (see
   `kero-permuter-workflow` for the permuter-specific mechanics). Before
   any kill: check the job's current best-saved state, and if there's a
   live coordinator that could still flush progress on its own, prefer that
   over a hard kill when the option exists.

**`claude.exe` processes are NOT analogous - NEVER kill one based on
age/StartTime alone.** An old `claude.exe` is not evidence of being idle,
stuck, or unowned - these can be long-lived, possibly shared/pooled host
processes serving multiple sessions/subagents over many days. If a
`claude.exe` process is suspected stuck: don't kill it directly - use the
harness's own mechanisms (`TaskStop`, `SendMessage`) for an agent you
dispatched yourself. If a worktree LOCK's holder PID is a `claude.exe`
process, that's also not evidence of abandonment - verify via the
worktree's actual content (branch merged? diffs trivial/superseded?) and
use `git worktree remove --force --force` on THAT basis without touching
the OS process at all.

## Multi-session shared checkout

The user may run multiple Claude Code sessions in parallel against the
EXACT same physical directory (not separate clones) - any commit/checkout/
write either session (or their non-isolated subagents) makes is
immediately visible to the other, no push/pull needed. `ListAgents` shows
these as "Peer sessions." Before dispatching any non-isolated agent, run
`ListAgents` first and check for peers - if any exist, treat every write as
a live collision risk. Before touching ANY unexpected git state
(uncommitted changes you don't recognize, `UU` conflict markers, an
unfamiliar recent commit), STOP and investigate rather than assuming it's
your own leftover state or safe to discard. A live merge conflict means
stop entirely - no commands, no builds - until whoever is resolving it
confirms it's done.

## The worktree-isolation guard only pattern-matches GIT commands

The sandbox refuses `git ...` invocations that target the shared main
checkout from inside a worktree session, but does NOT block an arbitrary
non-git command chained the same way (`cd /c/Dev/Kero && python
tools/some_tool.py ...`, or any script prefixed with
`cd <shared-checkout> &&`). Confirmed twice: a rename tool run this way
silently renamed symbols in the shared main checkout instead of the
worktree with no error reported; a background agent leaked new symbol
entries into the shared `symbols.txt` the same way. **Rule: never prefix
ANY command (git or not) with `cd <path outside this worktree> &&` or pass
an absolute shared-checkout path as a script argument** - run project
tooling with the working directory already at the worktree root (it is, by
default) and pass repo-relative paths. Before trusting any batch
rename/codegen tool's "success" output, verify with a `grep`/`git status`
scoped to an explicit worktree-absolute path, not just the tool's stdout.

**Recovery when it happens anyway**: if the shared checkout was clean at
HEAD beforehand, every touched file can be restored losslessly, per-file,
via `git show HEAD:<path> > /c/Dev/Kero/<path>` run from inside the
worktree (the git command itself targets the worktree's own repo; only the
shell redirect's OUTPUT crosses into the shared path, which the guard
doesn't inspect). Do this ONE FILE PER COMMAND. Verify with
`diff --strip-trailing-cr` (not a bare `diff`, which flags every line as
different across CRLF/LF).

## Agent reports "committed" but the branch has no new commits

A dispatched agent's final report can describe real work in detail and even
state a commit hash - while the branch has ZERO new commits. Not
malicious, just a real failure mode (commit step skipped/errored silently).
**Never trust a stated commit hash as proof it exists** - always run
`git log --oneline <branch> ^HEAD` yourself before attempting to merge. If
empty, `SendMessage` back to that SAME agent asking it to actually
`git add`/`git commit` - both confirmed occurrences resolved on the first
retry with the agent's real file edits intact on disk the whole time. Don't
re-dispatch a fresh agent to redo the work.

## Ninja "still dirty after N tries" troubleshooting

`build.ninja`/`objdiff.json`/`.ninja_log`/`.ninja_deps` all live at the
REPO ROOT (not inside `build/GKREB2/`), and a torn `build/GKREB2/config.json`
can keep poisoning every regeneration attempt long after the original cause
is gone. Use `ninja -d explain <target>` to get the exact dirty-reason
instead of guessing. Full clean-rebuild sequence:
```
rm -f build.ninja objdiff.json .ninja_log .ninja_deps compile_commands.json build/GKREB2/config.json
rm -rf build/GKREB2
python configure.py && ninja build/GKREB2/main.dol
```
Piping a build command through `| tail` swallows its real exit code (you
get `tail`'s exit status, 0 even on failure) - capture the exit code of the
actual command directly when the result matters.

**Never run `ninja -t clean` against `main.dol`/`main.elf`** - it deletes
800+ transitive files including git-cloned tool sources, not just build
output.
