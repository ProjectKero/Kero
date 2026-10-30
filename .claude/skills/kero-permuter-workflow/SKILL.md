---
name: kero-permuter-workflow
description: Do NOT start new permuter runs (the permuter is exhausted; read the compiler source instead). Reference only, for a NonMatching function's register-allocation/instruction-scheduling residual in the Kero decomp project via decomp-permuter results - covers setup, correct run sizing, how to trust and land a result, PERM_ macros, and dispatch/cleanup discipline. Load before launching or reviewing any permuter run.
---

# decomp-permuter workflow (Kero decomp)

**Do not start permuter runs.** The permuter has been run across the whole
game and that well has run dry. When a register/scheduling residual will
not close, read the compiler source for the pass that decides it instead
(`kero-register-tiebreak`). The rest of this page is kept for reading old
permuter output and landing results already found.

## Unattended runs: use permuter_autorun.py

To work through many functions, don't scaffold, splice or land by hand: run
`python tools/permuter_autorun.py run --queue handoffs/autorun/phoenix.txt`
(see `handoffs/autorun/README.md`). It builds and checks each scaffold, runs
the permuter, splices and minimizes the best output, lands only what
`asm_equiv` proves safe, and writes everything else to
`handoffs/autorun/review/` for a reviewer (`list-review`, `accept`,
`reject`). To shrink any hand-made change to the lines the code needs, use
`python tools/source_minimize.py src/<unit>.c <Func> [REV]`. The rest of
this skill is for a single function worked by hand.

## Before starting: is the user gaming?

The user games on this PC (mainly `spice2x`), and permuter runs peg most
cores. Before starting or resuming a run **on your own initiative**, check
`Get-Process spice2x -ErrorAction SilentlyContinue`; if it's running, ask
first. If the user explicitly asks for a run, just dispatch it. If they
ask you to stop runs for gaming, stop them immediately.

## Setup

```
python tools/permuter_new.py <func> build/GKREB2/asm/<auto_file>.s tools/permuter_work/<func> \
  --base <file.c> --src-path src/<path>.c
python tools/permuter_run.py tools/permuter_work/<func> -j 16 --best-only --stop-on-zero --stall-timeout 480
```

- Pass `--src-path` so the scaffolder can look up the compiler version,
  then cross-check the generated `compile.sh` against
  `ninja -t commands build/GKREB2/src/<path>.o` - same `mwcceppc.exe`
  version and the full flag list. A wrong version or flag makes a byte
  match impossible. Version convention: `kero-compiler-config-check`.
- `base.c` holds ONLY the target function plus bare `extern` declarations
  for everything it calls. Declare asm-bodied helpers as plain `extern`;
  the permuter's parser can't handle `asm {}`. A single-function `base.c`
  scores in the tens; a whole multi-function file scores in the tens of
  thousands and never improves meaningfully.
- Build `base.c` from the real source, then reduce it:
  `permuter_new.py ... --base src/<path>.c`, then
  `python tools/permuter_reduce.py tools/permuter_work/<func>`.
  `permuter_new.py` wraps every MWCC `asm {}` block in `PERM_IGNORE(...)`
  (the parser cannot read them; the real text is spliced back for MWCC).
  `permuter_reduce.py` turns the unit's other functions into prototypes and
  wraps the remaining MWCC-only syntax the same way, as
  `PERM_IGNORE(real) PERM_PRETEND(plain)`: `__declspec(...)`,
  `AT_ADDRESS(...)` (expanded, since the compiled candidate has no
  #defines), and statements carrying `__attribute__` (the parser drops
  attributes when printing, which loses the 16-byte alignment and the
  realigning prologue). Never preprocess without `__MWERKS__` to get C
  fallbacks instead: the GX FIFO and other fixed-address registers then
  compile differently. Check with
  `python tools/permuter/permuter.py tools/permuter_work/<func> --debug`
  and compare `./debug_compiled_object.o` against the real `.o` (only `@N`
  label numbers may differ) before starting a run.
- A target that inlines a `static`/`static inline` helper: patch 0005
  (`keep-every-function-definition`) keeps every function body in the
  AST, so the helper is present, and patch 0007 lets the randomizer mutate
  it: list it in settings.toml as `also_randomize = ["Helper", ...]`.
  Scoring stays on the target, where the inlined copy lives.
  `permuter_autorun.py` fills the list itself with the static inlines of
  the same .c file that the target reaches; helpers from headers are left
  out (a change would ripple into other units). A helper change may
  change the helper's other callers: the runner accepts that only when
  none gets worse and each is still proven safe.
