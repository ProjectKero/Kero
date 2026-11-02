---
name: kero-mwcc-register-numbering
description: Use when a Kero function differs from retail only by registers (same instructions) and the oracle says the numbering must change - how MWCC GC/1.3.2 numbers virtual registers and colours them, which source constructs create which kind of object, and the oracle tools (stages.py PCode-per-pass hook, colour_dfs.py, trace.search/replay, webmap.py) to find the source form. Load before guessing declaration orders or helper shapes.
---

# MWCC register numbering: the mechanics (Kero decomp, GC/1.3.2)

Facts read from the compiler source (`$MWCC_ORACLE_ROOT/src`) and checked
against the oracle. The oracle compiler IS the decompiled source linked into
an exe (plus Rust hooks), so the source is authoritative for 1.3.2.

## First: look at the real PCode (the stage hook)

The 1.3.2 oracle binary is NOT blind between codegen and allocation. Its
Rust hooks wrap COptimizer_Optimize and each pass it runs
(`crates/mwcc-oracle-hooks/src/blocks.rs`: LoopDetection, CodeMotion,
StrengthReduction, loop transforms, ConstantPropagation; the allocator
adds per-class snapshots), and `MWCC_ORACLE_STAGES=1` dumps the whole
function's PCode at each one. The compiler's own `#pragma debug_listing`
calls (fn_004ffdb0) are empty stubs in this release, so don't chase those
or disassemble anything: use the hook.

    MWCC_ORACLE_ROOT=... python tools/oracle/stages.py src/game/Foo.c Func            # list stages
    ... stages.py src/game/Foo.c Func codegen precolor.gpr --names --graph g.json

