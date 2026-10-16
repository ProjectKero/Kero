---
name: kero-backlog
description: Use when looking for project-wide cleanup work in the Kero decomp, or when touching SetMovementPose / movement pose numbers. Lists deferred naming and typing tasks that are not tied to one function.
---

# Deferred project-wide tasks (Kero decomp)

## Name the movement poses

`SetMovementPose(actor, 0x13)`, `arg1->pose = 0xD`, `case 0x19:` and similar
use raw pose numbers throughout `src/game/ActorMovement.c` and the gadget
files (Chomp, Salamander, LilyPad, ...). Map each value to a name and
replace the literals with an enum in the header that owns the pose field.

Two ways to find the meaning, best used together:
- **From the code:** what sets each pose, and which movement-state handler
  each pose dispatches to. For example, 0x13 hands off to
  UpdateSwingRotationMovementState; 0x1A, 0x1D, 0x1C and 0x19 are picked by
  ground kind (0x300, 0x700, 0x400, other) when a slide ends; 0xE/0x10 come
  from ProbePathGroundAhead's results; 0x17 follows a steep face.
- **From the game:** set the pose in Dolphin (or log it from the build_nm
  build) and watch which animation and behaviour the frog shows.

Renaming must leave the DOL byte-identical (`ninja build/GKREB2/ok`).

## Collapse noise unions

See `kero-union-audit`.

## Open matching questions

Codegen puzzles that no source form has solved yet. Each function's own
comment says what differs; these notes add what was learned and what is
still untried. Verify with `python tools/elfutil.py diff build/GKREB2/obj/<unit>.o
build/GKREB2/src/<unit>.o <Func> --full`.

- **Loop preheader after the epilogue (game/DinoBird, five functions each
  12 bytes short).** Retail emits the spline-segment search's loop-invariant
  setup (`&knots[count]` and a zero) as a separate block placed after the
  function's return; ours hoists it into the guarded block. Tried:
  `if (segment < 0) {} else`, a `last` pointer local, a `seg` copy,
  `for (;;) { if (!cond) break; }`, `if (cond) do {} while (cond)`, reading
  `count` inside the if. Untried: a loop with a second entry (goto or
  fall-in), `continue`, the loop inside a switch case.
- **A saved FPR the body never uses (UpdateModelActor in game/ActorTrails,
  UpdateSceneViewProjection in game/SceneCamera).** Retail was built with
  this compiler, so some source produces it; it is open, not impossible.
  Likely mechanism: a float is live across a call when registers are
  assigned, then its only use is deleted after allocation. In
  BuildPerspectiveMtx44 a dead `m[1][1] = s` store that `cot` overwrites
  gets within two instructions, but this build never deletes that store,
  even with it moved after TanPoly (no call in between) or aimed at
  m[0][0], m[2][2], m[2][3] or m[3][2]; so retail's deleted use was some
  other construct. UpdateModelActor has no stores at all. Ruled out there:
  dead, `register`, `const` and `f64` dt locals, pointer and aliased-Scene
  forms, an inline frame-dt getter, the switch in an inline helper.
- **Re-reading a non-const global after a branch (Mtx33ToQuat and
  QuatToMtx33 in game/QuatMath).** Retail reloads `kFloatOne` in the
  else branch where ours reuses the first load. The literal 1.0f, a
  stack read or a volatile read reproduce the scheduling but read the wrong
  object. Retail also keeps m[0][0], m[1][1] and m[2][2] in registers from
  the fill into the else branch, where ours reloads m[2][2]'s copy. No
  effect or worse: opt_common_subs, opt_propagation, opt_lifetimes and
  opt_dead_assignments off for the function; a matrix-filling inline helper;
  comparing against `m` instead of the copy.
- **Saved but never used f31 (UpdateModelActor in game/ActorTrails,
  UpdateSceneViewProjection in game/SceneCamera).** A scan of every retail
  object finds only these two functions that save f31 and never read it.
  In UpdateSceneViewProjection the value is visible: the inlined
  BuildPerspectiveMtx44's SinPoly result was live across memset/TanPoly
  when registers were assigned, so it got f31, and both its copy (`fmr
  f31, f1`) and its only use were deleted afterwards. Something removes a
  use after register allocation. These keep the copy and the use: a store
  later overwritten (even immediately adjacent to the overwriting store),
  `x / cot` into that store. These remove the value before allocation, so
  f31 is not saved at all: a dead re-assignment, an empty `if`, an unread
  local. UpdateModelActor has no float local at all; its candidate is the
  frame time (`scene->frameDt`) held across the switch's calls. Whatever
  the late-deleted use is, it fixes both.
  What the compiler source says (/home/user/rayanht/mwcc/src/backend): the
  saved set is `gUsedPhysicalFPR`, marked when Coloring_SelectColors claims
  a callee-saved color (Coloring_ClaimFPRColor) for a value live across a
  call, and never unmarked afterwards. After coloring,
  peephole_optimize_block deletes (fn_004cc040) every instruction in a
  block with no predecessors, and every instruction whose defs are all
  dead. fold_constant_compare_branch turns `li rX,K` + `cmpwi rX,C` + `bt/bf`
  in one block into an unconditional `b`, cutting the fall-through block's
  only predecessor. So the use must sit in code that becomes unreachable only
  at that machine level: the IR optimizer must not fold the branch first.
  Plain C dead code is removed before coloring and gives no f31 save: code
  after `return`, `if (local flag = 0)`, `if (sizeof(..) == 0)`, float
  self-compares (114 or 118 vs 40).
  Ruled out from the pass order (CodeGen.c: COptimizer, peephole forward,
  Coloring_AllocateRegisters, prologue/epilogue, Peephole_OptimizeBlocks,
  Scheduler): allocate_saved_fprs only runs with virtual registers off (a
  setjmp call), not at -O4; eliminate_redundant_store (a store of a value
  loaded from the same address, run after coloring) does not fire across a
  call: `f32 v = scene->frameDt; Call(..); scene->frameDt = v;` gives
  retail's f31 save but keeps `lfs f31`/`stfs f31` (312 of 304 bytes).
  Holding `scene->frameDt` in a local puts it in f31 but every case then
  reads it with `fmr f1, f31`; retail reloads it from r29 in each case.
  The post-coloring float rules only delete `fmr fX, fX` and a copy back
  (`fmr fB, fA` after `fmr fA, fB`), neither of which survives a call.
  After coloring nothing deletes a store (fn_004cc040 skips fIsWrite), so
  the lost use was a register instruction. In BuildPerspectiveMtx44 these
  uses of the sine were tried: a zero test that clears `cot`, `sin * 0 +
  cot`, a dead assignment to `cot` or `depthScale`, an empty `if`, a store
  to m[0][0]; each either keeps the use (480 bytes) or loses the f31 save
  (456; retail 472). `#pragma debug_listing on` exists but the listing
  routines (PCodeListing.c fn_004c4bd0 etc.) are empty in the shipped
  compiler, so stage dumps are not available.

