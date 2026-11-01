---
name: kero-register-tiebreak
description: Use when a Kero decomp function is "logic correct, only register allocation/instruction scheduling/instruction form differs" from retail, or is stuck at 85-99% - a catalogue of confirmed levers to close these MWCC -O4 tie-breaks, tried roughly in order, before ever calling one permanently unfixable.
---

# Register/codegen tie-break levers (Kero decomp)

## Ground rules

- **Know the numbering mechanics first** (`kero-mwcc-register-numbering`):
  which construct makes a named local, an inline object, an inlined-return
  temp, a split web or a codegen register, and the oracle tools that say
  which one retail needs.

- **Priority: Equivalent first.** The goal is every function at least
  `equivalent` (asm_equiv.py: same instructions in the same order, only
  register numbers differ). Close the non-equivalent functions (instruction
  order or count differs) before polishing equivalent ones to 100%.
  Equivalent means checkable by reading the two listings: same
  instructions in the same order. Never make asm_equiv.py accept
  reordering; fix the source instead.
- **Prove a register-only residual first.** `python tools/asm_equiv.py <Func>`
  says IDENTICAL, EQUIVALENT (same instruction stream, registers renamed,
  every read provably sees the same value) or NOT PROVEN with the first
  difference. It never accepts a different instruction or order. An
  EQUIVALENT function behaves like retail; whether to keep chasing its
  bytes is a separate call.
- **Never accept a tie-break as permanent** until you've tried the levers
  below. When stuck, read the compiler source for the pass that makes the
  wrong choice and work out what input would make it choose retail's way.
  Do not run the permuter: it has been run over the whole game and finds
  nothing new. Some cases need two independent levers stacked.
- **Rule out the build config first** (`kero-compiler-config-check`): a
  wrong `mw_version`/cflags looks exactly like an unfixable tie-break.
- **A codegen-shape fix is evidence of retail's real types.** If stronger
  typing (a struct subscript, a real bitfield) fixes the instruction form,
  retail used that type. Grep for other accessors of the same base and
  move them onto the real type too.
- **Retail's binary proves some plain C produces the shape.** Say "not yet
  found", not "impossible". MWCC does not reroll repeated code into loops,
  so a loop in the disasm means a loop in the source.
- **Re-derive direction from raw disasm** before acting on an inherited
  framing ("retail spills X, we reload"). The fix is opposite depending on
  which side does what.
- **"Unfixable" is relative to the current file.** Landing an adjacent
  unclaimed function earlier in the same TU can close a sibling's tie-break
  with no source change - re-check old plateau notes next to newly filled
  gaps.
- Verify every lever's effect with `rawdiff` (`kero-verification-discipline`).
- **`asm` is never a tie-break lever.** An `#ifdef __MWERKS__ asm {}` body
  is only for code C cannot express (paired-single `ps_*`/`psq_*`, special
  registers), as in the SDK-style matrix functions. Plain scalar float/int
  ops, parameter copies or a `bl` to a C function (memset) written as asm
  to force retail's order is a fake match, not a solution: leave the
  function NonMatching and say what differs.

## How MWCC numbers and colours registers

From reverse-engineering of the ARM Metrowerks compiler, which shares our
compiler's optimizer (IRO) lineage. Treat the specifics as ARM findings;
the declaration-order sweep's results on PowerPC fit them.

- **Surviving locals get virtual-register numbers by declaration order**
  (reverse order on GC 1.3.2, the first declared highest; see below).
  A local the optimizer propagates away (a single-use value inside one
  block) never gets one, so its declaration position cannot matter. A
  value defined in one block and read after a branch join survives. So:
  reorder surviving declarations, and keep where the initialisers are
  evaluated (declare plainly, assign at the old position); the
  `--split` sweep variants do exactly that.
- **The allocator is a graph colourer**: moves are coalesced by merging
  the higher virtual number into the lower, nodes are simplified in
  ascending virtual order and coloured in reverse. Which value gets which
  register is decided by virtual numbering, so a change helps only if it
  changes the numbers (declaration order, naming or un-naming a value,
  splitting an expression).
- **`x -= c` and `x = x - c` compile differently** (the compound form
  survives longer); try the other spelling.
- **`*p++` leaves a copy the coalescer can merge the cursor into**; split
  it into `*p; p++` when a cursor takes the wrong register.
- **Call arguments are built in reverse index order**; changing an
  argument's cost does not reorder them. Move statements instead.
- **Triage semantics before registers.** In that research most
  "register" mismatches were real bugs (wrong argument order, field width,
  signedness, a missing parameter). Here too: ChampionIntro's 2-float
  buffer for a 6-float write, Shop's swapped start values.
- **Check data and pool layout first.** A global or pool constant in the
  wrong order looks like a scheduling difference (see the pool-order
  lever under Constants).

Source: the ARM MWCC research kit (`docs/compiler-internals.md`,
`docs/matching-playbook.md`), not in this repo.

### The 1.3.2 oracle (mwcc-tools) tells you which number to change

PrimeDecomp/mwcc-tools relinks the real 1.3.2 compiler with trace hooks.
Its `trace.search` replays the colouring and names the single renumbering
that gives retail's registers (e.g. `number %40 (body) just after %35
(sweep)`). Its compile of a Kero unit is checked against our object, so
the trace is the real compiler's. How to read the answer, from landed fixes:

- **Named locals number in reverse declaration order, inner scopes
  lower.** A local that must move up: declare it earlier, or at function
  scope instead of in a block (HandleBottleCapGalleryInput: `s32 next;`
  first at function scope, 30 -> 0). A local wanted next to another
  local: declare it beside that one, or give a split loop counter its own
  variable (FindGroundReachFraction's second bisection, `k`).
- **The `@` temporaries number in strict reverse label order** (newest
  label lowest number). `label_order.py` found no exception in matched
  code. CSE temps are labelled by the order of each expression's first
  repeat; an inline expansion labels its helper's locals in reverse
  declaration order (asm `register` locals too), later expansions higher.
  So when only `@` temporaries are numbered wrong, run
  `band_search.py FUNC --strict`: it replays only orders this rule allows.
  None exact means no reordering of the caller fixes it. Then try
  `inline_decls.py FUNC`: retail's helper may have declared its locals in
  another order (RejectVecByNormal's order took
  DrawChampionTrailMarkerDecal 14 -> 5). When a shared header helper's
  order looks wrong, change the helper itself and rebuild every caller
  before reaching for a second copy: CrossVec declared `axy, bxy, az, bz,
  byx` matched BuildBasisFromDirection, StepRailRide,
  AimLevelPlayerAlongDirection and CommitSwingHitReaction with no
  regressions, where a per-call-site copy (CrossVecUseOrder) had fixed
  only the first. `helper_sweep.py` tries every order of every shared
  PsVec.h/FastSqrt.h helper this way (results in handoffs/sweeps/helpers.md),
  and lever_sweep now reaches those helpers' declarations per function too.
  Exception: a scalar with a single definition is numbered at that
  definition, so its declaration order does nothing.
- **A named local wanted above every other named local** cannot get there
  by declaration order. Locals of an inline helper number after all the
  caller's named locals, so move the code that owns it into a `static
  inline` (TickTinyTee: the throw state as ThrowTinyTeePlayer, 46 -> 0).
  Expect a second round: inside an inline the helper's own pairs (sin/cos,
  dirX/dirZ) may want the natural order again.
- **A wanted number among the `@` temporaries for a named local** means
  retail had no variable there: a repeated expression (CSE temp) or an
  inline's local. TickTinyTeeHolding recomputes `actor->pos.x -
  player->pos.x` for the step instead of reusing `dx` (17 -> 0).
- **A shared inline's locals** number after the caller's: two functions
  with the same tail switch (PointAimAt, AimLevelPlayerAlongDirection)
  share FollowAimWithView.
- **The oracle's `trace.realize` writes C++** (`__typeof__`, mid-block
  declarations); our C89 build rejects those. Write the C forms by hand
  and score them with `unit.score`.
- **A typed local copy of a `void *` parameter survives** copy
  propagation and takes a number (`u8 *pixels = data;` in
  LoadTextureCacheEntry, as in DrawIndexedTriangles).
- **Look for the same code elsewhere before inventing a spelling.** An odd
  hand-written idiom that several files share is usually one retail
  inline: `dx -= b->x; ... dx *= dx; dx += dz * dz;` is DistSqXZ
  (`include/game/DistSqXZ.h`; UpdateFlyingWhaleWaiting 20 -> 0), and the
  separate-UV loops' `uvSetCount * 4` is a named `stride` local
  (DrawShapePrimitive 17 -> 3, DrawShapePrimitiveListed 13 -> 3).
- **A block that re-reads a pointer into its own local is often an
  inline** (TickPieceBurstWait's camera-facing turn, FaceAwayFromCamera,
  31 -> 0). Once it is, an odd expression inside it may want its natural
  form again (`fx * fx`, not `fx * (-forward.x)`).
- **Two argument moves swapped before a call: check the coalesced copies.**
  MWCC schedules each block once before allocation, then again after it
  (`Scheduler_Schedule(1)`, after the prologue/epilogue merge and the
  peephole) only for blocks whose "scheduled" flag (8) was cleared:
  PCode_InsertInstructionBefore/After *and* PCode_UnlinkInstruction clear
  it, so any block an instruction was inserted into or deleted from (a
  coalesced copy the allocator removes, a peephole deletion) is scheduled
  again, as are the prologue and epilogue blocks. Coalescing a copy into
  an argument register (`mr r7, %r81` when the argument's conversion did
  not compute straight into r7) is such a change, and the second pass,
  with physical registers, can reorder the block's argument moves.
  `views.schedule` shows which blocks got the "after the allocation"
  pass; `removed` in the trace lists the coalesced copies. The fix is the
  argument's real type: DrawQuadOffsetXYU's u offset is `s16`, so the
  callers' (s16) values go straight into r7 (DrawWorldHubCourseList 2 -> 0).
- **A repeated load in one call's arguments is hoisted ahead of the call.**
  The global optimizer's CSE (`views.ir: "LINE"`, `views.cse`) assigns a
  temporary "where all uses meet" when its uses sit in different arguments,
  so the load comes first in the block; it is "assigned in place", after
  the constant it multiplies, only when the first use is a statement of its
  own. Plain locals are propagated back into the argument; an inline's
  return is not (DrawVsArenaItemShop's Done button, artificial `Scale`).
  If `#pragma opt_common_subs off` reproduces retail's order as a
  diagnostic, this is the case.
- **Never land `#pragma opt_common_subs off`.** No developer toggled CSE
  around single functions. (When some artificial lever is unavoidable,
  the user slightly prefers a false barrier such as `x = x;`, with a one-line
  `Artificial:` comment, to any pragma.) Where retail recomputes a value that ours
  shares, its two expressions were different IR: find what differs.
  Confirmed causes: a parameter type (SetVtxAttr's `attr` is `s32`, i.e.
  `long`, so `GX_VA_TEX0 + i` converted for it is not the `GXAttr` one
  GXSetArray gets); `x << 2` against `x * 4` (a stride or a buffer size
  written as a shift is not the `* 4` of an array index or a pointer
  step); a loop walking a pointer (`count = triCounts; ... count++`, so its
  start is the bare array, not the strength-reduced `triCounts + 0` that
  a later `triCounts[i]` loop also starts from: BuildOctreeNode and
  BuildOctreeCollisionNode, better than with the pragma). Remove the pragma under the oracle and diff: the value ours keeps
  in a register across a call is the one to re-spell.
- **A loop's induction steps keep the order the for header gives them.**
  DrawVsArenaItemShop's `y += 0x50` at the end of the body was rescheduled
  after the strength-reduced pointer's step; in the header
  (`i++, y += 0x50`) it keeps retail's place.
- **Not every load order is a source choice.** `GetActorShape`'s
  `entries[actor->shapeIndex]` add is canonicalised by the front end: no
  spelling (index first, reversed subscript, helpers taking the index)
  reorders its g_scene and actor loads (DrawGashaponPrizePopup,
  DrawBottleCapGalleryPanel, DrawScorecardRanking).

### Oracle scripts (`tools/oracle/`): use these first, not guesses

These scripts drive the real 1.3.2 compiler's own decisions. They tell
you which register, temporary, schedule pick or CSE placement differs,
and why, before you touch any source. Every win in this file since they
existed came from reading their output. Guessing at restructurings (and
permuter runs) without them cost hours and often ended in the wrong
explanation.

**Setup** (a new container needs it again; about 10 minutes):

```
git clone https://github.com/PrimeDecomp/mwcc-tools <dir> && cd <dir>
git apply <kero>/tools/oracle/patches/mwcc-spill-cost.patch   # required: without it the colouring replay (construct_search, colour_dfs) cannot match
cargo build --locked --release -p mwcc-tools
curl -sSL --cacert /root/.ccr/ca-bundle.crt -o build/tools/wibo \
  https://github.com/decompals/wibo/releases/download/1.2.0/wibo-x86_64 && chmod +x build/tools/wibo
apt-get install -y unshield
export MWCC_ORACLE_ROOT=<dir>
```

`merge_locals.py` also needs `patches/mwcc-webs.patch` applied the same way. The replay scripts stop with an
explanation when the spill-cost patch is missing or the binary was built before it.