- `codegen` = straight out of instruction selection, before value
  numbering / copy propagation; `optimized` = before pre-RA scheduling;
  `precolor.gpr` = exactly what the colourer gets (pre-RA scheduled,
  coalesced). Diff `codegen` against `precolor.gpr` to see which copies
  died (a named local's `mr rNamed=, rCodegen` vanishing is the "local
  became a codegen register" case below).
- `--names` gives every virtual register's object (`39:code 49:@1047`),
  `--graph` the interference graph + simplify/select order as JSON.
- SRC can be any variant file; the unit's real ninja flags are used. ~12 s.
- `tools/oracle/colour_dfs.py G.json T.json check|try|orders` replays the
  colouring offline (exact against the trace), tries renumberings in
  milliseconds, and `orders` enumerates every select order that gives the
  target registers, then says which nodes must be numbered above which.
  That turns trace.force's "the graph must change" into concrete band
  requirements (named / split / CSE / loop / EFORCELOAD / inline / codegen).


## How colours are chosen (backend/Coloring.c)

- Simplify scans nodes in ascending number; a node whose current degree is
  < K (29 GPRs) is pushed, others wait for a later pass. Select pops in
  reverse: later-pushed nodes are coloured first.
- A node's degree at its scan depends on how many neighbours are numbered
  below it, so renumbering can move a node between passes. The allocator
  report (`dump.py ... "{'schedule': True}"`) says, per node, which pass and
  degree; most nodes go in pass 1, so colouring is descending number.
- Select takes the lowest free colour of the mask (r0, r3-r12 plus the
  callee-saved registers claimed so far); a new callee-saved register is
  claimed (r31 down) only when none is free. So retail's callee-saved
  registers read as a claim order: the first node coloured in a group claims
  r29, the next r28, and so on.
- "Lowest" is by register number: once r28 is claimed, a node with no
  neighbour holding r28 takes r28 even if r29 is also free. So a node that
  retail colours r29 was selected while r28 was unclaimed or held by one of
  its neighbours, and a node retail colours r28 was selected after r28 was
  claimed (by anyone) or claimed it itself because a neighbour held r29.
  Read retail's colours as these constraints, then let
  `colour_dfs.py orders` enumerate the select orders; project the solutions
  onto the suspect nodes to see the families (DrawLevelPicwickMenu: every
  family needs one of stocked y, level, or the draws base selected before
  the slot-3 call result, i.e. numbered above a codegen register).

## How nodes are numbered (backend/CodeGen.c allocate_object_registers)

Lowest to highest:
1. named locals, in `locals` list order; every creator prepends
   (`CParser_NewLocalDataObject`), so the last-declared is lowest and inner
   scopes are lower;
2. `@` objects, same rule (later-created lower), in creation phases:
   CInline objects (inline locals in reverse declaration order, then
   unsubstituted parameters) > linearization EFORCELOAD temps (inlined
   returns) > loop temps per loop in flowgraph order (strength reduction
   before LICM) > CSE temps > IRO_SplitLifetimes split webs (lowest @);
3. codegen registers, in emission order. A codegen node can only move by
   changing what is generated first (statement or expression order).

## Constructs and the object they make

- **Codegen vs object.** A local assigned through a fresh register (a call's
  result, a cast like `(u8)`) is copy-propagated away: its uses become the
  codegen register. `s32 code = (u8) p->items[i]` -> codegen; without the
  cast -> named object.
- **Where fresh registers come from, exhaustively** (InstrSelection.c
  generate_assignment passes the variable's own register to the right-hand
  generator and only emits `mr var, new` when that generator ignores it).
  Ignore it: a call (`mr rN, r3`; every non-void call allocates one, used
  or not, so each call advances the codegen numbering), `?:` with a call in
  an arm, float to unsigned (a runtime call), and a widening cast of a
  sub-word load (`(u8)`: `lbz rA; rlwinm rB, rA; mr var, rB`, the rlwinm
  dies in the peephole). Honour it: loads (select_indirect_operand +
  Operands_ForceGPR), adds, float to signed (Operands_ConvertFloatToInteger
  loads straight into it), same-size and pointer casts, EFORCELOAD
  (force_monadic_operand_register forces the inner value into it). So a
  32-bit load or an f32 -> s32 conversion can never be a codegen register,
  whatever cast or comma you wrap it in.
- **A call result can never be an object.** `@t = rCall` or `named = rCall`
  is always folded: value numbering deletes the argument move (`mr r3, slot`
  while r3 still holds the result) and then copy propagation (mode 0 right
  after VN) replaces every use, so the value lives in the call's `mr rN, r3`
  register. Nothing in C blocks it: `gInitialObjectList` (copies into it are
  never propagated) holds only C++ exception objects, and a multi-def
  variable (`slot` reused for two slots) or an inline wrapper
  (`GetSlotEntry(n) { return GetResourceSlot(n); }`) propagates the same
  way. Named locals also sit outside the coalesce window, so a surviving
  copy into one stays a real `mr`.
- **Which copies survive to the allocator (stale nodes).** The IRO folds
  every local-to-local, temp-to-temp and inline-parameter copy, including
  `x | x`, `(T *)(u32) x`, `(void *)` chains and `Keep(x)` inline returns;
  it keeps copies whose source is a function parameter (`(T *) menu`,
  `KeepScreen(menu)`) and inline-return temps of loads. The backend then
  keeps a copy only if some use is a move (a call argument, `mr r12` for
  ctr) that value numbering cannot delete; such a copy coalesces into its
  source and adds +1 degree to every node live there (U1 in the
  DrawLevelPicwickMenu handoff). Renumbering a parameter's node above the
  `@` temps this way costs the first block's schedule (the PENTRY copy stays
  until RA with its edges).
- **Pass-2 order is by number too.** Nodes deferred past pass 1 (the
  parameter, the pool base, anything with degree >= K at its visit) are
  selected in descending number before all pass-1 nodes, so a deferred
  `@` temp lands between the pool (trailing object, highest) and the
  parameter (32): to come after the parameter it must be numbered below 32,
  i.e. never. Deferral only reorders what is already above the parameter.
- **IRO temp order is statement order.** Linearization creates the
  EFORCELOAD/`?:` temps as it walks the function (wrapper test: slot4 @1034,
  slot3 @1035, level @1036, frog x @1037, tex @1038), so an inline-return
  temp for an earlier statement is always numbered above one for a later
  statement; only the loop temps (next phase) and CSE temps come below.
  A table base shared by two loops (`&g_picwickMenuDraws[0]`) is always an
  IRO loop temp: `while`, an entry accessor, the loop body as an inline
  taking the function pointer, and `(&a[i])->f` all compile byte-identical
  and keep it an IRO temp, so it never becomes a backend (post-codegen)
  register.
