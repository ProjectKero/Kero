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
