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
- **DrawChampionTurnIntro's digit column (game/ChampionDraw).**
  `s32 column = (d == 0) ? 0x40 : 0;` reproduces retail's `li 0x40; and`
  and the function's size (which also realigns every later function in the
  unit), but the halfword stores around it then interleave differently and
  fuzzy drops 94.83 -> 94.24. Under the real-delta rule it may be worth
  landing; check its raw diff first.
- **A saved FPR the body never uses (UpdateModelActor in game/ActorTrails,
  UpdateSceneViewProjection in game/SceneCamera).** The mechanism: a float
  is live across a call when registers are assigned, then its only use is
  deleted (MWCC removes a store that a later store to the same address
  overwrites). In BuildPerspectiveMtx44 a dead `m[1][1] = s` store that
  `cot` overwrites reproduces it to within two instructions.
  UpdateModelActor has no stores at all, so its vanished use is unknown.
  Ruled out there: dead, `register`, `const` and `f64` dt locals, pointer
  and aliased-Scene forms, an inline frame-dt getter, the switch in an
  inline helper.
- **Re-reading a non-const global after a branch (Mtx33ToQuat and
  QuatToMtx33 in game/QuatMath).** Retail reloads `kFloatOne` in the
  else branch where ours reuses the first load. The literal 1.0f, a
  stack read or a volatile read reproduce the scheduling but read the wrong
  object. Untried: `#pragma opt_common_subs off` around the else branch,
  a `register` local. A matrix-filling inline helper (stores through a
  pointer) does not change it.
- **Unfolded `addi rX, rY, 0` (DrawGlowRings in game/GlowRings,
  DrawFadingParticleItem in game/SparkParticles).** Retail forms each shape
  pointer as base + 0 in a new register, then copies and adds 0x10 for the
  pair's second shape, and puts `&g_glowRings` straight into r30. About 30
  spellings tried (index forms, pair and accessor helpers, typed pointers,
  `&x[0][0]`, `+ 0`, a 2-D shape type, global access); none changes the
  code. These are the only two such functions found.
- **SampleAnimBoneTree (game/AnimSkeleton).** Retail has no out-of-line
  copies of LerpAnimKeyPos, GetAnimKeyPos or GetAnimKeyRot, so it never
  called them at any inline depth: the paired-single code was probably
  written in place or as macros. Macros (`do { register ... asm { ... } }
  while (0)`) compile, but MWCC will not auto-inline a function containing
  asm unless it is marked `inline`, and macros in SampleAnimBoneTree itself
  stop it inlining into itself past one level. Best partial: `inline`
  SampleAnimBoneTrack with macros there (76 mismatches vs 86), not landed
  because PoseAnimBoneTree/EvaluateAnimChannel got worse.
- **HitBubbleTowerPart (game/BubbleTower).** The ring test as two passes of
  three with a `goto` out of both loops matches retail's loop. The same
  loops in an inline helper that returns early are worse (structural 8 vs
  6), so the goto stays. Open: retail re-reads the mover position on each
  pass and keeps a dead counter stepping by 2.