- **Creation order, not depth.** Named locals number by creation (later =
  lower): a variable declared in a block that comes later in the text is
  below an earlier block's inner locals. To put `player` below `i` but
  above nothing in the loop, declare it in the block that uses it; to put
  `x`/`y` above `player`, declare them at function level (DrawLevelPicwickMenu).
- **Accessor vs direct expression.** `p = GetActivePlayerState();` (inline
  return that loads) makes `p` an EFORCELOAD temp and IRO copy propagation
  deletes `p`; writing the expression (`&g_levelData->playerStates[...]`)
  keeps `p` a named node. Use the accessor where retail's numbering wants
  the EFL band (e.g. a texture slot via `GetLevelTexture(i)`), the direct
  form where it wants a named local.
- **Statement order moves codegen numbers.** `w.current = w.target = pos.x;`
  generates the widget address before the load; `x0 = pos.x; w.target = x0;`
  the other way round. That alone matched UpdateVsArenaSetupState.
- **Inlined return -> EFORCELOAD temp.** CInline wraps every inlined return
  that loads memory (`InlineWrapResult`: EINDIRECT/EFUNCCALL in the tree) and
  lowering always makes it a temp. An accessor such as
  `GetLevelData() { return g_levelData; }` is legitimate original style and
  gives the value that slot (ThrowResult 41 -> 26).
- **Inline expansion is breadth-first** (CInline `inline_statement_list`):
  each pass expands the calls in the function's statements in order; calls
  inside an expanded body wait for the next pass. So a wrapper helper puts
  its callee's objects one pass later, after every other first-level
  expansion. Choosing which call sites go through a wrapper reorders inline
  objects between sites (UpdateTrajectoryFallbackSearchMovementState:
  AdvanceTrackCursorAtVia called directly, StandUpright via a
  StandUprightInPose helper at two sites, 53 -> 0).
- **Inline argument substitution** (`CInline_IsTrivialExpression`): a
  constant, a non-address-taken local, or a load through such an object is
  substituted; any other load or a side effect gets a parameter object.
  An address-taken local (`&x` anywhere -> OBJECT_FLAGS_2) is never
  substituted. Inline locals carry the flag, so passing one inline's local
  to a nested inline gives the nested parameter its own object.
- **Variable reuse -> split webs** (IROUseDef IRO_SplitLifetimes). Every
  variable has an entry web (no instruction), visited first; then the real
  webs from the last definition in code order back. The first web visited
  and the one that ends the walk keep the variable; every web in between
  becomes a new @ temp. Net effect: a variable reused for k values keeps its
  earliest-in-code web and the later k-1 become split temps (lowest @). A
  web whose definition is a copy that propagation removes, or an IV
  expression that strength reduction replaces, does not exist.
  DrawVsArenaPlayerRows: giving the second loop its own counter instead of
  reusing `row` removed a split temp (16 -> 8).
  Split temps are created variable by variable in var_records order (the
  order each variable first appears in the initial linear IR,
  IroVars_BuildVarRecords), so they are always "first appearance order,
  newest lowest". When retail's colours need a reused variable set's later
  values in some other order, the later code had its own locals instead:
  AppendVisibleMeshFaces' quad loop needed next, cur, face, v3, p, v2, v1,
  v0, i, count, plane, which is the reverse declaration order of its own
  block's locals; one `{ decls; count = ...; if (count > 0) ... }` block
  per face loop matched (36 -> 0). To read the needed order, hill-climb
  random orders of the suspect values in their slots with
  `construct_search.colour_in_order`, keep every zero-wrong order, and
  print the pairs that are ordered the same way in all of them: that chain
  is the order the construct has to produce.