**Variant files** are Python: `VARIANTS = {'name': [(old, new), ...]}`.
Each `old` must occur once in the unit's source, and `'base': []` is the
source as it is. Generate them with a small script (itertools over
declaration orders, chains or types) rather than writing them by hand:
one run scores dozens of spellings.

| Script | Question it answers |
|---|---|
| `vtrace.py UNIT FUNC V.py [GPR] [FPR]` | Which registers are wrong per variant, and the renumbering that fixes them (`trace.target` + `trace.search`: "number %46 just after %65", EXACT orders). |
| `stages.py SRC FUNC [STAGE...] [--names] [--graph G.json] [--write-trace T]` | The real compiler's PCode for FUNC at every optimizer stage (`codegen` before value numbering/copy propagation, ..., `optimized`, `precolor.gpr`) via the oracle's `MWCC_ORACLE_STAGES` hook; works on any variant file (`--unit` for the flags), and `--write-trace` lets several variants compile at once. Use it to see which copies die and which register each value really lives in before guessing. |
| `colour_dfs.py G.json T.json check\|try\|orders` | Offline replay of the 1.3.2 colouring on `stages.py --graph` output (exact against the trace); `orders` enumerates every select order that gives retail's registers and prints which nodes must be numbered above which. |
| `batch.py [MIN%] [ITER]` | The same for every function above MIN% at once (adds `trace.force`: "EXACT" there means reordering alone suffices). Reports go to `build/oracle/batch/`. |
| `block.py UNIT FUNC V.py BLOCK` | One block's schedule before and after allocation, with the scheduler's reason for every pick ("a tie: the pick comes first in the block", "must issue by this cycle"). |
| `dump.py UNIT FUNC V.py NAME "{views}"` | Any view: `{'schedule': True}` (all blocks plus the allocator's report per vreg), `{'cse': True}` (CSE temporaries, and whether each is assigned in place or where its uses meet), `{'ir': 'LINE'}` / `'all'` (linear IR per CSE pass, plus which propagations removed a local). |
| `tools/cfg_compare.py UNIT FUNC` (or `--list FILE`) | Whether the branch structure differs: compares each branch's target index on both sides. A target that lands elsewhere (not just shifted by one with its branch) is a control-flow difference, often a logic bug. Found LoadResultsDemoArchive's misplaced item load and SimulateProjectileLanding's `continue` that retail writes as `break`. |
| `cutlim.py UNIT FUNC [LIMIT ...]` | Whether the residual is where code generation cut a basic block: compiles the current source with other cut limits (default 100; `none` never cuts) and rawdiffs each. |
| `lever_sweep.py FUNC [--source FILE]` | Which of this file's levers close the gap: generates variants (declaration order, split/join, s32/int, chains, `(u32)` indexes, statement swaps, local reuse, inlining a local, named loads, scalar pairs as arrays or two-field structs, a loop moved into an inline helper, a search loop moved into an inline helper that returns its result), beam-searches combinations (keeping steps that score worse first) and writes `handoffs/sweeps/FUNC.md`. `sweep_queue.py` runs a queue of them (the bots' job). It rediscovers AwardRandomBonus's fix from the old source. Review every candidate's semantics before landing. |
| `stmt_perm.py FUNC [N]` | Whether some order of the function's straight-line statements closes the gap: scores N random dependency-respecting orders (whole runs or 3-12 statement windows). Reaches orders several swaps away, which lever_sweep's adjacent `swap` cannot; CSE temporaries are labelled by the order of their first repeat. Found AxisAngleToMtx44 8 -> 0 and DrawNumberPopup 27 -> 0. Check aliasing before landing. |
| `band_search.py FUNC` | Whether any source-reachable numbering fixes it: replays only orders that keep named locals, `@` temporaries and code generation temporaries in their bands. None exact means the graph differs (a missing or extra value); then it reports edge sets that would fix it. |
| `realize.py FUNC` | trace.search -> trace.realize -> score in one command: every suggested rewrite of every exact solution, scored. |
| `hoist_local.py FUNC [--expr RE]` | The reused-local lever on every subset of a repeated load (default `g_actorTable[...]`): `slot = g_actorTable[5]; Bind(slot);`. Matched DrawScorecardHeadToHead and DrawGashaponPrizePopup. |
| `numbering.py FUNC [--class FPR]` | Every register of FUNC in numbering order, named: param copy, local, CSE temp (with its expression), inline local, codegen, with where it is defined. |
| `label_order.py UNIT...` | Mines matched functions for the `@` numbering rule above; prints any exception. |
| `helper_sweep.py [HELPER ...]` | Every declaration order of each shared inline helper (default PsVec.h and FastSqrt.h, 2-5 declarations, reached by a function under 100%), written into the header and scored by a full `ninja` across every function; writes `handoffs/sweeps/helpers.md` and resumes from it. An order with raises and no lowers lands as is. Needs no oracle (~75 s per order on 4 cores). `helper_global.py HELPER PERM` (= `--order PERM`) checks one order. |
| `inline_decls.py FUNC` | Each inline helper FUNC reaches (up to three inlines deep) with its locals in every other declaration order, as a renamed copy at each call site. |
| `equiv.py WORKTREE V.py NAME SRC FUNC` | The real build of one variant in a scratch worktree: rawdiff and asm_equiv against retail. Run it on the winner before landing. |

`UNIT` is report.json's name (`main/game/Octree`). 1.3.2 runs as a
process, so only the unit's source can be overlaid. To try a different
prototype from a header, `#define Name Name_hdr` before the includes,
then `#undef` and redeclare it after them, in the variant. The
value-numbering view needs gc2 probes, but the per-pass PCode stages DO work
on 1.3.2: `stages.py SRC FUNC [stage...] --names --graph G.json` (see
kero-mwcc-register-numbering, "First: look at the real PCode").

**Playbook, from landed fixes:**

- **Wrong registers only:** `vtrace.py` on the current source. A "number
  X just after Y" answer maps to the declaration and inline rules above.
  When it says "the graph must change", look for a missing or extra value
  instead (a CSE temp, a copy).
- **Two instructions swapped in one block:** `block.py` on that block.
  Check whether the block got the after-allocation pass (an instruction
  was inserted into it or removed from it), and which tie-break picked
  ours. Fixed this way:
  DrawWorldHubCourseList (an argument's real type removes the coalesced
  copy), DrawVsArenaItemShop's loop (`y += 0x50` in the for header).
  A removal can be invisible in the source: an asm helper reading a
  constant through `register const f32 *p = &kConst` leaves an `li` that
  the backend folds into the load after allocation. Loading it by name in
  the asm (`lfs x, kConst`) keeps the block's first schedule
  (TestVerticalProbeVsActor 4 -> 0, via MidpointVec). Compare the two
  instruction lists of `{'schedule': True}` to find what was removed.