- `--max-iterations N` (patch 0006) stops a run after N iterations.
- Off Windows, pass `--no-genetic` (the vendored `permuter.py` has no
  `--genetic`) and keep `-j` below the core count.
- Always launch through `permuter_run.py`, never `permuter.py` directly.
  It adds `--genetic` by default (opt out with `--no-genetic` or an
  explicit `--population-size`), takes a per-directory lock, polls every
  10s, and kills the whole process tree if no new `output-*` appears
  within `--stall-timeout` (default 900s). Keep the stall timeout under the
  Bash tool's ~600s cap.
- Use `-j 16`-`20`; 22 cores are available.

## Dispatch

Run each permuter job in a dedicated agent (isolated worktree if it
touches source), not in the coordinating thread; the coordinator reads the
finished report. Have the agent run `permuter_run.py` in the FOREGROUND -
it blocks until the run finishes or stalls, so nothing needs to be waited
on separately. A quick `rawdiff` of an already-landed fix is fine in the
main thread; owning a launch/monitor/reseed loop is not.

## When forced to wait

A permuter run beats sleeping: if the work must pause (a requested
break, a long wait on something else), start a run on the current
residual instead of idling. It is still second to reasoning. Reading the
disasm and the compiler's logic finds fixes the permuter cannot, so go
back to that as soon as the wait ends. In the cloud container this is
the one case where a local run is allowed; otherwise the queue in
`handoffs/autorun/phoenix.txt` runs them (`tools/permuter_autorun.py`).

Pin what must not change: keep calls and every statement you are sure
of outside `PERM_RANDOMIZE`, and put only the suspect statements inside
it, with `PERM_LINESWAP` for their order and `PERM_GENERAL` for
spellings. Check that the base score is unchanged after adding the
macros; a split or respelled default can make the start worse.

## Targeting with PERM_ macros

PERM_ macros are permuter-only and are stripped before real compilation;
no include is needed.