- **Constant reuse only between @ objects.** PCode value numbering
  (optimizer/ValueNumbering.c, PC_LI case) records and reuses an `li`/`lis`
  constant only when the destination is inside the coalesce window
  [gGPRCoalesceFirst, gGPRCoalesceLast] (backend/Registers.c), which spans
  the `@` objects (inline locals, temps, split webs) and stops at codegen.
  So a retail `mr rA, rB` where both hold the same constant means both
  values are `@` objects; a named local always gets its own `li`.
  FindGroundReachFraction: one counter `i` reused for four loops and the
  surface-bits local reused as the result turned the later counters and the
  result into split temps, giving the walk-back loop's `mr r27, r28` (23 -> 0).
- **Wrapper depth reorders sibling inlines.** UpdateJumpToFlyMovementState
  matched once AdvanceTrackCursorAtVia was called directly instead of
  through a one-line NextTrackNodeVia wrapper (see breadth-first above).
- **A cast makes `local + const` hoistable, and inner loops number first.**
  IroSubable refuses to CSE or hoist a register local plus a constant, but
  `(u32) y + 0x24` has a typcon on the left and is hoisted like any
  invariant, with no instruction. IroLoop processes an inner loop before
  its outer loop, so the inner loop's induction temp (`x = 0x113 + col *
  0x60`) and the invariants hoisted out of it number above the outer
  loop's induction temp (`y = 0x93 + i * 0x50`) and its pointer temps;
  the hoisted invariants come just below the induction temp, in the order
  the statements appear. DrawVsArenaPlayerRows (x > bottom > top > y, col
  a caller local): 8 -> 0.
- **Virtual numbers can block a peephole, not just the colouring.** The
  forward peephole (Peephole.c optimize_rlwinm_and_addi) sinks a pointer
  `addi rX, rX, imm` towards the block end; if it moves at all, the
  block's scheduled flag is cleared and it gets a second, post-allocation
  schedule. The sink stops at an instruction whose operand 0 has rX's
  number, without checking the class, so when the instruction right after
  the `addi` writes an FPR with the same virtual number the `addi` never
  moves and the block keeps its pre-RA order (two stores swapped, the
  registers all right). `@` objects number in descending id order, and an
  inline's objects get ids as it is expanded: top-level call sites in
  source order, then the nested expansions, so a helper on a for-increment
  numbers below the call sites in the body and changes nothing above them.
  Dead `@` objects (propagated inline parameters and locals) take a colour
  without neighbours, so adding or removing them shifts the live numbers
  with the graph unchanged. DrawActorMarkerGeometry: SendMarkerFace typed
  as `ClipVertex *` in and out (no `(ClipVertex *) cursor` argument inside
  it) drops one dead object per expansion, moving the triangle site's
  cursor copy from `%r62` (next instruction `ps_sub %f62`) to `%r60`
  (2 -> 0).
- **A search `merge` can be a caller local assigned at every site.** When
  per-site inline objects (one per expansion) must become one low-numbered
  node, write the values into one function-scope named local that every
  site assigns: multiply assigned, it survives copy propagation, and named
  locals number below every `@` object. DrawPulledShapePrimitive: `bend`,
  `x`, `z` as the caller's locals assigned by a per-vertex macro dropped the
  hoisted `15.0f - peak`'s degree below K in simplify's first pass (FPR
  217 -> 0 wrong; 55 GPR words left). A single assignment into a named
  local is propagated away and changes nothing.
- **A value that must be an object: make it an asm operand.** The IRO
  forwards a load assigned to a single-use variable (an inline parameter,
  an inline return, a plain local: all folded), so a load stays a codegen
  value numbered above every object. Operands of an `asm` block are kept
  as objects (ScaleAddVec's `k` holding 1.2f is one), numbered with the
  helper's expansion. TickSalamander: IsPlayerAtMouth's `ahead.x` reload
  had to number below ScaleAddVec's asm locals; SquareDistXZ (PsVec.h:
  the loads into register locals, then `fsubs`/`fmuls`/`fmadds` in asm)
  gave the same instructions and retail's registers (8 -> 0).
- **When a copy into a local survives backend copy propagation.** Codegen
  writes a global's address (or any value it already holds in a temp) to a
  register local as fresh `lis`/`addi` temps plus `mr local, temp`
  (Operands_Normalize, ForceGPR). CopyPropagation.c then rewrites every use
  to the temp and deletes the `mr` unless: a use is reached by two copies
  of the local, a use is itself a move (an argument `mr r3, local`, a copy
  into another variable) or an `rlwimi` into it, or the use's block
  redefines the local afterwards. Only C++ exception objects are exempt
  (gInitialObjectGPRLast), so plain named and `@` locals are not. The IRO
  hoists `&global + k` (a constant-index array element, e.g. `g_actorTable[19]`)
  out of the loop as an IRO temp; add propagation then folds the `+k` into
  the loads, leaving the codegen temp of `&global` as the base
  (RunGashaponFrames, review.md).
- **Assign a pointer local at its use, not at the top.** TurnToRider's
  `Vec *rot` declared with its other locals but set right before
  FaceBasisAlong numbered `body->rot` with the helper's objects (GPR
  exact); computing it at the top changed the graph (108 words).
- **Loop-invariant locals become hoisted temps.** A local assigned once
  before an inner loop and read inside it is propagated into the loop by the
  IRO and hoisted back out as a temp (`@1612`-style, `line -1`), in the
  order of the loop body's first uses, and the temp's copy folds into the
  fresh register of a narrowing cast. To keep it a variable the expression
  must read memory the loop stores to (a field the loop assigns), placed
  before any intervening reset of that field; dead stores, self-assignments
  and empty asm statements in the loop are removed before the propagation
  runs, and `x & 0`, `0 * x`, `x - x` fold in the frontend. A second
  definition that reads the first (`s = (s16)(field & mask); ...; s =
  (s16)(conv - s)`) also stays a variable. UpdateScrollAnimation: 4 -> 0.
- **A kept copy between two `@` objects does not exist.**
  SpillCode_CoalesceCopies (backend/InterferenceGraph.c) deletes every
  `mr` whose two registers do not interfere unless one is outside the
  coalesce window (a named local or parameter); no flag or source form
  keeps it. So when retail keeps a `mr` from a value that must number in
  the `@` band (above the CSE temps) into a variable that the other branch
  then increments in place, the destination is a named local declared in
  that block and the loop runs on it directly (`for (next = index + 1; ...;
  next++)`), never through an inline helper whose parameter copy becomes an
  `@` split web that swallows the source. The source, `index + 1`, cannot
  be a CSE temp (IroSubable refuses a register local plus a constant); an
  inline return (`HelpPopupRowBelow(index)`, EFORCELOAD band) is the
  instruction-free way to make it an `@` object. HandleHelpPopupInput:
  23 -> 0.
- **A volatile read is the one instruction-free way to keep a single-use
  load a variable.** IroPropagate folds `x = p->f` into its one use in the
  same block unless a store, call, asm or an assignment to the pointer
  comes between; a `*(volatile f32 *)&p->f` read is never folded and the
  local stays a named node (selected after every codegen temp, which is
  what a value "numbered below a shared constant" needs). The scheduler
  issues a volatile load ahead of the plain loads around it, so when a
  group of loads must keep retail's issue order, read all of them through
  volatile in that order (TickClodWaitForFrog: endpoint-only volatile left
  2 words of load order; all four reads volatile, frog.x, end.x, frog.z,
  end.z, matched). Mark it Artificial.
- **Memory forces aliasing.** Stores through `*(volatile T *)ADDR` define
  every address-taken local, so expression propagation keeps earlier loads
  in place; stores to an AT_ADDRESS object do not (DrawSaveSlotSelectScreen:
  a file-local WriteVertexColor through the FIFO address).

## Tools

- `trace.search` (kinds `[]` = renumbering only; `fixed` = nodes the source
  cannot move, e.g. codegen) and `trace.replay`/`replay_many` with
  `['order', [...]]` give the numbering retail needs on the real graph.
  Only trust orders that respect the phase classes above.
- `tools/oracle/webmap.py` (oracle built with
  `tools/oracle/patches/mwcc-webs.patch` in a separate build root): each
  variable's webs, their def/use lines and which become split temps;
  `--check` compares with an unpatched oracle. Inside an inline expansion
  every node has the call's line: read webs by linear index (`at=`).
- `tools/oracle/inline_depth.py FUNC [--rounds N]` moves each helper call
  one inline pass earlier (call a forwarder's callee directly) or later
  (through a new one-line `_Deferred` wrapper) and scores the whole unit.
  A defer win means retail had a helper there: find the natural one that
  covers that call (TickSalamander's PutSalamanderBodyHome,
  PushSphereOutOfLeafFaces' RebaseQuadFrame) and check it scores the same.
  Rediscovers both earlier wrapper fixes from their parent commits.
- `tools/oracle/colour_replay.py` replays select on an allocator report; it
  ignores the simplify passes, so use it only when every node is in pass 1.
- Per-pass PCode on 1.3.2: `stages.py` (top of this file). `dump.py` also
  has `{'ir': ...}` / `{'cse': True}` IR views on 1.3.2.
- `tools/oracle/construct_search.py FUNC --class FPR --depth 2 --beam 300`
  on a single-class residue takes minutes and gives an exact spec; then
  `node_positions.py` (single moves, `--inline-groups`) and a joint move of
  two blocks narrow it to a window. "Number X between A and B" usually
  means one call one inline pass earlier or later: write a helper's body out
  at the call site, or add a one-line wrapper (DispatchActorMovementState,
  UpdateTrajectoryGroundNormalMovementState).
- Three rules that matched TestSphereVsOrientedBoxNode (read from the source):
  IroCSE drops an available direct load of a local only on a def of it or a
  store/call/asm, while a load through a loop-hoisted pointer dies on any
  store or call (so retail reloading x but keeping z means a store sat
  between the two loads). IroPropagate copies `v = expr` into its use only
  when v is read once in the block and expr has no call: a call in the
  right-hand side keeps the value in v's own register (in-place `x = x*x`).
  IROUseDef keeps a reused variable's earliest web; a later web becomes a
  split temp, below every CSE temp. Reusing a parameter that is dead by then
  gives a value that numbering.
- A codegen-numbered value that retail numbers as an object (Z_Realloc):
  IroSubable (fn_004f0040) refuses to CSE or loop-hoist `local + const` or
  `local - const` when the local is a register variable, so the backend
  shares those adds as codegen registers. Put a type conversion between the
  local and the add (a signed local fed from an unsigned parameter, so the
  add becomes `typcon(local) + const`) and the optimizer hoists it as an @
  temp instead. Dump `{'ir': 'all'}` first: if the uses read `*@N + const`
  everywhere, this is the case.
- Named locals versus `@` objects (CodeGen.c allocate_object_registers):
  arguments and user-named locals are numbered before
  Registers_BeginCoalesceWindow; `@` objects (inline-expanded locals, even
  ones in nested blocks, EFORCELOAD/loop/CSE temps) and codegen registers
  fall inside the window. Two consequences: SpillCode_CoalesceCopies merges
  two virtual registers only if both are in the window, and value numbering
  (ValueNumbering.c, `case PC_LI`) turns a repeated `li` of the same constant
  into `mr` only when the destination is in the window. So
  `for (i = 0, hit = 0; ...)` gives two `li 0` with named locals but
  `li` + `mr` once both are an inline helper's locals: retail's separate
  `li`s prove at least one is declared in the function itself.
- Reading a numbering off retail's colours (ResolveActorSweepCollision):
  after a spill, each simplify pass scans upward and pushes everything
  that has dropped below K, and colours come off in reverse push order, so
  retail's claim order splits into ascending runs that must each be one pass.
  Check that against `@` objects numbering newest-first (CSE temps below loop
  temps below EFORCELOAD below inline locals), named locals in reverse
  declaration order, and params first. A chain that interleaves "loop temps"
  with named locals means retail kept those addresses in named pointer
  locals (`Vec *contact = &sweep.contactPoint;`), written through so CSE
  makes no `@` copy that a named local could not coalesce with.
- To find a missing interference: every short-lived value's neighbour set,
  intersected with the clique, is the exact live set at its program point.
  Fit coalesced phantoms (+1 to a live set, minus the copy's root) over those
  sets instead of guessing regions.
- Volatile-only cliques (no spill) colour in reverse number order within one
  upward pass, so "retail gives X the lower register" means X numbers above
  its neighbours. SetSlotOption: three identical case bodies became one
  static inline helper (its locals then number above the CSE temps), and
  the loop's remapped input moved from a CSE temp into a block-scoped local
  of the helper declared after the rest, so it numbers above them too.
  Declaration order of the helper's locals is a separate knob from statement
  order: declare without initialisers to change one without the other.
- Stack slots once registers match: `dump.py UNIT FUNC v.py base
  "{'locals': True}"` lists our frame and the slot shifts against retail.
  Small locals (scalars, small arrays, Vecs) come first, by size, then
  newest first; an inline helper's locals are newer than every declared
  local. So moving code out of a helper moves its locals' slots: keep a
  local in a helper, or declare a competing local earlier (a top-of-function
  `f32 whole;` fixed DispatchActorMovementState's last 4 words).

## Open cases

`handoffs/numbering-plateau.md` holds the exact numbering still needed for
DrawAttractModeThrowMarkerBoard, with the forms already ruled out
(DrawVsArenaPlayerRows landed: see construct-search.md).

ResolveActorSweepCollision (GPR, 14 wrong): retail's claimed nonvolatile
registers fix the simplify passes after the `result` spill exactly:
{@2526} → {faceNormal, @2523, @2522, @2520} → {face, vertices} →
{i, anyFaceHit, shape, %69} → {params, list, head, @2512}. The replay hits
0 wrong when the clique values get extra degree of roughly list/head/@2512
+11, params +6, shape/%69 +7, i/anyFaceHit +5, vertices +2, face +1, the
loop temps +1, and @2526/faceNormal 0. No single added or removed edge,
and no numbering change alone, does it (free search floor 10). Extra degree
without extra code would be a coalesced copy's leftover edges
(SpillCode_CoalesceCopies keeps the merged register's node, and
MaterializeGraph counts it), but a phantom touching list/head would also
touch @2526 and %48/%49/%51, which are live across the whole do-loop, so
that pattern can't come from stale edges alone. Advancing the loop with
`list = node->listNext` (list dead inside the body) fixes the params and
%69 once the face branch is an inline helper (68 -> 49 bytes) but the
helper's `i`/`anyFaceHit` then share a `li` (see the value-numbering rule
above), so retail keeps them as the function's own locals. Both graphs have
identical degrees: what is left is numbering (face locals above the loop
temps) plus extra degree on @2518/list of unknown origin. Still open.
Simplify detail that turns retail's colours into a numbering requirement:
after the `result` spill one push cascades the whole clique in number
order, so retail's claim order reads off as the order
@2526 < faceNormal < @2523 < @2522 < @2520 < face < vertices < i <
anyFaceHit < shape < %69, with params, head, list and @2512 last. With
parameters fixed first, named locals before `@` objects and the `@`
sub-order (CSE < loop temps < EFORCELOAD < inline) kept, numbering alone
reaches 5 wrong only with `list` and the face locals as inline objects (a
named `list` stays at 14). Putting the whole node loop in an inline helper
gives that numbering but brings back the shared `li` and still bottoms out
at 8, so the source form is still unknown. Resolved since: named
record pointers plus named face locals declared first and `list`/`head`
declared last give retail's instructions and leave 7 wrong (99.05%); the one
phantom that zeroes it is a coalesced register at `sweep.srcPoints[1] =
*dest;` that skips `result` (a move to or from `result`, so `result` must be
in the coalesce window). Still open.
ResolveSweepVsQuadFootprint (FPR, 22 wrong, no spill): retail's volatile
registers form one chain (edgeX f0, dX f1, dZ f2, ... refOffX f11, next->z
f12, p->z f13), which needs edgeX and the cur/next load temps to stay at
degree ≥ 32 through the first scan. No single edge, removal or degree change
lowers the count.