- **Ours shares a value retail recomputes, or the reverse:** `dump.py`
  with `{'cse': True}`, then `{'ir': LINE}` on the first use and the
  repeat. A temp "assigned where all uses meet" is hoisted ahead of the
  whole call (DrawVsArenaItemShop's Done button). Two expressions that
  look identical but are not identical IR: SetVtxAttr's `s32 attr`;
  `<< 2` against `* 4` (five CSE pragmas retired this way).
- **Zero or copy reuse:** `dump.py` schedule view. The allocator's report
  names each vreg's defining line, so you can see which variable's `li 0`
  a use reads, and which variable a loop induction's start copies
  (ApplyDrawItemList).
- **Instructions that retail schedules across a point where ours stops**
  (a tail moved above a run of stores, a constant load hoisted into the
  previous statement's asm): `cutlim.py`. Code generation starts a new
  block at a statement once the block holds more than 100 raw
  instructions, and the scheduler never crosses blocks. If another limit
  is IDENTICAL, retail cut elsewhere: `dump.py` with `{'blocks': True}`
  (add `'pcode': True` for the raw list) shows where ours cuts, and the
  fix is raw instructions added or removed before that point, in code that
  optimizes to the same output. Inline wrappers do not change the count:
  inlining comes first. Test limits above 100 too, one by one (101-115):
  a limit above 100 matching means retail's source is shorter before the
  cut. InitVsSetupState matched only at 107-108; chaining eight
  `current = target = 640.0f` pairs (one `lfs` fewer each) moved the cut
  and matched it. A chained assignment is the usual way to drop raw
  instructions in a run of constant stores. Open: BuildRibbonPool. A sweep
  of all 137 unmatched functions of 300+ bytes over limits 92-112 found no
  other case (2026-10-24), so reach for this only when the symptom fits.
- **The oracle wants a named local numbered with the temporaries, or a
  temporary next to a named local.** Named locals number in reverse
  declaration order (inner scopes lower), then inline locals and
  temporaries. So the usual fixes are:
  - Make the value an inline's local: DrawPrimitiveStream's counts
    (DrawShapePrimitive), AddItemToInventory's `state` (OpGivePlayerItem),
    DrawRollingDigit's `slide`/`half` (DrawResultsScreen 28 -> 6),
    LaunchSwingSweep's sweep pointer (UpdateSwingTrajectoryMovementState).
  - The reverse: a scalarized struct's fields number as temporaries, so a
    struct pair moves two named locals into the temporary range and plain
    locals move them out. DrawResultsScreen needed both: its tally's
    `player`/`rowBase` out of a struct, its money counter's value and x into
    `struct { int money; int x; }` (6 -> 0; `s32` fields gave 54, so try
    both typedefs).
  - Give it its own declaration in the right place: a second walking
    pointer declared just before the first (UpdateRibbonPool); a counter
    per loop (OpGivePlayerItem); a `corner` per branch, set in the loop
    header (DrawNoisePool); sort locals declared `x, b, a`
    (FindBestTimePlayer).
  - Write an expression where a named local was: DrawRibbonPool's
    `reach` and near-corner scales.
- **A product in a statement of its own renumbers it.** TickLilyPadWobble's
  `rotAngle = swing * (wave * decay)` needed a do-nothing store; writing
  `rotAngle = wave * decay; rotAngle = swing * rotAngle;` replaced it
  (6 -> 2). Keep the operands in retail's order: `rotAngle *= swing`
  emits `fmuls d, rotAngle, swing`, the same value but asm_equiv cannot
  prove it, so the function stops being equivalent. Check the verdict, not
  just the count, before landing.
- **A "block layout" residual can be a logic bug.** LoadResultsDemoArchive's
  exit-reason test branched past the "item" prop load in retail: the load
  belonged inside the `if`. Read where each branch lands before blaming
  layout (`tools/cfg_compare.py`).
- **Initialization order is a lever.** `for (i = 0, live = 0; ...)`
  against `live = 0;` before the loop decides which zero comes first.
  `*stream++` for two counts can replace a cast a bot added. Try these
  before accepting a do-nothing perturbation.
- **Any brute-forced pragma or `Artificial:` shape** (grep the comment):
  remove it under the oracle, then diff. The difference it covered is usually one value with
  a natural respelling.

## Diagnose before tuning

- **A register retail picks that no neighbour in your graph explains**
  (it skips r0 with nothing live in r0) can come from a block that was
  rescheduled after allocation. A block scheduled before allocation is
  scheduled again only if an instruction in it was removed in between
  (PCode_UnlinkInstruction clears the "scheduled" flag): a coalesced copy,
  or a dead instruction the post-allocation peephole drops. Retail then
  coloured a different pre-allocation order. The oracle's `schedule` view
  lists the blocks "after the allocation". DrawStrokePlayPopup: `flags & X ?
  TRUE : FALSE` leaves a dead `& X` that gets the block rescheduled.
- **A callee-saved register that retail saves but never touches** (a
  `stfd f31`/`stw rN` in the prologue, restored in the epilogue, with no
  use in the body) is not a register-allocation tie-break and no ordering
  lever reaches it. Seen twice (UpdateModelActor, UpdateSceneViewProjection;
  a scan of every retail object found no third). How MWCC makes it: a value
  defined before a call whose only use is a dead assignment in a later
  block. The tree optimizer (IRO) normally deletes the dead assignment, so
  it survives only with dead-store elimination off (`#pragma
  opt_dead_assignments off`, `-opt nodeadstore`) or an inline-asm
  load/store/nop in the function, which disables IRO for the whole
  function. Then the pcode dead-code pass deletes the assignment in its
  block, but the def's block was already walked with liveness that still
  counted it, so the def stays; the interference graph is built from that
  same stale liveness, so the def spans the call and claims f31; the
  post-allocation peephole finally deletes the now-dead def. The save
  survives because the saved-register span is never recomputed. To
  reproduce: scope `#pragma opt_dead_assignments off`/`reset` around the
  function, read a float before the call (in a call-free block, not the
  entry block: a dead load there reorders the entry block) and compute a
  dead value from it after the call. The dead use must be arithmetic; a
  plain copy coalesces away and nothing claims the register. Which value
  retail used is unknowable: every spelling gives the same bytes. A dead
  read of a value the live code also loads gets merged with those loads
  instead. Both are matched now. When the dead float is in an inlined
  static helper (UpdateSceneViewProjection's BuildPerspectiveMtx44), the
  pragma must wrap the caller the helper is inlined into: wrapping only the
  helper's definition does not give the f31 save and made the diff worse
  (40 to 114 raw).

- **Branch duplication.** A match surprisingly low for the logic's
  simplicity often means retail duplicated a block per case/direction
  (own literals, own `GXBegin`, own `mtctr`) where the port shares one
  parameterized block via a ternary or variable. If the disasm repeats the
  sequence, the C must repeat it too.
- **Missed nested type.** Needing `offsetof(A, f) - K` to line up a
  sub-pointer means the region at `K` is its own struct embedded in `A`.
  Model it as `B *sub = (B *)((u8 *)base + K); sub->f`.
- **Prologue differs** (`clrlwi`/`subfic`/`stwux` dynamic realignment vs a
  plain `stwu`) → alignment lever under Structural, before anything else.
- **Apparently uninitialized stack read** is often a byproduct of an
  earlier `memcpy`/struct copy in the same function, not a missing
  statement.

## How MWCC picks callee-saved registers

From the MWCC decomp (`backend/Coloring.c`, `backend/CodeGen.c`):

- **Numbering.** Virtual registers are numbered parameters first, then
  named locals (in the `locals` list), then unnamed temporaries. The
  temporaries include the extra webs `split_variable_range` makes when
  `opt_lifetimes` is on. Codegen temporaries come after that.
- **Simplify.** It scans the virtual registers in increasing number,
  repeating the scan until nothing changes. Each pass pushes every node
  whose degree is below the number of free GPRs (about 29) onto a stack.
- **Select.** It pops the stack, so the last node pushed is colored
  first. A value live across a call takes the next callee-saved
  register, starting at r31.
- **So:** among values simplified in the same pass, the higher-numbered
  one gets the higher register. A long-lived, high-degree value (a
  parameter used everywhere) is pushed in a later pass and gets r31 even
  though its number is low.
- **Swapped pair.** If two callee-saved values are swapped, either their
  numbering differs (a temporary vs a named local) or one sits at the
  degree threshold in only one build. A copy that coalesces away still
  adds a node, so it can tip a value over the threshold.
- **Locals are numbered in reverse declaration order** (the first declared
  gets the highest number, so it is colored first among same-pass values).
  A parameter is always numbered below every local, so a parameter that
  retail keeps in a higher register than some local was really held in a
  local: copy it into a typed local declared first
  (`u8 *vertices = vertexBuffer;`). A `void *` copy is propagated away
  and does nothing; the typed one survives. DrawIndexedTriangles went
  from 9 to identical this way.
- **Inlined locals are numbered in reverse creation order**, and the inliner
  creates them at first use, one expansion at a time. A nested inline
  helper is expanded in a later round, so its locals are created after
  every outer expansion's. When two expansions of one helper need their
  values interleaved (copy 2's pointer above copy 1's loop counter), the
  loops were a nested helper: UpdateScorecardState matched once
  DrawScrollingBackdrop's tile loops became DrawBackdropTiles.
- **Ask the allocator why.** `tools/oracle/dump.py UNIT FUNC variants.py
  NAME "{'exchange': 'r34,r37'}"` prints, for two vregs, the
  simplification pass each was pushed in, its degree then, the neighbour
  whose removal let it in, and the registers select found free. A value
  that enters pass 1 one degree under K only because a lower-numbered
  neighbour was removed just before it swaps with a pass-2 value when
  that neighbour is renumbered above it (UpdateBlackHoleTransfer:
  declaring `basis` before `object`).
- **Forced-load temporaries number below every inline local.** A
  one-line inline whose return is a load or a call (`GetActorShape`,
  `AllocTextureAnimation`) leaves an EFORCELOAD temporary that IR
  lowering creates after all inline locals. Calling the function
  directly makes the value a named local; reading the value into a local
  of the consuming inline, declared after its counter, makes it an
  inline local above that counter (InitFrogLauncher).
- **An inline getter that keeps the value in its own local** (`SaveSlotData
  *slot = g_currentSaveSlot; return slot;`, like FrogState) moves a value
  from the named-local band into the `@` band, above the IR's
  strength-reduction temporaries (ExitVsSetupState).
- **A loop's `i++` and pointer step swapped means a number clash.** The
  first optimizer pass (`optimize_rlwinm_and_addi` in backend/Peephole.c)
  sinks each `addi rX,rX,imm` to the next use of rX or the block end, but
  stops at a store whose operand 0 has the same virtual NUMBER in any
  class: `stfs f69` holds back `i++` when `i` is GPR 69. Find the store
  numbers in the loop block, then move `i` off them by one value fewer (or
  more) below it; replay the colouring first to see which numbers keep it
  (AdvanceStrokePlayTurn).
- **`T *p = g_global;` can cost two numbers.** Copy propagation treats it
  as a variable copy and rewrites the reads before the next store to
  `g_global`, which CSE turns into a temporary; the later reads keep `p`.
  `(T *)g_global` makes the right side a conversion: one value, one
  number, same code (AdvanceStrokePlayTurn).
- **"Remove any one of these coalesced nodes" means a value retail never
  had.** When trace.search's only fixes are removals of argument copies
  in one region, look there for a local that only relays a value into a
  call (`id = x->shapeIndex; Append(child, id, ...)`): its webs leave
  coalesced copies that never leave the graph. Pass the expression
  straight through (TickChomp).
- **Check the bands before spelling.** Replay (`trace.replay_many`) every
  order that keeps named locals, `@` temporaries and codegen values in
  their bands; if none is exact, no declaration order can do it and the
  graph or a value's band has to change.
- **A function-scope local shared by two blocks is split.** The lifetimes
  pass gives the second web its own temporary (`@N`), coloured on its
  own; one local per block keeps each a named local (UpdateVsSetupWizard's
  `nextActive`).
- **Keep a plain `static` helper's out-of-line copy if retail compiled
  it.** When retail's `.sdata2` starts with that helper's constants, the
  copy existed and was only dead-stripped at link; `static inline`
  reorders the pool and breaks relocations elsewhere (BuildAimTrails).
- **Simulate before you edit.** `coloring_trace.py --all` dumps the whole
  graph, and `tools/coloring_sim.py` replays simplify and select on it
  (reproducing 1.3.2 exactly). Import it to renumber nodes or add edges until it
  produces retail's registers. That says what the source must change
  (which value is numbered above which, or which pair must overlap)
  before any source is touched.
- **See it directly.** `python tools/coloring_trace.py src/<unit>.c <Func>`
  runs the real 1.3.2 compile under gdb and prints each GPR virtual
  register: its variable (`@N` is a split range), degree, neighbors and
  the register it got, in coloring order, plus K (29 in a normal
  function). A value one conflict short of K is simplified early and gets
  the lower register. The release compiler's own PCode listing is an
  empty stub, so `#pragma debug_listing on` prints nothing.

## Declarations and scope

- **Named local or temporary decides a callee-saved register.** MWCC
  numbers virtual registers arguments first, then named locals, then
  compiler temporaries (including an inline helper's parameters and
  locals). Simplify pushes nodes in number order and coloring pops the
  stack, so temporaries are colored first; a value that lives across a
  call takes the lowest callee-saved register already claimed that no
  colored neighbor holds. Result: a named local ends up LOWER (r24 where
  retail has r27) than the same value as a temporary. When retail's
  register for a call-spanning value is higher than ours, write the value
  inline (`Fn(g_table[GetLanguage()][3])` instead of a `texts` local) or
  pass its address into a small static inline helper that does the work;
  when retail's is lower, name it. Confirmed: DrawHelpPopup (both fixes),
  AlignActorToTrackSegment's `prev` local (the other direction).
- **Parameter type over cast-local.** To give a `void *` parameter its
  real struct type, retype the parameter (and its prototype) instead of
  adding `RealType *x = (RealType *)arg;` - the extra local can flip
  callee-saved register assignment.
- **Initialized declaration vs. later assignment picks the register.** A
  scalar written as `f32 rx1 = rx0 - 1.0f;` and the same scalar declared
  bare and assigned where it is first needed colour differently even
  when the schedule is identical; MWCC schedules before it allocates and
  the assignment's position changes the value's place in that order.
  Confirmed: perlin/noise.c noise2 went from a rx0/rx1 register swap to
  byte-identical by moving `rx1 = ...; ry1 = ...;` after `sx`/`sy`; noise3's
  integer half matched only once every scalar was declared bare and
  assigned. Try both forms for each tied pair, and try the assignment at
  each statement position between its definition and first use.
- **Declaration order sets stack slots.** For 2+ struct/`Vec` locals passed
  by pointer, slots follow DECLARATION order, independent of fill order.
  Fix declaration order first (check the `addi rN,r1,0xXX` setup), then
  separately re-check fill-statement order; doing only one can regress.
  Moving an unrelated scalar's computation is a separate lever - don't
  conflate the two.
- **The exact slot rule (gc2 StackFrame.c assign_locals_to_memory).**
  Memory locals are laid out upward from 0x8 in power-of-two size classes
  (<=1, <=2, <=4, <=8, ... <=512 bytes, then larger), and within a class in
  REVERSE declaration order: of a 12-byte and a 16-byte struct, the one
  declared later sits lower. A size class jump explains "declaration order
  had no effect". An unreferenced 4-byte gap in retail is a second 4-byte
  object (one the optimizer still referenced), not padding.
- **Int-to-float temporaries are freed only at a branch or label**
  (CodeGen.c maketemporary/free_temporaries). Two `(f32)` conversions with
  no branch between them take two 8-byte slots at the top of the frame;
  retail with one slot had a branch between them. Moving one conversion
  past an `if` (e.g. `x += advance;` at the end of the loop body) shares the
  slot (DrawTextScaledAbout 50 -> 41).
- **A retail slot no instruction touches** is a local the code still
  referenced when the frame was fixed. gc2 lays the frame out from the
  code after register allocation (compute_frame_sizes), and only the
  peephole pass after it deletes dead code. A load stored straight back
  (`width = *(s32 *) &width;`, placed outside the prologue block) keeps the
  slot; the peephole then deletes the store (L_S) and the dead load,
  leaving no code. Give it a one-line `Artificial:` comment. Find the slot's owner by comparing
  with a sibling function's frame (DrawTextScaledAbout's 0xc is DrawText's
  `width`: 41 -> 0). Read the frame with the oracle's raw trace
  (`fr.local name= offset= size= used=`).
- **A pair that wants to be an array is a struct.** When a sweep closes
  part of a gap by turning two scalars into a two-element array, land a
  struct instead (a `Vec` for an x/z delta): it gives the same code
  without inventing an indexable array. TickChomp's dx/dz: `Vec delta`.
  Arrays and structs are different levers (only an array can be indexed
  by a variable), so try both.
- **Field access over offsets, and how to keep it matching.** Prefer
  `foo->mbr` to `*(T *)((u8 *)foo + offsetof(Foo, mbr))`, and either to a
  raw `+ 0x123`. When the typed form only swaps registers (the walking
  pointer of a strength-reduced `p->arr[i]` against the base), read the
  base through an inline getter (`SceneActorPool()`): its return value is
  numbered after the compiler's temporaries (CollectSweepHits). When a loop
  shared by several functions needs a byte cursor, the same loop as one
  inline helper indexing the field often matches (SkyDome, FreeOctreeRoot).
- **`inline` on a global function inlines it past -inline auto's limits.**
  When a rewrite that fixes a callee (writing an asm helper out as
  statements, say) makes it too big to be auto-inlined into its caller,
  declare the definition `inline`: MWCC still emits the out-of-line copy
  and inlines the calls. SampleAnimBoneTrack (matching) and
  SampleAnimBoneTree (128 -> 11, equivalent).
- **A value read unset belongs to an inline helper.** When asm_equiv fails
  because a register comes from function entry (a local the compiler
  thinks can be read before it is set), retail's register often needs
  that local numbered after the compiler's temporaries: make the loop
  that sets it an inline helper returning it (InitFrogLauncher's fifth
  texture, equivalent). An identity inline on a value (`PassActor`)
  numbers it the same way; give that one a one-line `Artificial:`
  comment (TickFrozo,
  TickBubbleGhost 85 -> 29).
- **Output-pointer pairs.** `SinCosPoly(&s, &c, a)` callers: retail puts
  cos at the lower stack address, so declare `f32 c, s;` (cos first) and
  keep the call unchanged. Untested candidate:
  `src/dsp/GenerateDomeConeMesh.c` (declares `sin, cos`).
- **Rotated stack slots across scopes mean a missing inlined helper.** The
  function's own locals (nested blocks included) are laid out before those
  of inlined bodies, which follow in inlining order. When retail puts one
  block's locals after an inlined helper's (e.g. its `Vec`s and an inlined
  matrix sit below the helper's), move just that block's stack locals into a
  `static inline` helper. Keep the register-only part in the caller: a body
  made small enough gets auto-inlined into its callers (check that their
  frame sizes stay put). UpdateTrajectoryLandingSearchMovementState 32 -> 19.
  The same reading works in reverse for a 4-byte local: when retail puts a
  block's out-parameter (`void *hitOut`) below a later block's scalar, the
  first block was an inline helper. DispatchActorMovementState went from
  non-equivalent to equivalent once case 16's ground check and case 33's
  wall push-out became helpers; TickSalamander 202 -> 189 the same way.
- **Pool order tells a separate helper from code written in place.** A
  static helper that MWCC inlines still registers its float constants
  before the caller's own, so its literal sits early in `.sdata2`. Writing
  that helper's body into the caller moves the literal behind the caller's
  constants and shifts every later pool reference (check with
  `section_by_name(data, '.sdata2')` in `tools/elfutil.py`). If retail's
  pool has the literal early, keep the helper even when the stack slots
  suggest otherwise (TickSalamander's HoldRider).
- **A local's position relative to a large array** can shift the array's
  stack offset even when unrelated. Match the reference source's
  declaration order when one exists.
- **Inlined helpers' locals take slots in inline order, before the
  caller's own arrays.** A caller-scope array declared first still lands
  above them. To reorder slots, move the block into its own inline helper.
  Two inlined copies of a helper that share one slot in retail mean the
  buffer was declared once in the caller and passed in (ChampionIntro's
  `pivot`). The same goes for one helper's scratch that retail places next
  to a caller-scope local: declare it in the caller and pass it in
  (UpdateJumpToFly's track-step `delta` beside `nodePos`, 40 -> 26,
  equivalent). `python tools/stack_slot_map.py <unit> <Func>` pairs retail's
  and our `N(r1)` offsets, so you see which local moved.
- **Identical code in sibling functions is a lost helper.** A block copied
  verbatim into 2-3 functions (the swing states' spark at the shape
  midpoint) was one inline helper in retail; extracting it fixed
  UpdateSwingTrajectory's frame (139 -> 94) and kept the siblings at 0.
  Give the helper's scratch struct (a GroundProbe) to the innermost helper
  that uses it.
- **A helper argument written `-x` negates at the call.** If retail loads
  `x` early but `fneg`s it late, at the store, the original filled the
  struct in place (`plane.d = -n->extentMax.y;`), not through a
  `MakePlane(&p, ny, -h)` helper. Cap planes in SweepCollision: three
  functions, two now equivalent.
- **Force scalars onto the stack with a local struct.** When retail keeps
  a counter or index in a stack slot (`lwz`/`stw` at `N(r1)` around each
  use) where ours holds it in a register, group those locals in one
  struct: `struct { s32 player; s32 rowBase; } row;` and use
  `row.player`. It compiles like the permuter's `s32 slot[2]` array but
  keeps real names, so it is not an artificial shape. Confirmed:
  game/Results.c DrawResultsScreen (85 to 65, identical to the slot[2]
  form). If the permuter lands an `x[2]` array of unrelated scalars,
  rewrite it this way.
- **Rescope a local to its tightest live-range block** (inside the `if` or
  loop that uses it) instead of function-top.
- **The opposite works too: hoist a block-scoped local to function scope**
  (bare declaration at the top, the assignment left in place). Hoists stack:
  re-run after each one that helps. Matched ScatterTreeTextureOffsets and,
  with a second hoist, UpdateTexturedSurfaceRollMovementState.
- **Split initializers off the top declarations** (`T *a; U *b;` then
  `a = ...; b = ...;` in the original order) and permute the bare
  declarations: a different axis from reordering `T *a = ...;` lines.
  Matched TickFrozoSwing and LoadSaveSlotSelectTextureAssets (a returned
  pointer declared before the loop counter).
- **Copy a matched sibling's spelling** of the same statement before
  inventing one (`preset->unk25 + (MTRandomSmall() & 1) - 1`).
- **Exact typedef matters.** `s32` vs `int` can pick a different saved
  register. Not guaranteed to help.
- **Trust a reference decomp's parameter types** (width, signedness) over
  types inferred from call-site register usage.
- **Where an inline function's out-of-line copy lands (unit layout).** With
  `-inline auto,deferred` functions come out in reverse definition order. A
  function declared `inline` gets an out-of-line copy (WEAK) emitted right
  after the first function that still calls it. A plain function that passes
  auto-inline (CInline.c check_statement_count_and_locals_size: at most 15
  statements, labels/nops excluded, locals at most 0x400 bytes) is emitted
  GLOBAL at its own definition and is still inlined into callers. So a retail
  GLOBAL function that is also inlined, sitting at its source position, is a
  plain function of 15 statements or fewer: move bulk into a static inline
  helper (OctreeCollision's ClassifyBoxVsPlanes: its 24 corner stores became
  GetNodeBoxCorners, which put the copy where retail has it and let the unit
  go Matching). Per-function rawdiff cannot see this; `ninja build/GKREB2/ok`
  can.
- **Linkage is a codegen lever.** CodeWarrior aggressively inlines a
  `static` function only when it has exactly one call site. Changing
  `static`/extern or the number of call sites can add or remove an
  out-of-line copy. Treat it as an experiment; confirm with `nm` sizes.
- **Extracting a helper can make the caller auto-inlinable.** Under
  `-inline auto`, any function of at most 30 statements (an inlined call
  counts as one) and at most 1024 bytes of locals is inlined into later
  callers in the unit (gc2 `CInline_IsSmallFunction`). Moving a loop into a
  helper can push a function under 30, so its caller grows: always
  rawdiff the whole unit, not just the function. When retail doesn't
  inline it, wrap the function in `#pragma auto_inline off` /
  `#pragma auto_inline reset` (DrawVsArenaPlayerRows, which
  UpdateVsArenaState otherwise inlines).
- **An inline helper's locals are numbered late.** Locals of an inlined
  function are created at expansion, after the caller's own locals, so
  moving values into a helper changes the colouring order the way no
  declaration order in the caller can.
- **No helper-plus-wrapper pairs.** A global function that a retail address
  has, and that same-file code also uses inline, is ONE global definition:
  `-inline auto` inlines it into its callers in the same file and still
  emits the out-of-line copy for other files. Never write a `static inline`
  helper plus a global whose body only calls it. FindNthChildOfType,
  DecompressLzBuffer and eight more were folded this way, byte-identically.
- **A candidate that makes MWCC inline the function into a caller** (the
  caller's length jumps, its `bl` to it disappears) keeps its gain under
  `#pragma dont_inline on` ... `reset` around the function's DEFINITION
  (wrapping the caller does nothing). Retail calls it out of line, so this
  restores retail's call structure. Check the next level up too: a callee
  kept out of line can make its caller small enough to be inlined in turn
  (TestLocalSweepVsFacePlaneAndPolygon and TestSweepVsFaceMesh share one
  region in game/SweepCollision.c for that reason).

## Statement and expression order

- **Spelling levers that matched ActorMovement functions (Oct 2026):**
  - `x / 128.0f` and `x * 0.0078125f` compile to the same multiply but
    with the operands in the other order (division puts the value first).
    `tools`-style sweep: try every `* 2^-n` <-> `/ 2^n` one at a time.
  - A flag stored as `f() == 0` (`cntlzw`/`srwi`) where retail keeps the
    raw result in a saved register and tests it later: store the result
    and compare against 0 at the use.
  - `u8 c = p->n + 1; p->n = c;` where retail stores the unmasked sum and
    compares the masked byte: `u8 c = ++p->n;`.
  - `x->f = (r & 7) + x->f + 4` vs `x->f += (r & 7) + 4`: the add order
    follows the spelling.
  - Two squared lengths computed into locals: their order of computation
    picks which gets the lower float register.
  - **XZ distance tests are written in place.** When retail loads a
    coordinate, subtracts into the same float register and squares it
    there (`lfs f3; fsubs f3,f3,f0; fmuls f3,f3,f3; fmadds f3,...,f3`),
    spell it `dx = a->x; dz = a->z; dx -= b->x; dz -= b->z; dx *= dx;
    dx += dz * dz;` instead of `dz * dz + dx * dx` over two differences.
    Then fix `dx`/`dz` register order with declaration order. This matched
    LaunchPadCatchPlayer, TickBubbleGhostPairState (GadgetPlayerRange.h)
    and HitSpiderWeb, and is how the already-matched HitSwitch is written.
- **One inline level, one `return 0`.** When retail's failure branches all
  land on an inlined helper's own `li r0,0` (its "return 0" block) and ours
  jump past it, the checks and the helper body were one inline function in
  retail. Nesting an inline inside another gives each its own `return 0`
  block. Copy the inner body into a single helper that ends in one
  `return 0` (UpdateGroundLedgeProbeMovementState: leaf search plus
  LaunchLedgeMarker's body, 5 -> 0).
- **A variable reused across switch cases may be two variables in
  retail.** A function-scope local that one case uses as its own (e.g. a
  player index set at the top of cases 6-9 and also used as a loop
  counter elsewhere) can take a different register than retail. Give the
  case its own block-scoped local. UpdateVsArenaSetupState went 73 -> 34.
- **A distinct local per reload.** When one local is reloaded at several
  sites and retail's last site uses another register, retail may have
  had a separate variable there (BuildTrackKeys: `prev` declared next to
  `cur` matched it).
- **Stack slots follow declaration order, first declared highest.** Read
  retail's `addi rX, r1, off` for each local, sort by offset, and declare
  in that order (hoisting block-scoped Vecs/GroundProbes to the top when
  retail's layout needs it). Brute-force the permutations of up to 5
  struct locals with a variant script; UpdateYBlendMovementState's five
  GroundProbes went 59 -> 30 raw that way.
- **A ternary whose arms are enum constants stays a branch.** MWCC folds
  `x == 0 ? 1 : 2` into arithmetic (`cntlzw`/`extrwi`/`neg`), and
  `v = 2; if (x == 0) v = 1;` branches but loads the call's other
  arguments after the join. `pass == 0 ? GX_CULL_FRONT : GX_CULL_BACK`
  branches with the option id loaded before it, as retail does
  (DrawDoubleSpinShape 4 -> 0, DrawRingStrip 8 -> 4).
- **An inlined asm helper has a fixed instruction order.** If retail's
  copy of CrossVec (or any PsVec asm helper) loads its operands in
  another order than ours, the call's arguments are swapped, which for a
  cross product is a sign bug: StepBubbleTowerTurn was
  `CrossVec(&dir, &up, ...)` where retail has `CrossVec(&up, &dir, ...)`.
- **Commutative operand order** (`&`, `|`, `fmuls`) is usually canonicalized
  by MWCC, so swapping source operands often does nothing. It can matter
  when both sides cost the same: the front end evaluates the costlier child
  first and breaks ties right-first (ARM-MWCC research, below), so try the
  swap once on `+`/`*` with equal-cost sides. Otherwise compute one
  operand into its own named local in a separate statement BEFORE the full
  expression. Direction matters - try each operand.
- **Integer `add rD,rA,rB` operand order is set by operand COST**
  (`optimizecomm` in the decomp's frontend/CExpr.c: the sides of an int add
  are swapped when the left costs more than the right). A plain local costs
  least, so `g[i + j].f + dx` emits `add rD, dx, field`. To keep a field
  first as retail does, make the field cheaper (index the array with ONE
  variable) and/or the other side costlier: write the offset inline
  (`(4 - column) * 24`) instead of through a local, and prefer a multiply
  over a shift (`((v * 8) << 16) / 512` keeps the field first where
  `(v << 19) / 512` does not, with identical instructions). Check candidate
  forms in a tiny scratch file built with the unit's flags: it takes
  seconds. DrawResultsScreen went 36 -> 28 this way. A loop-carried
  variable (`y + slide`) has no natural costlier form found yet.
- **An argument register retail never touches is a live argument.** If
  retail picks r5 for an early temporary where ours uses r4, look for a
  later call that takes the incoming argument unchanged in the same slot
  (`node->callback(node, item)`): passing it costs no instruction but keeps
  r4 live up to the call. DrawLightningBolt matched this way.
- **Call a value-returning helper inside the expression, not through a
  temporary.** `speed += 0.5f * MTRandomFloat() * RandomSign();` matched
  UpdateDinoBirdState where `sign = RandomSign();` and every operand order
  left an fmadds with swapped multiplicands; MWCC still calls RandomSign
  first. The same change took TickFrogLauncher from 27 to 24.
- **Inline a call's return as the next call's argument**
  (`Fn2(a, Fn(...))`) instead of naming it, when the residual is an extra
  `mr` at that call.
- **Argument-load order at a call: reorder the callee's prototype.** Int
  and float arguments are numbered separately (r3.. and f1..), so moving
  all the floats ahead of (or behind) the ints keeps every argument in the
  same register and the callee's bytes unchanged, while the caller
  evaluates the arguments in the new source order. Use it when a caller's
  only residual is argument setup (one pointer in r4 vs r5). The order
  that matches is evidence of retail's real signature. Change the
  prototype, definition and every call site together. Confirmed:
  `DrawTextGlyphs(u32 color, f32 x, f32 y, f32 scale, char *text, s32
  styleId)` and `DrawTextCenteredInBox(u32 color, f32 x, f32 y, f32 depth,
  char *text, ...)` (closed DrawPadTriggerPopup).
- **Flip a comparison's operand order**: `const != var` sometimes matches
  where `var != const` doesn't.
- **One zero for a field and a loop counter.** When retail loads zero once
  and uses that register both for a field store and as a loop's starting
  counter (and ours has two `li rN, 0`), write the chained assignment
  `obj->flags = i = 0;` and start the loop with `for (; i < n; ...)`.
  Confirmed: game/ParticlePools.c StepTrailPool (31 -> 0).
- **A copied zero means an inlined helper.** When retail loads a zero and
  copies it (`li rA, 0` then `mr rB, rA`) where ours loads two zeros, no
  chained assignment reproduces it; inlining does. In every matched case
  the copy sits in an inlined function (ClassifyBoxVsPlanes in
  CullOctreeMeshFaces), and UpdateDelayedEmitter's copy appears as soon as
  its loop becomes a call to UpdateEmitterParticles. Look for an existing
  function with the same loop and call it. Open cases: UpdateVsArenaState,
  DrawResultsPromptPopup, TickDinoBird, AwardRandomBonus, TickFlyingWhale.
- **Statement-pair order** (e.g. flag OR vs index store): swapping two
  independent adjacent statements flips which value gets r0 vs r3.
- **Compound assignment is two levers at once.** `x += k` on a local
  with one prior definition makes the optimizer drop the local and keep
  temporaries, which changes both the scheduler's dependence graph (the
  store order) and the allocator's numbering (which value gets r3). A
  plain `x = x + k` keeps the local. To get retail's order AND registers,
  give the local two definitions and compound-assign the second from a
  separate local: `stereo = f() != 0; flags = 4; flags += stereo;`
  (MainLoop in game/GameStates.c, 8 register-only diffs -> IDENTICAL).
  Probe the two halves separately: a wrong store order with retail's
  registers wants the compound form; retail's order with rotated
  registers wants the local kept.
- **Increment order of two loop pointers.** When a diff shows a loop's
  two increments swapped (`addi rP, rP, stride` vs `addi rI, rI, 1`), move
  the body-end `p++` into the for header after `i` (`i++, p++`), or give
  a compiler-made induction value its own variable stepped in the header
  (`for (i = 0, x = 0x17; i < 3; i++, x += 0xC4)`). Closed
  SetupBallisticPowerTurnState, SetupStrokePlayTurnState, StepRailRide and
  DrawPicwickScreenFrame.
- **A load retail does early is a local.** When retail loads a field
  before the code that uses it (ahead of a branch or another local's
  load), declare a local for it in that position (`u8 *childExtra =
  body->child->extraData;` before `next`), and use a pointer the function
  already fetched instead of fetching it again (`rec` not `rec2`).
  TickTinyTeeHolding 130 -> equivalent, SetupLevelStateTurn equivalent.
- **Zero-init order decides whether a register swap is provable.** When two
  counters both start at 0 and only their registers differ, check the
  order of their `li rN, 0` lines. If ours are in the opposite order,
  asm_equiv can't prove it. Move the inits to put them in retail's order
  (e.g. `for (segment = 0, col = 0; ...)` instead of `col = 0;` before
  the loop). The swap is then a pure rename and EQUIVALENT, even if
  rawdiff goes up (DrawFadingRing, 4 not equivalent -> 6 equivalent).
- **Index literal form**: `(idx + 1) * 8` vs `idx * 8 + 8` changes whether
  the `addi` folds into the D-form load/store offset.
- **Don't cache a pointer/struct field in a local.** Retail usually
  re-reads the full dereference chain before each use (the tell: repeated
  identical `lwz`). For a plain scalar GLOBAL the opposite sometimes
  holds - diff both ways.
- **Read a field through an accessor.** `x = GetCatapult(rec);` with
  `static inline Actor *GetCatapult(PlayerState *rec) { return rec->catapult; }`
  instead of `x = rec->catapult;`: the call boundary colors registers
  differently even fully inlined. Retail clearly had such accessors - the
  permuter keeps finding them (TickFlyingWhale 47 -> 14, HandleBottleCapGalleryInput
  58 -> 30, TickTinyTeeHolding 27 -> 17, ...). `python tools/accessor_search.py`
  tries one at every `x = p->field;`. Give a hit a real name, then try it at the
  file's other reads of that field and keep the sites that compile the same.
  Parameter types matter: an array index as `s32` instead of `int` broke
  UpdateVsSetupWizard's (48 -> 806).
- **Name a pointer that is indexed twice.** The exception to the rule
  above: `f32 *coords = &v->x; x = coords[a]; y = coords[b];` instead of
  `(&v->x)[a]` and `(&v->x)[b]` took OctreeCollision's IsInsidePolygon
  callers from 124/49 to 1/0. Conversely, dropping a `vertices = node->vertices`
  local used only as an array base can help (PushSphereOutOfLeafFaces
  104 -> 81). Try both directions.
- **Load-both-then-store-both copies**: two field-to-field assignments that
  compile interleaved can be forced into a block move with one named
  struct typedef: `*(PairType *)&dst->a = *(PairType *)src;`. An anonymous
  struct at each cast is rejected. Confirmed project-wide convention:
  `typedef struct { u32 a, b; } WordPair;` declared locally in the file,
  used for exactly 2 adjacent 4-byte fields (works either direction -
  struct-to-struct or raw-offset-cast-to-raw-offset-cast). Confirmed
  fixes: game/fn_8005B3BC.c (r5-vs-r6, 14/41->0),
  game/DisableBombHold.c's fn_8005B354 (r6-vs-r7,
  14/34->0), game/InitActorExtraDataDefaults.c's
  MaybeInitActorExtraDataDefaults (asymmetric 2-then-1 scheduling gap,
  5/192 bytes->0). Try this FIRST whenever a diff shows the same 2
  fields' loads/stores reordered or split differently than retail,
  before other statement-order guessing - 100% hit rate so far.

- **Squared distance where each value keeps one register.** When retail's
  `dx*dx + dz*dz` test keeps every value in the register it was loaded
  into (`lfs f3` ... `fsubs f3,f3,f0` ... `fmuls f3,f3,f3`,
  `fmadds f3,f2,f2,f3`) and ours lands the sum in a fresh `f1`, write the
  deltas and the sum in place, with `dz` declared before `dx`:
  `dx = a.x; dx -= b.x; dz = a.z; dz -= b.z; dx *= dx; dx += dz * dz;
  if (dx < r2)`. Closed HitSwitch, TryPickUpItem, HitSpinSwitch,
  HitSpinSwitchBase and TickUfo at once.
- **Stacked: compound product plus a later declaration swap.**
  StepSpiderwebRebound needed `amplitude = a * b; amplitude *= remaining;`
  (fixes the product's register) AND `angle` declared before `speed` in a
  later block (fixes the swap the first change causes there). Each alone
  scored lower than the original; when a lever fixes its own spot but
  breaks a later block, try a declaration swap in that block next.
- **Interleave a callee's float and int parameters.** When a caller's
  only residual is argument loads in a different order before a `bl`,
  reorder the callee's prototype (definition and every call site too) so
  floats move past ints or back: the registers do not change, only the
  evaluation order. `python tools/proto_interleave.py <func> <header>
  <def.c>` tries every interleaving and reports each caller's change.
  The text drawers all want floats first (DrawText, DrawTextGlyphs,
  DrawTextScaledAbout), as does PlaySfxAtPositionA; weigh every caller,
  since one prototype serves them all.
- **Work on the parameter itself.** When retail's delta lands in the
  register the subtrahend was loaded into, and a parameter feeds it,
  subtract into the parameter (`x -= monster->pos.x; ... x *= inv;`)
  instead of a new `dx` local (AddBlizzardMonsterLaunch, 98.5 -> 100).
- **A constant held in a local.** `f32 frameDt = 1.0f / 30.0f;` used at
  every site (instead of the literal) recolors the constant against the
  int-to-float bias; closed UpdateWorldHubState.
- **`fabsf` written in place.** When retail shows `fmr fA, fB` then
  `ps_abs fA, fA` and ours puts the abs in a fresh register (`ps_abs f1,
  fA`), take the abs of an assignment: `speedAbs = fabsf(speed =
  extra->rootDelta.z);`, with `speed` used afterwards. For a value used only
  through its abs, abs the call directly: `f32 r = fabsf(SinPoly(t));`.
  Closed TickClod and UpdateActorWalker. Grep near-miss diffs for
  `ps_abs fN, fN <> ps_abs fM, fN` to find more.
- **Halve by dividing.** `k / 2.0f * x` compiles to the same `fmuls` by
  0.5 as `k * 0.5f * x`, but loads `k` before the pooled 0.5 (retail's
  order); closed UpdateSceneViewDuel. Try it whenever a `* 0.5f` product
  has its two loads swapped. It also fixes the operands of the `fmuls`
  itself: `dot / 2.0f` gives `fmuls fD, dot, half` where `dot * 0.5f` gives
  `fmuls fD, half, dot` (UpdateTrajectoryGroundNormalMovementState became
  equivalent once both of its copies were spelled this way; one alone
  changed nothing).
- **`a += expr` vs `a = expr + a`** changes which register holds the reload
  of `a`; closed the duel distance spring.
- **Color bytes through a `GXColor` value.** When retail loads the four
  `GXColor4u8` bytes into descending registers (c[0] in r7 ... c[3] in r4)
  and ours ascend, read the fields of a `GXColor` local
  (`GXColor4u8(color.r, color.g, color.b, color.a)`) instead of indexing a
  `u8 *` or going through a `GXColor *`. Closed DrawParticleTaskQuads.
- **Bare float test.** `if (p->roll)` instead of `if (p->roll != 0.0f)`
  loads the value before the 0.0f constant (fixes swapped `fcmpu`
  operands, which `0.0f != x` does not).
- **Own counter per loop.** A later loop that reuses `i` can take its own
  `j`; where it is declared picks the registers (BuildOctreeCollisionLeaf).
- **Post-increment inside the subscript.** `hits[found++] = v;` keeps a
  byte-offset induction with an indexed store where `hits[found] = v;
  found++;` folds the base into a pointer (StartTableSearch); likewise
  `return hits[cursor++];` over a cursor local.
- **100% fuzzy is not byte-identical.** Two SDA loads with swapped targets
  score 100% (the instructions differ only by relocation). Before flipping a
  unit, rawdiff every function and read each `relocation differs` whose two
  sides are both real names; then check the DOL.

## Types and instruction form

- **Signedness picks the compare.** `cmpwi` vs `cmplwi` follows the C type
  of the compared value (`s8`/`s16` vs `u8`/`u16`).
- **Loop counters are `int`, not `s32`.** In this SDK `s32` is `long`, and
  MWCC treats the two differently: an unrolled `for (i = 0; i < N; i++)` with
  an `s32` counter keeps an unfolded entry guard (`li rX,0; cmpwi rX,N; bge`)
  that retail never has, while an `int` counter folds it away and still gets
  retail's signed tail compare (`cmpwi`, which a `u32` counter turns into
  `cmplwi`). InitVsArenaState 82.93 -> 84.93% from `int` counters alone,
  after `s32` had made it worse. When a type change that should help
  regresses, diff our own object before/after it: the extra instructions
  show what the compiler did that retail didn't.
- **Width slips show up as extensions.** A `clrlwi`/`extsh`/`extsb` on our
  side only means a narrower type than retail's: `s16` loop counters
  (SpawnMeshParticleBurstActor 89.69 -> 94.63% as `s32`), `s32` parameters
  passed on to a `u16` parameter (InitTinyTee 93.23 -> 94.57% as `u16`).
  One on retail's side only means our type is wider than retail's.
- **Locals copied from narrow fields are `int`.** `s8 idx = rec->padSlotIndex;`
  or `s16 id = table[i];` makes MWCC re-extend the value at each use (and a
  `(u16)` cast at a call adds a `clrlwi`); retail copies the field into an
  `int` and passes it as is. The value is unchanged (the field load already
  sign-extends), so this is safe wherever the local is only read. Ten such
  locals across the movement states and UpdateLevelState gave 0.1-0.6% each.
  Greedy trials are order-dependent: run a second pass over rejected edits.
- **Materialize a loaded byte into a plain `s32` local** to drop a stray
  `extsb` before a signed `cmpwi`.
- **Byte-typed shift operand forces `clrlslwi`.** Where retail re-masks and
  shifts (`clrlslwi`) but you get a bare `slwi`, declare the value `u8` (if
  its range justifies it) and shift the variable itself (`idx << 2`), not a
  re-stated `(x & 0x1F) << 2`.
- **One combined offset expression.** `FIELD(ctx, T, 0xAC + (idx << 2))`
  folds into `add` + immediate-offset `lwz`; two chained pointer additions
  give `addi` + indexed `lwzx`.
- **Struct subscript instead of raw pointer arithmetic.** MWCC folds
  `base + i*stride + off` into indexed `lwzx`/`stwx` however the
  arithmetic is decomposed. Fix: cast to a struct sized exactly `stride`
  and write `arr[i].field`. If `off >= stride`, use
  `arr[i + off/stride]` with the remainder field. With a dynamic index and
  no compile-time stride, use one subscript expression directly on the
  original pointer (no intermediate pointer local). A few retail
  functions really do use indexed addressing - check before forcing.
- **`rlwimi` with a materialized register means a real bitfield.** Hand
  `&=`/`|=` masking gives `rlwinm`. If retail shows `rlwimi rX, rY` with rY
  holding a small constant (often 0, reused), declare a
  `struct { u8 f:N; ... }` bitfield and assign `s->f = 0;`. PPC/MWCC
  bitfields are MSB-first: the first-declared field owns the highest bits,
  so a flag at `0x01` is declared LAST.
- **Single-bit clear as `&= ~(1 << n)`**, not a precomputed mask literal.
- **Declared return type** can change scratch-register assignment even
  with no `return` statement (e.g. `u32` instead of `void`).
- **Drop mathematically redundant masks.** `(count * 4) & 0xFFFC` as a
  `GXBegin` vertex count perturbs argument scheduling; any no-op mask does.
  Remove it entirely.
- **Write SDK idioms the way the SDK does.** Hand-expanded SDK macros
  can compile to the same instructions in a different order. RenderEngine_init
  matched only with `VIPadFrameBufferWidth(mode->fbWidth) * mode->xfbHeight
  * VI_DISPLAY_PIX_SZ`: reading the size through `mode` gave `mode`'s
  `addi` the scheduling height to issue before the loop pointer's `mr`,
  even though MWCC folds the loads back to the base register. When a
  residual sits near SDK-style code (video, GX, card, DVD setup), check
  the SDK's demo/library source for the idiom and its macros.
- **Write a plain literal when a macro emits the wrong load form.** If an
  `OS_INTERRUPTMASK()`-style macro produces `li` where retail has `lis`,
  write the literal value directly.
- **Struct-by-value in one expression**
  (`Fn(*(StructType *)&someExternWord)`) avoids an extra stack copy that a
  named local adds.

## Control flow

- **Gotos are usually an inline or an if/else in disguise.** A `goto` out of
  a nested search loop is a `static inline` helper that `return`s the hit; a
  `goto` that skips a block is an `if/else`. Restoring the structure raised
  UpdateTrajectoryFallbackSearchMovementState 94.59 -> 94.99% and also exposed
  a real logic divergence the gotos had hidden (a branch retail returns from
  fell into the search). Check the retail branch targets of each path while
  restructuring: the label layout often shows which blocks were siblings.
- **Hand-copied helper bodies hide shared bugs.** When the same 10+ line
  block appears at several call sites and a header already has it as an
  inline, use the inline: seven copies of the frog's turn-toward-motion code
  all passed a single `Vec` to `GetAttachPointPositions(.., 2, ..)` (which
  writes two), and calling the fixed inline raised five movement states by
  0.4-2.6%. Look for out-parameters sized for one element where the call
  asks for N.

- **Positive-condition nesting removes a needless `cror`.** Replace
  `if (cond) continue;`/`if (cond) return X;` (float or `A && B` conditions)
  with `if (!cond) { ...rest... }`. Also try splitting `A && B` into nested
  `if`s when the diff shows an extra or missing `b` after a `cror`.
- **Single shared return.** Retail funnels early-outs to one
  return-value-set plus epilogue. Use nested `if`s falling through to one
  trailing `return`. If a result variable is needed, declare it
  uninitialized and assign the fallback in an explicit `else` -
  initializing it at declaration can produce an inline `beqlr`/`bgelr`
  instead of the shared tail.
- **Branch-free abs (`srawi rX, rY, 31` / `xor` / `subf`) means an `int`.**
  MWCC emits that sequence for the absolute value of a 32-bit `int`
  (`if (v < 0) v = -v;` or a ternary); on an `s16`/`s8` operand it compares
  and branches instead. Copy a short into an `s32` local first, then negate
  it; never write the xor/shift trick by hand (BillboardNumberActor).
- **Ternary vs `if` assignment.** `x = c ? a : b;` and `if (c) x = a; else
  x = b;` (or `if (x < 0) x = -x;` vs `x = (x < 0) ? -x : x;`) compile to
  different code, and the difference can move a whole function's register
  coloring when it sits in an inlined helper. Try the other form before
  reaching for an artificial perturbation: in Slimy.c it replaced two
  permuter junk perturbations and beat them (436 -> 217, 420 -> 287).
- **`switch` vs `if/else if`.** `bge`-style range comparisons for a small
  dispatch mean a real `switch`; an `if` chain gives sequential equality
  tests.
- **`case` declaration order sets case BODY layout** independently of the
  compare tree. For a small range, try the orderings (ascending,
  descending, test order).
- **Fold a pre-switch early-return `if` on one of the switch's own values
  into the switch** as a case. Put an empty-body case LAST; an empty case
  elsewhere can leave a dead `blr`. Prefer `break` over `return` there.
- **Unfolded zero start index = chained zero through a loop-modified
  variable.** When retail starts a loop's strength-reduced pointers from a
  register holding 0 (`li rA, 0` then `mulli`/`slwi` of rA, the counter in
  its own `li rB, 0`), the counter was initialized by a chain whose inner
  variable the loop also writes: `for (i = x = 0; ...) { ... x++; }`. The
  comma form `i = 0, x = 0` and a dead `x` both fold the zero. Confirmed:
  InitScorecardState (`p = bestVal = bestIdx = 0`), BuildOctreeRenderNode
  (211 -> 53, a dead `faceCount++`).
- **Chained zeros set where pointer inductions start.** Each strength-reduced
  pointer starts from the innermost variable of its counter's chain
  (`indStage = maxTexSlot = regMatChans = 0` starts indStage's pointers from
  regMatChans's register); a stored chain stores its innermost variable;
  `stage = X` starts stage's pointers from X's innermost; and the chains'
  order is the zeros' `li` order (ties go by block order). A counter started
  from the very variable it steps with merges the inductions. Sweep the
  arrangements with `tools/oracle/score.py` (0.4 s a variant) rather than by
  hand: ApplyDrawItemList matched this way after 745 hand tries.
- **`li rA, 0` then `mr rB, rA` (two zeros sharing one `li`) means inline
  locals.** The backend's value numbering merges `li` only for temporaries
  (inline locals, CSE/LICM temps); two plain locals, chained or not, always
  get two `li`s. Put the code that owns both zeros in a `static inline`
  helper (confirmed: FindNearestOctreeNode's inlined recursion,
  FindGroundReachFraction). A value retail copies from a constant register
  into a variable (`lfs f0, 0.0` then `fmr f28, f0`) is a caller variable the
  helper writes through a pointer, not a helper local.
- **Check a helper's inline cost with the oracle** when it is emitted as a
  call: `dump.py UNIT FUNC V.py NAME "{'inline_cost': 'Helper'}"` prints the
  estimate against the threshold (512 under `-inline auto`). Chained
  assignments (`*fraction = step = 0.5f`) and expressions passed straight as
  arguments instead of through a local each cut a statement's cost; a
  helper a few points over usually had one of those in retail.
- **Increment order at a loop's end is the peephole's, not the source's.**
  gc2 `Peephole.c` `adjustforward` (run in the global optimizer and again
  after the first schedule) moves each `addi rX, rX, imm` down to just
  before the next use of rX, or to the end of the block when nothing
  after it uses rX and it passed a non-addi; it stops early at a store
  whose `args[0]` register NUMBER equals rX, whatever the class (`stfs
  %f70` stops `addi %r70`). Ties then keep block order. So an increment
  followed by other code sinks below the ones written after it: write the
  step retail does first LAST (ResolveActorSweepCollision: `faceNormal++`
  after `face += len + 1`), and when a float store blocks the sink, change
  the counter's vreg number (AdvanceStrokePlayTurn: `i` declared first plus
  a named `f32 dist`). Moving the step anywhere ahead of other code changes
  nothing, which looks like "the order is fixed".
- **Counted loops (`mtctr`/`bdnz`) need a LITERAL trip count.** A
  variable bound never gets `mtctr`, even when hoisted - and hoisting can
  create an unwanted ctr loop elsewhere.
- **Loop setup after the function's last block means an early-return
  inline.** When retail computes a loop's invariants (e.g. `count * 4 +
  0xB8`) in a block just before the epilogue that jumps back to the loop
  test, with a dead `b test` left where the loop starts, the loop sat in a
  `static inline` that returned early (`if (seg < 0) return t;`). The IR
  optimizer (IroLoop.c `insert_loop_preheader`) appends the preheader at
  the tail when the loop test's only outside predecessor is a conditional
  branch; a plain `if (seg >= 0) { while ... }` leaves a `goto test` block
  that becomes the preheader in place. Any `if`/`goto` spelling in the
  caller is normalized back by `IRO_RemoveRedundantJumps`. Have the helper
  read fields it modifies itself (a by-value parameter it changes adds an
  `mr`). Fixed five DinoBird functions (910 raw diffs to 142).
- **"Hand-unrolled" loops may be MWCC's auto-unroller.** Try a plain
  single `for` loop first; the unroll factor follows the body size (next
  entry).
- **The backend's unroll factor follows the body size.** A counted loop
  with branches and no call is unrolled by the largest factor that divides
  the trip count with `(bodySize - 2) * factor <= 70` pcode instructions
  (gc2 `LoopOptimization.c unrollloopconditional`). A factor equal to the
  trip count removes the loop. Retail's tell is a `mtctr` loop of N tests
  per pass with a dead counter stepping by N-1. So if ours fully unrolls
  where retail does N per pass, our body is too small. Loads of an
  invariant value through a pointer local (`Vec *pos = &mover->pos;`) stay
  in the loop and grow it, where `&mover->pos` written in place is hoisted.
  HitBubbleTowerPart went 46 -> 27 (equivalent) by making its 2x3 nested
  loops a plain six-pass loop inside an inline helper.

- **More saved registers than retail: find the extra live values.** When
  our prologue saves more GPRs (`stmw r26` vs retail's `stw r28-r31`),
  count each saved register's uses in our object and look at the block
  where the extras are loaded. Typical causes: a field cached in a local
  across a call where retail re-reads it (`u8 cursor = state->cursor;` vs
  using `state->cursor` at each use), and a block that falls through where
  retail returns, keeping a variable (e.g. the button mask) alive into later
  code. UpdatePicwickMenuGrid 87.57 -> 91.25% from these alone, and the
  rewrite exposed an off-by-one in the list-shift animation.

- **Long runs of field stores: copy retail's store order.** In an
  initialiser that fills dozens of fields with constants, MWCC keeps the
  source order, and a different order changes which constants are live at
  once; enough overlap spills them into saved registers (`stmw` grows).
  Read retail's `st*` offsets in order and write the assignments in that
  order. CreateActorRingShapeRecord 84.33 -> 91.64% from the reorder alone.

- **Two-step global addresses mean a section base register.** When retail
  reaches a global array as `addi rA, rBase, 0x60` then `addi rA, rA, 0x110`
  (rBase loaded once from the first `.data` object), MWCC is addressing the
  file's `.data` through its section start. It does that only when the
  function addresses three or more distinct `.data` objects; with two it
  loads each global with its own `lis`/`addi`. So look for an array that is
  really two: game/Gashapon.c's last 20 rects are one picture per prize, and
  splitting them into g_gashaponPrizeRects took DrawGashaponPrizePopup from
  raw 82 to 6. A probe file with three small initialized arrays shows it.

- **A `const` pointer to a global keeps its address in a saved register.**
  `T *bank = &g_x;` is copy-propagated back into the global, so every access
  rematerializes the address. `T *const bank = &g_x;` is not: MWCC computes
  the address once into a callee-saved register and uses offsets from it.
  When retail holds a global's address in r31 for some accesses while other
  accesses to the same global rebuild it with `lis`, route the r31 ones
  through a `const` pointer and leave the rest as plain `g_x.field`.
  Confirmed: game/SoundSystem.c InitSoundBankState (raw 84 -> 0).

## Constants and pooled data

**`.sdata2` pool order follows where functions are defined, including inlined
helpers.** With deferred codegen, functions are compiled in reverse
definition order and each new constant is placed when its function is
compiled. A `static` helper that every caller inlines is still compiled at
its own definition point (and later dead-stripped by the linker), so moving
its definition moves its constants in the pool. Scene's InitSceneView had to
be a plain `static` defined after LoadStateScene for the pool (and the DOL)
to match. Compare the pools with retail's: retail's `@N` label numbers give
creation order and its addresses give placement order; when the two
disagree, a helper is defined somewhere other than where it is first used.
Argument order also sets the order within a function, so a pool that lists
`fovY` before the `/ 2.0f` constant means the float argument is evaluated
first (a floats-first prototype).

**Shared constants must be `const`.** A non-const global (e.g. a math
constant in `.sdata` such as `kQuarter`, `g_colorQuantizeScale255`) can be
written by any store through a pointer, so MWCC reloads it after stores
and keeps its load in program order. Retail's freer scheduling or reuse
of such a load (one load shared by two inlined blocks, the scale load
hoisted above the color loads) means the object is const. Declare it
`extern const` and define it `__declspec(section ".sdata") const` (kHalf's
form), make any pointer to it `const f32 *`, and compile every includer
before and after to confirm only the target units change. This closed
StepRailRide, BuildNoisePool, BuildWavePool and OpAddSceneLight.

**Anonymous vs named pooled constant.** A bare float/double literal
compiles to an anonymous pool label (`@11`) where retail references a real
named `.sdata`/`.sdata2` symbol. `rawdiff` shows
`relocation differs: target=[('lbl_ADDRESS', ...)] base=[('@N', ...)]` on
an otherwise identical word. Fix: name the address in `symbols.txt` and
reference `extern const <type> <name>;`.

- **Always `extern const`** for these; a non-const extern can reschedule
  the load. `const` plus a declaration-order swap together can close a
  constant-caching tie-break that neither closes alone.
- **Measure the whole function before and after.** For scalar float/double
  constants this is almost always a clean win. Named-global address loads
  (e.g. pooled strings) can reschedule and regress the function - revert
  if the percentage drops.
- `python tools/scan_pool_constants.py` ranks near-match functions by
  anonymous-`@N` relocation gaps.
- Only for standalone scalars referenced directly; multi-element local
  array initializers are not worth chasing this way.
- **Anonymous pool order is creation order.** This build lays `.sdata2`
  literals out in the order MWCC creates them: functions in reverse
  definition order (deferred), and within a function in expression-tree
  order. When `<.sdata2+N>` relocations are off by a constant across a
  unit, find the first slot that differs (`section_by_name` in
  `tools/elfutil.py`) and the literal that is created out of order. A
  local like `half = 48.0f * phase;` before `55.0f - half` creates 48
  first; writing `55.0f - 48.0f * phase` creates 55 first
  (DrawPlayerColorRings 55 -> 34). Retail's `@N` names in symbols.txt are
  not creation numbers; ignore them.
- **Literals pooled in an unexpected function's slot mean a plain
  `static` helper defined there.** Deferred codegen compiles a plain
  `static` (not `static inline`) function at its own source position,
  pooling its literals, then still auto-inlines it into the caller; the
  `.o` keeps an unused out-of-line copy that mwld dead-strips, and
  report.json ignores it. A `static inline` is only compiled at its call
  sites. So when a block's literals sit after a LATER-defined function's,
  move the block into a plain `static` helper defined right there, with a
  prototype before the caller. ChampionDraw's blink cursor (three
  functions to 100%, pool byte-identical) and TickFrozo's TryFrozoGrab.
  `python` scan: compare each unit's `.sdata2` words (same multiset,
  different order) to find candidates.
- **An asm block reading a file `static const` through its address**
  (`register const f32 *p = &kConst;` then `lfs fN, 0(p)`) makes MWCC emit
  a second, named copy of the constant at the end of `.sdata2`, while C uses
  of the same constant fold to the shared pool entry. If retail's pool has
  no such copy, assign the value in C to the asm block's register variable
  (`ps_0 = kConst;`) just before the block: SegmentHitsPlane matched.
- **Objdiff's fuzzy and matched-code numbers ignore pool slots.** Fixing the
  pool order makes functions byte-identical (rawdiff) but rarely moves the
  fuzzy percentage; only functions below 100% fuzzy move matched-code.
- An 8-byte hit of `0x4330000000000000`/`0x4330000080000000` is MWCC's
  int-to-float bias constant from a `(f32)` cast - not fixable. Read all 8
  bytes before judging.

**Pool order (.sdata2) differs from retail.** `python tools/pool_order_scan.py`
lists the units whose pools differ. A retail slot that no instruction
references (no label in the asm) is a constant the compiler created and
then folded away: it still took its slot at creation time. Find the
function whose constants surround it and create that literal first
(ParticlePools: retail's unlabelled 0.0f ahead of StepTrailPool's 0.05f).
Compare the two objects'
`.sdata2` word by word; when the values match but the order doesn't, pin
the order with uncalled statics. The file compiles bottom-up, so a static
at the very end is compiled first and creates its literals first. Within
one function, float literals are created before an int-to-float
conversion constant, so to get the conversion constant ahead of some
literals, put those literals in a second static placed just above the
first (WorldHub's PoolHubFirst/PoolHubSigns). To slot a literal between
two functions' constants, place the static between those functions in the
source (VsSetupWizard's PoolCursorY). A `static inline` does not work: it
has to be emitted. Mark each `@note Match: not in retail (the linker strips
it)`. Also check `.rodata`/`.data` the same way. A pool slot that matches
but a load that picks the other slot can be a real bug (Shop's swapped
-100/8400 start values), not scheduling: read the stores that follow.

## Structural

- **Stack-offset-only mismatches: read the slot map.** When asm_equiv's
  only complaints are `0xNN(r1)` offsets, list retail offset -> ours for
  every differing instruction. A one-to-many entry (one retail slot, two of
  ours) means retail reused one variable for both jobs (a scratch Vec doubling
  as a cross-product axis, a probe's matrix reused for the turn) or the
  caller owned storage that an inline helper filled twice. A one-to-one
  permutation is placement: MWCC lays locals out roughly in reverse source
  order, with an inline helper's locals placed by the helper's nesting, so a
  caller-level local that sits out of order usually belonged to an inline
  helper in retail (UpdateConveyorBeltMovementState: AimAlongMotion's `dir`;
  UpdateJumpToFlyMovementState: the downward probe as ProbeDownOnto), and a
  block-level matrix vs a function-level one flips with the declaring
  scope. Declaration order alone rarely fixes it; nesting does.

- **A fresh local fed to an inline asm input gets its own register.** The
  value read by an asm block's `register` parameter (or any asm-read
  object) is kept apart from every other such value: with N inlined
  instances the inputs take N distinct registers, spill, and nothing can
  share them (GetConveyorBeltVelocity: 28 `fabsf` instances went to
  79%). A single function-scope variable written by every instance is one
  web instead, reserved for the whole function (one register lost, an
  extra spill). Retail's reuse of one register across instances means the
  asm input was never a C value: move the computation that produces it
  into the asm block, so every FPR operand is asm-defined (a `psq_l`,
  `fsubs`, `ps_abs` block per edge matched retail's register pattern in
  all 28 places). Asm-defined values read by C are ordinary webs.
- **Slot index as `slot - 1 + offset`.** `g_actorTable[(a + b) - 1]` folds
  the -1 into the load (`lwz -4(r)`); `g_actorTable[a - 1 + b]` gives
  retail's `add; subi; slwi; lwzx` (LoadPickedActors, Motion.c).
- **A walking stream pointer.** `p += 2; p += n * 12;` keeps retail's
  in-place `addi r30, r30, 4` where `(p + 2) + n * 0x18` gets
  reassociated into `add; addi`.
- **16-byte-aligned local for a realigning prologue.** If the prologue is
  `clrlwi`/`subfic`/`stwux`, the function has a 16-byte-aligned local
  (typically a matrix). Use the aligned struct types (`AlignedMtx44` in
  `include/game/AlignedMtx44.h`, `AlignedVec4`), never a per-local
  `__attribute__((aligned(16)))`.
- **Name asm registers; never hard-code `fN`.** An inlined asm helper
  that writes `psq_l f3, 0(a)` keeps the caller's scratch floats out of
  f0-f3 for the whole function, shifting them to f4+. Declaring
  `register f32 axy, az, ...` and naming them in the asm lets MWCC colour
  them; then sweep their declaration order (and the caller's float locals'
  order). ResolveCircleOverlapXZ went 17 -> 0 this way.
- **Quantized `psq_l`/`psq_st`** (non-zero GQR) transcribe like any
  `ps_*` asm block: `psq_l fD, off(rA), W, 7` with a numeric GQR index,
  after `mtspr GQRn` from a register holding retail's exact value
  (`register s32 gqr = 0x0A070A07;`).
- **Factor a repeated `(T *)base + off` cast into a `static inline`
  helper** when 2+ locals swap registers wholesale; a real call boundary
  colors registers differently even when fully inlined.
- **One inline helper per switch case (state machines).** Tick and
  update functions were written as one small function per phase: big
  phases stay out of line (Smushy's ThrowFrogFromSmushy), small ones
  were `static inline` and fold into the switch. A helper's locals are
  numbered as inline `@` locals, between the function's named locals
  and the CSE/codegen temporaries, a slot no in-case spelling reaches.
  When a case's value (often `g_levelData->player`) sits in a CSE
  temporary and colours too late, move the case into a helper that
  reads the value once and passes it on (TickSmushy 16 -> 0: phases 0
  and 7 as GrabNearbyPlayer/ReleaseLeavingPlayer, with a player-taking
  IsPlayerFlatNear). Keep them `static inline`: plain `static` also
  inlines but leaves out-of-line copies retail does not have, which
  objcmp (functions only) does not catch; check `nm` against retail.
- **A value in an inline helper's local, not the caller's.** Same idea
  outside switches: PointAimAt (the caller's local labelled before the
  inlines in its body), LoadResultsDemoArchive (one named `link` shared
  by four sites instead of an inline re-reading `extra->link`),
  LengthSqXZ (`x *= x; x += z * z;` with x the later parameter, since
  arguments bind last-first).
- **A loop or small block as an inline helper.** When a loop's counter
  and cursors (or a zero shared between stores and a loop counter) get
  the wrong registers, write the loop as a `static inline` helper with
  its own counter and its own copy of the base pointer, re-read from
  the actor where retail re-reads it. Wins: TickLaunchPad (50 -> 0,
  `HideLaunchPadParts`; the local order inside the helper mattered),
  LaunchPadAimAndFire (7 -> 4), InitSaveScreenState (11 -> 0).
- **Copy a matching sibling's shape.** If another function (in any unit)
  does the same work and already matches, write this one's block as
  that sibling's body verbatim, as an inline: InitSaveScreenState matched
  by inlining SaveSlotSelect's LoadSaveSlotSelectTextureAssets body.
  Likewise a value-returning helper: `QuantizedColor(f32 *)` in
  `include/game/PsVec.h` matched DrawParticleBlades, where quantizing
  into a local and copying did not. Use it for every
  `QuantizeColor4f` into a GXColor that is then copied.
- **One store after the branches.** When retail calls in each branch
  but stores the result once after they join (one `stw` after the
  merge, a `b` over it from the first branch), write
  `if (c) t = F(a); else t = F(b); x->f = t;`. TickDirtClod 101 -> 0.
- **Brute-force a short run of independent stores.** Three or four
  adjacent global/field stores have at most 24 orders; compile them all
  (`vts.py` with itertools.permutations). InitPlanetSelectState's fade
  tail matched as `flags |= 1; phase = 0; needsReset = 1;`.
- **A one-element array local can become a struct.** MWCC treats a
  `T x[1]` local and a struct member alike (both colored after the plain
  locals), so the array a permuter finds can usually be a struct, and other
  values the code uses alongside it can join so the struct means something.
  PopupItemListCallback's `dy[1]` became `struct { s32 x; s32 y; } row`
  (still 0). Check that each added field keeps the match: a field that moves
  another local's stack slot (FindGroundHeightWithOctree's `Vec out`) breaks it.
- **A permuter's no-op mask is a clue, not a dead end.** Masks such as
  `x & 0xFFFFFFFFFFFFFFFFu` are seldom the only do-nothing op in a function;
  they can often be replaced by a cast of the same width (`(u64)`, `(u16)`)
  or by what the mask really changes, usually a call boundary. Example:
  ScanCardFileRecords' patch wrapped one CARDRead in an inline helper with a
  64-bit mask (85 -> 10); a plain `ReadCardBlock` CARDRead forwarder at both
  reads, plus `fileNo` declared before `diskId`, matched (0) with no mask.
- **Same-TU forwarder around an allocator call**
  (`static inline s32 *Alloc(s32 n) { return GameHeapAlloc(n); }`) can fix
  an r30/r31 tie across sibling functions. Match the wrapper's return type
  to the destination local's type, or an extra `mr` appears.
- **Emission order within a unit (verified on a test file): `asm`
  functions first, in definition order; then deferred C functions, in
  reverse definition order.** A whole-`asm` function is a transcription
  shortcut, not the goal: retail paired-single code was C with `asm {}`
  bodies. Leave out `nofralloc`, `stwu`/`addi r1`/`blr` and let the
  compiler make the frame (it schedules `stwu` mid-body exactly as retail
  does); use a `f32 slot` local for `8(r1)`, `register` variables for the
  registers, and a C assignment between asm blocks for a `la` of a table.
  `lfs fN, sym(r0)` works inside a C function's asm block. The scheduler
  also reorders asm-block instructions, so when two words come out
  swapped, split a register's later lifetime into its own variable
  (TrigPoly's ArcSinPoly). Evidence for unit membership: data sits in
  definition order while deferred code is reversed (TrigPoly's tables vs
  its seven functions).
- **`offsetof` is a last resort**, only once disasm proves the walking
  pointer starts at the struct's own base, for a loop over consecutive
  same-typed fields where retail adds the offset in every load:
  `p = (u8 *)base; ... *(T *)(p + offsetof(Type, field))`. Name one real
  field; never compose or subtract offsets (see "missed nested type").

## Paired-single asm and helpers

- **Transcribe a helper's asm dataflow as retail's registers show it.**
  When retail's `ps_mul` writes a fresh register where ours overwrites a
  source, the helper used a new variable for the product, and the order of
  its `register` declarations then numbers them (CrossFloat2's `t`:
  TestVerticalProbeVsActor 12 -> 4). Only when every caller of the helper
  stays matched.

- **Hand-copied asm islands are usually inlined PsVec helpers.** A function
  with its own `asm {}` blocks for a cross product, a scale-add or a
  subtract (often with a "scratch" Vec it stores and reloads) almost always
  inlined SubVec/CrossVec/ScaleAddVec/QuantizeColor4f. Replace the islands
  with the helpers first; DrawChampionAimRibbon went 179 -> 21.
- **An asm store cannot vanish.** If retail computes `a - b + c` entirely
  in paired-single registers and stores only the result, it called one
  helper doing all of it (SubAddVec), not SubVec then AddVec.
- **Stack matrix addressed off r1 means a helper parameter.** When retail's
  asm reads a local matrix as `psq_l fX, 0x90(r1)`, the asm sat in an
  inline helper whose matrix parameter folded to the stack address. In-place
  asm with a `register f32 *m = &mtx.m[0][0]` local keeps `m` in a saved
  register instead (GetAttachPointPositions).
- **Load the scale where retail does.** A one-time `psq_l` of a constant
  pair that retail places after a call (GXBegin) is a register-variable load
  written at that point, not before it.

## Values, copies and reloads

- **A CSE temporary retail does not have.** If a wrong register is an
  `@` CSE temporary (`dump.py ... "{'cse': True}"`), look for what made
  it: a type mismatch (a `u32` local holding an `s32` field becomes
  `typcon(*var)` placed at first use: DrawChampionTrailMarkerDecal), a
  compare that repeats only part of an assignment (`slot == -1` on the
  bare s8 load vs `activeSlot = (s32) load`: UpdateLevelState, fixed by
  reading into an s32 local first), or an inline re-reading a field the
  caller already read.
- **Search with the neighbours too.** When trace.search finds no exact
  renumbering, rerun it (or `replay_many` over permutations) with
  `nodes` including correctly-coloured neighbours of the wrong nodes;
  the fix may need them to move (ProbeNodeGroundHeight's d/dz).

- **Which copies survive (gc2 `IroPropagate.c`).** The first
  copy-propagation pass runs before loop depths exist, so every `x = y`
  between two register variables is forwarded. Pointer types and
  qualifiers don't count as different (`void *`, `const`, another struct
  pointer). A copy that retail keeps (`mr rA, rB` with both live) had a
  right side that was not a bare variable: an inline's return, a CSE
  temporary, an integer conversion. `local + constant` (an address such as
  `&world->cachedPlane`) is never a common subexpression (`IroSubable.c`),
  so it is recomputed rather than copied (SimulateProjectileLanding, still
  open).
- **An inline getter makes a local a temporary.** After `x = Get(...)`
  with Get inlined, copy propagation forwards the getter's return
  temporary into x's uses, so the value is numbered among the `@`
  temporaries, not the named locals. Use it when `trace.search` wants a
  named local numbered after temporaries (InitFrogLauncher's trailExtra).
- **Colouring order follows vreg index.** Select colours the higher index
  first, and named locals are numbered in reverse declaration order, below
  every temporary. When `trace.search` wants a local numbered after some
  load temporaries (so it takes r0 and they take r3), name those loads as
  locals declared last (`u16 shortA = p->shortA;` before the compare); they
  now number below it. One reused local doesn't work: its webs are
  renumbered above the others.
- **A constant stored to a scalarized array becomes a copy.** Small local
  arrays with constant indices are promoted to registers numbered as
  temporaries, and a second `arr[k] = 0` reads the first's zero (`mr`),
  where two scalar locals each get `li` (AwardRandomBonus: retail's
  `mr r5,r4` for two running bests was `s32 bestShort[2]`).

- **A `fmr` copy retail keeps is CSE output.** `distSq = edgeLenSq;` is
  copy-propagated away; `distSq = LengthSqXZ(same args);` evaluated a second
  time becomes the copy retail has (ResolveSweepVsQuadFootprint).
- **Narrow through a typed local.** PushSoundGroup matched with
  `short groupId; groupId = trackId & 0xFFFF;` then storing `groupId`.
- **Re-evaluate a global table expression instead of caching a pointer.**
  Retail's `lfsx` from a fixed base plus a byte-offset counter came from
  writing `g_table[idx].field[i]` in the loop; a `T *rows = &g_table[idx]`
  local strength-reduces to a walking pointer (TickTargetIdle 138 -> 21).
- **A reload after a call or store marks a fresh read in the source.** When
  retail reloads `x->extraData` where ours reuses it, write the second read
  out again (or through a different path, e.g. `g_levelData->player`).
- **Check which pointer a helper really gets.** TickFrozo passed
  `extra->model` to a helper that reads `->extraData` as the Frozo's own
  data; retail passes `self`. A wrong argument shows up as a long register
  cascade, not as an obviously wrong instruction.
- **`const` globals with initializers fold into pool literals** anywhere in
  the unit (MWCC compiles functions after parsing the whole file), so a
  retail reference to a named `.sdata2` constant defined in the same unit
  cannot be reproduced with `const f32 k = ...;`.
- **One variable for two values.** When two results share a saved register
  in retail (the first curve and `sizeB`; `rise` replacing apexHeight), they
  were one local reused. The tell: ours saves one more f/r register than
  retail and every numbering below it is shifted by one. Find the two
  disjoint live ranges that retail puts in the same register and assign the
  second value to the first's variable (UpdateParticleBoxEmitter: `1 /
  lifetime`, then the launch speed, 309 -> 0).
- **A no-op cast breaks a CSE retail did not do.** When retail recomputes
  `slot * 4 + off` after a call where ours reuses the earlier value (and so
  frees a saved register retail keeps), cast the index at the later use
  (`pads[(s8) activeSlot]` where the slot comes from an s8 field).
  UpdateLevelStateStrokePlay 345 -> 0 with this plus small statement fixes.
- **Dead trailing parameters that mimic leftover registers.** If a
  callee's last parameters are never read and every caller passes values
  that only reproduce what retail happened to leave in r4-r6, drop them
  from the signature: the callers then stop building those arguments and
  their own code matches (RandomizeWind: two level inits
  137 -> 31 and 201 -> 114). Keep them when the function is called
  through a table with a fixed signature.
- **A separate `return` where retail shares one.** When ours sets the
  return value before branching to the exit and retail jumps to a shared
  return, end the branch with `else` so it falls through to the function's
  single `return` (PlanetSelectPickPhase 189 -> 4).
- **A pool slot ahead of its label.** When retail's first `.sdata2` slot has
  a later `@N` label than the slots after it, the constant was created by
  something compiled earlier that kept no reference. An uncalled `static`
  returning it, defined last in the file (it compiles first and mwld strips
  it), puts it in slot 0 (ParticlePools' 0.0f).

## Open patterns (seen in several functions, cause not found)

- **Retail copies a zero where ours loads it again** (`li r28, 0` then
  `mr r27, r28` against two `li`): AwardRandomBonus, FindGroundReachFraction,
  BuildOctreeRenderNode. IRO's copy and constant propagation turns every
  chained or separate spelling (`a = b = 0`, `j = found`, `for (j = found =
  0; ...)`) into a plain 0, so retail's zero was not a visible constant at
  that point. Narrower types (`u16`/`s16` bests) do not keep the copy either.
  The copy itself comes from the backend's value numbering
  (`removecommonsubexpressions`), which merges two `li` of the same value in
  one extended block only when they load *temporaries*. An inline's locals
  are temporaries: an inline loop's `crossed = 0` and `j = 0` merge into
  `li` + `mr`, and moving AwardRandomBonus's scan into an inline merges every
  zero, where retail merges only `bestC`/`bestD`.
  **Solved shape (2026-10-24):** a store of a zero followed by a loop whose
  counter reuses that register (`stb r31` then `r31` counts) means the loop
  is an inline: its counter is a temporary defined after the store's zero,
  so the later `li` merges into the earlier one. Make the loop (and what
  belongs with it) a static inline: InitLevelStateStrokePlay's player spawn
  loop after `playerCount = 0` (103 -> 57, equivalent),
  ResetThrowResultBoardLayout's slot layout after the fade-alpha zeros
  (209 -> 0). Then fix the inline's declaration order (`i` before `slot`
  there). TickTargetIdle's box test as an inline matched the same day.
- **Two loop increments in the other order** (a pointer `addi` against the
  counter's `addi 1`): ResolveActorSweepCollision, FindSteppableNodeAhead,
  AdvanceStrokePlayTurn, DrawVsArenaPlayerRows. The order is the
  scheduler's tie ("the pick comes first in the block"). The
  strength-reduced pointer increment sits last in the block. Moving `i++`
  to the end of the body makes the pre-allocation schedule pick the pointer
  first, but the post-allocation pass orders them back. Declaration order,
  `for`/`while`, an explicit pointer variable and indexed spellings do not
  change the result.

- **An inline's returned shape numbered too early**: DrawScorecardRanking
  (third GetActorShape), UpdateEndingState (BindBlendedTexture's shapes).
  The shape is an EFORCELOAD temporary (`{'cse': True}` lists it as
  "linearization: an inlined function's return"), numbered with the locals,
  while retail numbers it after codegen temporaries such as the int-to-float
  `lis 0x4330`. The written-out lookup, a texture-binding inline taking the
  actor or the shape, and dropping the `entry` local do not change it.

- **Entry parameter copies out of parameter order: a dead computation
  under `#pragma opt_dead_assignments off`.** MWCC emits parameter copies in parameter
  order, and the first scheduling pass keeps that order on ties. A dead
  statement reading some parameters before the first call (BuildOrthoMtx44's
  `depth = f - n;`) survives the tree optimizer only with dead-store
  elimination off; in the backend its instruction depends on those
  parameters' copies, so they schedule first, and the allocator deletes
  the unused instruction. Wrap just that function in
  `#pragma opt_dead_assignments off` / `reset` (the user prefers the
  pragma, visible on inspection, to a per-file `-opt nodeadstore` in
  configure.py; neither is known to be retail's real form). Dead *copies* (`x = n;`) don't work, because copy propagation
  removes them anyway; it has to be arithmetic. A plain C variable never
  changes the copy order (struct fields, arrays, inline arguments, casts and
  inert `if`s are all propagated or deleted first).

- **Saved-FPR count off by one: declaration order and scope.** Values
  passed into an inline asm helper (FastInvSqrt) have their defining
  instruction's operand marked use+def, so they look live from function
  entry, cross any call, and take saved registers first. After those,
  colouring goes by descending virtual register, and locals are numbered in
  reverse declaration order, so declaration order and scope decide which
  long-lived value runs out of volatile registers. ResolveSweepVsQuadFootprint
  reached retail's five saved FPRs only once its loop locals moved to
  function scope in first-use order. Sample declaration orders with
  `tools/oracle/score.py` and check the saved set before register numbers.
- **Copy direction of a CSE'd pair.** For two identical expressions, MWCC
  evaluates once into a temporary that serves the second statement's
  variable, and the first statement's variable gets a copy. Order the
  statements to choose which variable holds the evaluation
  (ResolveSweepVsQuadFootprint: distSq first). Mixed spellings (an inline
  helper vs `x*x + z*z`) don't CSE at all.

## Known negative results

- **Hoisting loop invariants** that retail clearly hoists can make a
  register-heavy nested loop worse.
- **There is no auto-vectorization.** With the game's flags MWCC 1.3.2
  emits no paired-single instruction from plain C (verified: Vec add,
  scale-add, dot product and distance, `f32` arrays, counted loops), and
  it has no paired-single intrinsics (`__psq_l`, `__ps_abs`, ... are
  unknown; only scalar ones like `__frsqrte`, `__fres`, `__fsel`,
  `__fmadds` exist). `psq_l`/`ps_*` in our output means an inlined asm
  helper (PsVec.h and friends); if retail is scalar there, call scalar
  code instead of the helper.
- **Argument-load scheduling order** that matches neither left-to-right nor
  right-to-left evaluation has no known C-level lever.
- **Exhausted orderings.** If `PERM_LINESWAP` over all init statements finds
  nothing, statement order is ruled out; only a structurally different
  expression can help.
- **Copy a pasted idiom's spelling from its 100%-matched sibling.** The same
  source idiom pasted into several files usually compiled the same way
  everywhere, so a sibling that already matches 100% gives the spelling for
  all of them. The menus' stick-to-d-pad repeat block (`prevStickX < -0x1E`
  ... `< -500` / `+= 200`) matches in UpdateHolePreviewLogic: an `s8 stickX`
  local read just before its own axis and the repeat counters stepped in
  place. Copying that spelling raised UpdateShopMenuGrid, UpdateSoundTestSelection,
  UpdatePicwickMenuGrid and UpdateSuddenDeathThrowResult (0.15-0.85%). It was
  not one shared function: a `StickToDpad(pad, &repeat[0], bits)` inline
  dropped Picwick 3%. Find siblings by grepping a distinctive constant pair.
- **A block repeated across switch cases is not always an inline.**
  CurveTracks' keyframe-bracketing search appears six times over five key
  types. A generic `void *` + stride inline dropped both callers ~8%; a
  per-type inline generated by a macro, returning `t` with the two keys
  through out-pointers, still dropped them ~1.7%. The copies stay
  hand-written. The remaining residual there is retail zeroing `prev` and
  copying it into `next` and `i` (`li` + two `mr`), which no init spelling
  tried (`next = prev = NULL`, `prev = next = NULL`, `prev = NULL; next =
  prev;`, swapped declarations) reproduces.
- **"Everything relocates correctly but 2-20 words differ"** after several
  real restructurings is a genuine plateau class. Document it as the
  residual rather than iterating indefinitely.

## Inlined bodies (deferred inlining)

- How MWCC colors (from the compiler source): colors are picked
  lowest-free, and callee-saved registers are claimed r31 downward in
  coloring order. Coloring order is descending virtual register index.
  Plain locals are colored in declaration order; IR optimizer temps
  (hoisted addresses, strength-reduced products) come last.
- With `-inline auto,deferred` an inlined body is expanded after the
  caller's codegen, so its locals get the highest virtual indices: they
  are colored before every caller local (reverse declaration order within
  the body), and value numbering tracks their `li rX,0`. Retail's
  `li rA,0; mr rB,rA` copied zeros therefore mark an inlined body: move
  that loop or block into a `static inline` helper. A value retail colors
  late was a caller local or an IR temp. A helper's return value assigned
  to a caller local becomes an IR temp (colored last): write the
  expression directly or keep it as the helper's last local.
- Where a header of shared inlines is included changes the order of pooled
  float constants and of deferred expansions: include it at the spot in
  the unit that gives retail's order.
- `python tools/regswap_tiers.py` lists the functions whose only residual
  is register numbering, sorted by how consistent the renaming is.