- **`PERM_LINESWAP(...)`** around a block of N independent statements
  (e.g. several locals' initializations) makes the permuter try their
  orderings. With N ≤ ~5 it covers all N! orderings in about a minute and
  gives a definitive yes/no instead of hand-checking a few orderings.
- **`PERM_GENERAL(a, b, ...)`** tries each listed spelling in place, and
  several in one expression multiply out: e.g. a hash's term order and
  `* 2` vs `<< 1`, a literal vs a named constant, `-1` vs `0xFFFF`. Reach
  for it whenever you'd otherwise script "compile every variant" by hand.
  `PERM_INT(lo, hi)` tries an integer range; `PERM_RANDOMIZE(...)` limits
  random mutation to one region. (There is no `PERM_LITERAL`.)

## Run sizing

- Let a real attempt run 5,000-10,000+ iterations. Iteration count, not
  wall-clock feel, is the signal; a ~2,000-iteration run finding nothing is
  not evidence of a dead end. If you stop early, say "no improvement in a
  short run, not exhaustive" rather than "unfixable".
- Old plateaus that stopped under ~15k iterations are worth re-running at
  25k+ with the current genetic default.
- Before calling a residual permanent: run at least low thousands of
  iterations AND try at least one structural angle by hand (helper
  extraction, loop restructure, type change) - see `kero-register-tiebreak`.
- The permuter can only mutate statements already in `base.c`; it cannot
  find a MISSING statement. Read the disasm (`elfutil.py diff --full`)
  before trusting an old "permuter found nothing" note.
- If a large function plateaus far from 0, check whether the PROLOGUE
  differs. A dynamic stack-realignment frame (`clrlwi`/`subfic`/`stwux`)
  vs a plain `stwu` is a source-level alignment fix, not something
  permutation will find (see `kero-register-tiebreak`, structural levers).

## Uninitialized aliases are filtered

Local patch 0004 (`tools/patches/permuter/`, applied by
`tools/apply_permuter_patches.py`) add `src/uninit.py`, a
definite-assignment check. When a candidate scores at or below the base,
the worker checks it, and if it adds a local that can be read before it is
assigned (the `new_var` set in one branch and read in another), the
candidate scores as a compile error: it is not output, not kept as the
next parent and not added to the population. Other candidates never run
the check, so iterations cost what upstream's do. Names the base already
reports don't count. If such a candidate still appears, extend the check.

## Never guess about how something might score

When evaluating a candidate, do not infer its effect from the permuter's
heuristic score or from a structural inspection. A candidate that looks like
a "formatting change" or a "pure reorder" may in fact be a real structural
change (e.g. an array of locals replacing two scalars, a parenthesization
shift, a declaration-order change that moves a store across a call). The
only way to know whether it wins is to splice it into the real source, build,
and measure `rawdiff`. Score it; never guess.

## Trusting and landing a result

Before anything else, run
`python tools/screen_permuter_candidates.py tools/permuter_work/<func> --equiv`.
It flags candidates that would not build, and (with `--equiv`) any whose
compile loses the base's proven equivalence to retail: those can only win
bytes by computing something else, and an equivalent function is worth more
than a few fewer differences. Never land a flagged candidate.

The permuter's score aligns the two listings by MNEMONIC (`difflib`), then
counts operand differences on the aligned lines. It skips operands that look
like symbols or `@N` labels and never compares relocations or raw bytes. It
is not a correctness oracle, and a score of 0 is not a match: only `rawdiff`
IDENTICAL is. A base that scores 0 while the real build's rawdiff is above 0
is still worth permuting: run without `--stop-on-zero` (with `--best-only`,
which reports ties) and rawdiff every score-0 output in the real build; each
is a different register pattern.

1. **Read the candidate's diff against `target.s` and the disasm.** A
   high-scoring candidate can be semantically wrong: a side-effecting
   statement reordered past a call or read of the same data, a store moved
   into the wrong branch, a statement deleted or duplicated. A candidate
   that replaces a loop-carried pointer with a fixed expression inside a
   loop can score well and even raise real match % while being a runtime
   bug - trace the control flow of any loop-adjacent change.
2. **Apply the exact diff, not a paraphrase.** Copy the structure of
   `output-N-M/source.c` verbatim - same helper functions, parenthesization
   and operand order. The load-bearing element is often an AST shape (for
   example an expression routed through a `static inline` call boundary)
   that an "equivalent" hand-written form compiles away. Confirm the real
   `.o` changed (`cmp before.o after.o`).
3. **Confirm in the real build.** Apply to the real source, run
   `ninja build/GKREB2/report.json`, and check the percentage there. An
   isolated permuter compile can differ from the project build, and a
   better permuter score sometimes shows zero real change.
4. If a reseed chain propagated a bad candidate, discard the scaffold and
   reseed from the current committed source.
5. If the fix is a semantically empty perturbation (inert `if (x) {}`,
   `do {} while (0)`, a self-assignment), land it with a one-line
   `/* Artificial: <shape>, kept for register allocation. */` and nothing
   more. A purposeless-looking alias or temp is ordinary code: no comment.

`python tools/elfutil.py permcheck` lists score-0 results not yet landed.
Run it before tearing down any worktree that ran a permuter job.

## Process and cleanup

- **Never stop a running permuter or delete its work directory on your
  own judgment.** Not when it looks orphaned, not when it seems to be
  going nowhere, not to free cores, and not on an instruction you have to
  interpret ("wrap it up" meant "solve it", not "stop it"). Ask first and
  wait for a clear yes. A stopped run's progress cannot be resumed.
  Restarting a run with different flags means starting the new one
  alongside, or asking. Two exceptions: once the run's function is
  matching (byte-identical), stop it and delete its directory, and a run
  that is genuinely broken (stuck, every candidate failing) may be
  stopped; say what you saw and keep its directory.
- Default to bounded foreground runs (`--stop-on-zero` plus a cap you
  actually wait out), not detached background runs, unless one is
  explicitly requested. If the user says background load is overwhelming,
  kill everything immediately.
- `permuter_run.py` puts its `permuter.py` child in a Windows Job Object
  with kill-on-close, so the whole worker tree dies with the wrapper
  however the wrapper exits. Killing a coordinator any other way (e.g.
  `taskkill /PID` without `/T` on a `permuter.py` started outside the
  wrapper) orphans its `multiprocessing` workers.
- Before killing anything, follow the generic procedure in
  `kero-worktree-safety` (fresh PID query, check saved progress). Identify
  permuter workers by `CommandLine` containing
  `multiprocessing-fork`/`multiprocessing-spawn` AND the function name, and
  check `tools/permuter_work/<func>/output-*` before killing a live
  coordinator.
- Before ending a session, re-check for orphaned processes and remove
  stale `tools/permuter_work/<func>/` directories for landed functions.

Native Windows is the fastest setup for this compiler; WSL and `wibo` are
no faster.
