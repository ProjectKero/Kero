---
name: kero-permuter-workflow
description: Use whenever chasing a NonMatching function's register-allocation/instruction-scheduling residual in the Kero decomp project via decomp-permuter - covers mandatory dedicated-agent dispatch, setup/scoring pitfalls, how long to run, and the real-build re-verification step. Load before launching or reviewing any permuter run.
---

# decomp-permuter workflow (Kero decomp)

## STANDING RULE: dedicated agent only, never the main thread

Permuter jobs are launched/monitored/reseeded ONLY by a dedicated agent,
never in the main coordinating thread. User's direct instruction: "The
permuter script should only ever be run by a dedicated agent who watches
it. Having permuters in the main train of thought is WAYYYY too
distracting." Real cost of not doing this in this project's history: a
wrong-PID kill orphaned 6 real workers, and a reseed chain ran for hours
without checking a candidate against ground truth, coming within one step
of landing genuinely broken candidates twice in one session.

Dispatch an Agent (isolated worktree if it touches source) with a
self-contained brief covering the rules below, let it own the whole
lifecycle, and only read its final report. Ad-hoc one-off verification of
an already-landed fix (a quick `elfutil.py rawdiff`) is fine in the main
thread; owning a job's launch/monitor/reseed loop is not.

**Dispatched permuter-watcher agents must run `permuter_run.py` in the
FOREGROUND, never backgrounded-and-waited-on.** It already polls
internally every 10s and only returns when a run finishes or stalls
(`--stall-timeout`, default 900s) - a plain foreground call already blocks
for exactly as long as needed and hands back real results in the SAME tool
call. Launch foreground with a stall-timeout comfortably under the Bash
tool's ~600s max (e.g. `--stall-timeout 480`), act on the result
immediately, repeat for the next target - all within one continuous turn.
Tell the dispatched agent this explicitly: there is nothing to "wait" for.

## Setup

decomp-permuter runs natively on Windows against this project's real MWCC
compilers. `tools/permuter_new.py <func_name> <asm_file> <dest_dir> --base
<file> --src-path <src/...>` scaffolds a target from a
`build/GKREB2/asm/...` dump - but it GUESSES the compiler version from a
hardcoded table and can get it wrong (defaults to 2.6 with a warning).
**Always cross-check the generated `compile.sh` against
`ninja -t commands build/GKREB2/<obj>`'s real mwcceppc.exe path/version and
full flag list** (including `-use_lmw_stmw on` if present) before trusting
a run - a wrong version/flag set makes a byte-match structurally impossible
and wastes the whole run.

