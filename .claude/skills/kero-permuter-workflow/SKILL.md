---
name: kero-permuter-workflow
description: Use whenever chasing a NonMatching function's register-allocation/instruction-scheduling residual in the Kero decomp project via decomp-permuter - covers setup, correct run sizing, how to trust a result, and dispatch/cleanup discipline. Load before launching or reviewing any permuter run.
---

# decomp-permuter workflow (Kero decomp)

## Before starting: check for spice2x

The user games on this same PC (spice2x, a rhythm-game emulator, is the
main one) and permuter runs are CPU-heavy (`-j 16-20`, pegs most cores).
**Before dispatching or resuming ANY permuter job**, check for a running
`spice2x` process (e.g. `Get-Process spice2x -ErrorAction SilentlyContinue`
or `Get-CimInstance Win32_Process -Filter "Name LIKE '%spice2x%'"`). If
found, do NOT start the job - tell the user their PC is in use for gaming
and ask before proceeding, or hold off entirely. This applies to resuming
an already-scaffolded job too, not just fresh dispatches. If the user asks
you to stop a running permuter for gaming, kill it immediately (see
"Resource and process discipline" below) - don't wait for confirmation to
stop, only to start.

**Exception**: if the user explicitly asks for a permuter run in the same
message (naming a function, or reacting to a residual with something like
"that's permuter material"), just dispatch it - they know their own
machine's state and wouldn't ask for CPU-heavy work while gaming. The
spice2x check exists for cases where YOU decide to reach for the permuter
on your own initiative (e.g. as part of an open-ended "keep improving
matches" pass); it's not a gate on the user's own explicit request.

## Dispatch

Run every permuter job through a dedicated agent (isolated worktree if it
touches source), never in the main coordinating thread - the main thread
should only read a finished agent's report. Brief the agent to run
`permuter_run.py` in the FOREGROUND, not backgrounded: it polls internally
every 10s and only returns once a run finishes or stalls
(`--stall-timeout`, default 900s), so a plain foreground call already
blocks for exactly as long as needed and hands back real results in the
same tool call - there is nothing to separately "wait" for. Use a
stall-timeout comfortably under the Bash tool's ~600s cap (e.g.
`--stall-timeout 480`).

A dispatched agent's final message sometimes describes ITSELF waiting for
a notification ("I'll pause here and wait for...") instead of reporting a
result - a common failure mode, not a real "done". That is not a usable
outcome: resume the agent (`SendMessage` to its id/name, not a fresh
`Agent` call) and ask it to finish and report concretely (best score,
iteration count, whether a candidate was verified and landed), rather
than accepting the pause as completion.

A quick ad-hoc `elfutil.py rawdiff` on an already-landed fix is fine
in the main thread; owning a job's launch/monitor/reseed loop is not.

## Setup

`tools/permuter_new.py <func_name> <asm_file> <dest_dir> --base <file>
--src-path <src/...>` scaffolds a target from a `build/GKREB2/asm/...`
dump. Before trusting a run, cross-check the generated `compile.sh`
against `ninja -t commands build/GKREB2/<obj>`'s real mwcceppc.exe
path/version and full flag list (including `-use_lmw_stmw on` if
present) - the scaffolder's own version guess can be wrong, and a
mismatched version/flag set makes a byte-match structurally impossible.

`base.c` must contain ONLY the target function, plus bare `extern`
declarations for whatever it calls (including asm-bodied helpers -
declare as plain `extern`, never inline the real `asm{}` body, the
permuter's C parser can't handle it). A single-function `base.c` scores in
the tens; a whole multi-function file scores in the tens of thousands and
never meaningfully improves.

Genetic/population mode is the default (`tools/permuter_run.py` auto-adds
`--genetic` unless `--population-size` or `--no-genetic` is passed) - no
need to spell it out. Use `-j 16-20` (22 cores available; the tool's own
default `-j 8` undersizes it). Runs are CPU/wall-clock only, zero token
cost - use them liberally, including on minor residuals.

## Run sizing

Let a genuine attempt run several minutes / 5,000-10,000+ iterations before
concluding there's nothing there. A 60-90s/~2000-iteration run finding
nothing is not sufficient evidence of a dead end - iteration count, not
wall-clock feel, is the real signal. If you must stop early, say so plainly
("no improvement in a short run, not exhaustively confirmed") rather than
"confirmed unfixable."

Before calling a "logic correct, register/codegen choice differs" gap
permanently unfixable: run at least low-thousands of permuter iterations,
AND try at least one genuinely structural angle (helper-function
extraction, loop restructure, statement reordering, type/alias change) -
not just more variants of the same expression.