- **Unfolded `addi rX, rY, 0` (DrawGlowRings in game/GlowRings,
  DrawFadingParticleItem in game/SparkParticles).** Retail forms each shape
  pointer as base + 0 in a new register, then copies and adds 0x10 for the
  pair's second shape, and puts `&g_glowRings` straight into r30. About 30
  spellings tried (index forms, pair and accessor helpers, typed pointers,
  `&x[0][0]`, `+ 0`, a 2-D shape type, global access); none changes the
  code. DrawGashaponPrizePopup (game/Gashapon) shows the same thing for its
  rects: `addi rX, base, 0x60` then `addi rX, rX, 0x110` where ours folds to
  0x170. Passing the table and index through an inline
  `RectAt(table, index)` helper changes nothing.
  DrawFadingParticleItem's other symptom (the table address built in r0 and
  moved into its saved register) went away with a named pointer to the first
  table, `PackedCurveKey *innerSize = (PackedCurveKey *) curves;` (raw
  111 -> 13). The same alias in DrawGlowRings (`data->shapes[0]`,
  `data->rings[0].fade`) gets its own saved register instead, and inline
  shape helpers fold away; the `addi 0` itself is still unexplained.
- **SampleAnimBoneTree (game/AnimSkeleton).** Retail has no out-of-line
  copies of LerpAnimKeyPos, GetAnimKeyPos or GetAnimKeyRot, so it never
  called them at any inline depth: the paired-single code was probably
  written in place or as macros. Macros (`do { register ... asm { ... } }
  while (0)`) compile, but MWCC will not auto-inline a function containing
  asm unless it is marked `inline`, and macros in SampleAnimBoneTree itself
  stop it inlining into itself past one level. Best partial: `inline`
  SampleAnimBoneTrack with macros there (76 mismatches vs 86), not landed
  because PoseAnimBoneTree/EvaluateAnimChannel got worse.
- **InitTinyTee (game/TinyTee) reads its stack parameters as words.**
  Retail loads shapeE-shapeG with `lwz` (32-bit parameters) yet passes
  every shape to AppendMotionFrame(u16 frame) with no `clrlwi`. Declaring
  the shapes `s32` gives the `lwz` but adds seven `clrlwi`s; making
  AppendMotionFrame's frame `s32` breaks InitCloud and three
  BlizzardMonster ticks, which do narrow. Retail's TinyTee unit probably
  saw a different (or no) prototype for AppendMotionFrame.
- **HitBubbleTowerPart (game/BubbleTower).** The ring test as two passes of
  three with a `goto` out of both loops matches retail's loop. The same
  loops in an inline helper that returns early are worse (structural 8 vs
  6), so the goto stays. Open: retail re-reads the mover position on each
  pass and keeps a dead counter stepping by 2.

## "Text"/"Message" names (audited 2026-10-16)

The project's first find was an error-message dialog, so early names put
"text"/"message" on generic code (BindTexture, SetScreenRenderState,
game/Font.c, DrawHelpPopup and others were renamed). Be suspicious of any
new Text/Message name. The ones left are real: TextBanner (letter-by-letter
word banners), TypewriterText, the text layout and glyph drawing in
game/Font.c and game/TextLayout.c, the movie subtitle TextWindow, the
VM's ShowMessage ops and widget text, level/results/save-screen messages,
and g_sysMessageStringTable (the disc-error dialog strings).

## Signals of a wrong or placeholder name (audited 2026-10-16)

Each of these marked a name or type that early guesses got wrong; check
for them when touching code, and fix what you find:
- A function named for its mechanics: a field offset (`...Field0x24`,
  `...At0x10`), a bit (`...Flag0x2...`), "Forward/Thunk/Call/Lookup",
  "Cluster", or a `Copy`/`B`/`2`/`Alt` suffix. Name it by its job or its
  user (the DirtClod dust presets, StopTeleportMarkerParticles). A numeric
  suffix stays only for true copies with no distinguishing use
  (DrawNothing2, OpAddAlt, the timed-event log indices).
- A `padNN` or `unkNN` field that code reads or writes is a real field:
  name it (ConfigState.lastCStickX/Y, ShapeVertex.normalW).
- A cast in a loop bound (`i < (s32) count`): either the counter should be
  unsigned or the count is really signed. Drop the cast when it changes
  nothing; where it changes codegen, fix the type (ResolveCourseHandle's
  counts are s32).