**Check function count in the source file before setting up a run.**
decomp-permuter gives a wildly inflated, useless base score when `base.c`
is a copy of a WHOLE multi-function file instead of just the target
function - confirmed 3-for-3: base scores in the tens of thousands that
never approach 0. Genuine single-function files score in the TENS. `base.c`
must contain ONLY the target function plus bare `extern` declarations for
whatever it calls (including asm-bodied helpers - declare as plain
`extern`, never inline the real `asm{}` body into `base.c`, the permuter's
C parser can't handle it).

Genetic/population mode is the DEFAULT for every run now
(`tools/permuter_run.py` auto-adds `--genetic` unless you pass
`--population-size` or `--no-genetic`) - don't bother spelling it out by
hand. Use `-j 16-20` (22 cores available, the tool's own default `-j 8` is
undersized). Permuter runs are effectively free (CPU/wall-clock only, zero
token cost) - don't hold back on kicking one off for a minor residual.

## How long to run - don't stop early

A 60-90s/~2000-iteration run finding nothing is NOT proof of a genuine dead
end. Confirmed directly: a job declared "confirmed genuinely stuck" after a
60s run found a zero-score fix at iteration ~1802 on an unlimited re-run.
Let genuine attempts run several minutes / 5,000-10,000+ iterations before
writing anything off. If you must stop early, caveat the doc comment as "no
improvement in a short run, not exhaustively confirmed," never "confirmed
unfixable."

**Never accept "logic correct, only register/codegen choice differs" as
permanently unfixable without a real attempt** - demand (a) a real permuter
run of at least low-thousands of iterations, and (b) at least one
genuinely STRUCTURAL angle tried (helper-function extraction, loop
restructure, statement reordering, type/alias changes), not just more
variations on the same expression, before calling a plateau confirmed.

**A permuter's "confirmed plateau" is only valid against the SOURCE IT RAN
ON.** A permuter can only rearrange/mutate statements that already exist in
`base.c` - it structurally cannot discover a MISSING statement, no matter
how many iterations. Before trusting an old "permuter found nothing"
comment, do a fresh side-by-side `elfutil.py diff --full` read yourself
first.

## Never trust the printed score alone

The score is computed ENTIRELY from a `difflib.SequenceMatcher` diff over
disassembled instruction MNEMONICS - never raw bytes, length, or
relocations. Confirmed false "improvement": a candidate that ADDED a
genuinely new redundant instruction scored better because it textually
duplicated an instruction already elsewhere in the function, even though
the compiled function grew by real bytes and every relocation/register
choice after that point shifted. **Never reseed OR land a candidate without
reading its diff against ground truth (`target.s`) first** - confirmed
twice in this project's history that a "best" multi-round-improving
candidate had silently reordered a side-effecting statement past a call
that reads the same data, or deleted a real instruction outright (both
visible just reading the diff text, no disasm needed). If a reseed chain is
found to have propagated a bad candidate, discard the whole scaffold and
reseed fresh from the current real committed source.

## Always re-verify via a real project rebuild before landing

A candidate's isolated permuter compile can diverge from the real project
build in ways an isolated `compile.sh` never surfaces: a real-build
regression despite an isolated "win," an isolated "score=0" that produces
an IDENTICAL `.o` (complete no-op once real project cflags/context are
involved), or a best-scoring candidate that fails to compile in the real
build ("out of registers"). **Standing rule**: after finding a promising
candidate, always (a) apply it to the real source file, (b) run a real
`ninja build/GKREB2/report.json` rebuild, (c) confirm the resulting
percentage via `report.json`/objdiff-cli directly - never take the
permuter's own printed score, or even a clean isolated compile, as
sufficient proof by itself.

## When a fix is a semantically-empty perturbation

If a byte-match only works via an inert `if (cond) {}` with no body, a
`do {} while(0)` wrapper, or a chain of plain-copy variable aliases with no
logical purpose - land the byte-match, but the doc comment MUST say plainly
it's an artificial register-allocator perturbation with no confirmed basis
in retail's real source, never present it as plausible human-written C.

## Boundary case: when the permuter genuinely can't help

If a large function plateaus far from 0 after tens of thousands of
iterations (not just a few hundred), check whether the PROLOGUE
instructions themselves differ before continuing to permute. A dynamic
stack-realignment idiom (`clrlwi`/`subfic`/`stwux`) vs a plain static `stwu`
frame is a structurally different stack-frame STRATEGY (some local secretly
needs wider-than-default alignment) - blind permuter randomization is good
at nudging register allocation within a FIXED frame shape, but won't
discover this on its own. Needs a real source fix (an alignment attribute,
or a missing/differently-sized local).

## Resource/cleanup policy - kill on sight, don't relitigate

The user has zero tolerance for standing background permuter load, even
when legitimate/documented in-progress work. When told the user is
overwhelmed by background CPU/process load, kill everything immediately -
explain the judgment call was reasonable if asked, after the fact. Default
to bounded, foreground runs (`--stop-on-zero` with a time/iteration cap you
actually wait out) over `nohup`+detach.

**Killing the coordinator does NOT kill its workers** - Windows
`multiprocessing` children survive independently and become orphans.
**Always verify by PID + identity before killing, never by age or name
alone**: `Get-CimInstance Win32_Process -Filter "Name='python.exe'"` then
confirm `CommandLine` contains `multiprocessing-fork`/`multiprocessing-
spawn` AND the target name before `Stop-Process -Force`.

**Before killing ANY long-running job**: (1) re-query live state in the
SAME turn - never reuse a PID remembered from earlier in the conversation,
a job may have been reseeded/relaunched since; (2) check what progress has
been saved (`ls tools/permuter_work/<func>/output-*`) BEFORE killing -
decomp-permuter only persists a candidate via the coordinator's own write,
so an orphaned/killed worker's in-flight progress is lost either way, but
you should know what's at risk before pulling the trigger.

Before ending any permuter-touching session, re-check for orphaned
processes fresh (a past "confirmed zero" check goes stale after later
work), and sweep `tools/permuter_work/<name>/` for stale scratch dirs left
over from already-landed functions.

## Targeting a specific mutation axis

Default randomization won't reliably discover a literal-vs-named-constant
swap on its own (e.g. "should this be the raw `0` literal or the named
`DS_NoError` constant used at other call sites") - use `PERM_LITERAL(...)`
explicitly in `base.c` when that's the specific axis suspected.

## Platform note

Benchmarked: neither WSL nor `wibo` beat native Windows for this project's
compiler (native ~10.3 iter/s; WSL raw interop same; WSL via `wibo` 3.4x
SLOWER). Don't chase a WSL/wibo permuter setup here.