A permuter can only mutate/reorder statements that already exist in
`base.c` - it cannot discover a MISSING statement. Read the ground-truth
disasm yourself (`elfutil.py diff --full`) before trusting an old
"permuter found nothing" note; the fix might be a missing guard, not a
scheduling tweak.

## Trusting a result

The permuter's printed score is a `difflib.SequenceMatcher` diff over
disassembled instruction MNEMONICS only - never raw bytes, length, or
relocations, so it is not a correctness oracle. Before reseeding OR landing
any candidate: read its diff against `target.s` yourself. Watch
specifically for a reordered side-effecting statement relative to a
call/read of the same data, or a deleted/duplicated statement - both are
usually visible from the diff text alone, no disasm needed, and both can
score as "improvements" under the text-similarity metric while actually
being wrong. If a reseed chain turns out to have propagated a bad
candidate, discard the whole scaffold and reseed fresh from the current
real committed source rather than trying to salvage later rounds.

Before landing, always: (a) apply the candidate to the real source file,
(b) run a real `ninja build/GKREB2/report.json` rebuild, (c) confirm the
resulting percentage via `report.json`/objdiff-cli directly. An isolated
permuter compile can diverge from the real project build (different
context/register pressure/cflags) - a clean isolated score or even a clean
isolated compile is not sufficient proof by itself.

If a fix only works via a semantically-empty perturbation (an inert
`if (cond) {}`, a `do {} while(0)` wrapper, a chain of plain-copy aliases
with no logical purpose) - land the byte-match, but say plainly in the doc
comment that it's an artificial register-allocator perturbation with no
confirmed basis in retail's real source. Still worth floating a real
hypothesis when plausible, but don't present it as confirmed.

To target a specific suspected axis the default randomization won't
reliably hit on its own (e.g. a literal vs. a named constant used
elsewhere), use `PERM_LITERAL(...)` explicitly in `base.c`.

## When the permuter genuinely can't help

If a large function plateaus far from 0 after tens of thousands of
iterations, check whether the PROLOGUE instructions themselves differ
before continuing to permute. A dynamic stack-realignment idiom
(`clrlwi`/`subfic`/`stwux`) vs. a plain `stwu` frame is a different
stack-frame STRATEGY (some local needs wider-than-default alignment) - a
structural source fix, not something blind register-allocation permutation
within a fixed frame will find.

## Resource and process discipline

Default to bounded, foreground runs (`--stop-on-zero` with a time/iteration
cap you actually wait out) rather than `nohup`+detach, unless a standing
background run is explicitly requested. If told the user is overwhelmed by
background CPU/process load, kill everything immediately rather than
evaluating each run's merit first.

**As of 2026-09-24, `permuter_run.py` assigns its `permuter.py` child to a
Windows Job Object with `JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE`** - the OS
itself now kills the whole coordinator+worker tree the instant the
wrapper's own process handle table closes, INCLUDING when the wrapper is
killed abruptly (a harness tool-call abort, `taskkill`, a crash) with zero
Python cleanup code needing to run. This closes the main historical source
of orphaned workers (a killed foreground `bash` call taking the wrapper
down before its `finally` block could run). Still worth a fresh
`Get-CimInstance`/orphan sweep before ending a session, but a background
run that gets interrupted no longer needs manual `Stop-Process` cleanup on
its own workers as a matter of course.

Killing a permuter COORDINATOR directly (`taskkill /PID <n>` without `/T`,
or anything bypassing `permuter_run.py`'s own job-object protection above)
still does not kill its already-spawned Windows `multiprocessing` workers -
they become orphans. Before killing any process: (1) query live state fresh in the same turn (never reuse a PID
from earlier in the conversation - a job may have been reseeded since);
(2) verify identity, not just name (`Get-CimInstance Win32_Process -Filter
"Name='python.exe'"` then confirm `CommandLine` contains
`multiprocessing-fork`/`multiprocessing-spawn` AND the target function
name); (3) check what's been saved
(`ls tools/permuter_work/<func>/output-*`) before killing, since only a
live coordinator can still persist in-flight progress.

Before ending any permuter-touching session: re-check for orphaned
processes fresh (don't rely on an earlier check in the same session), and
sweep `tools/permuter_work/<name>/` for stale scratch dirs from
already-landed functions.

## Platform note

Native Windows is the fastest confirmed setup for this project's compiler -
neither WSL nor `wibo` improve on it.
