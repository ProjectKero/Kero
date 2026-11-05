#ifndef GAME_MOTIONTRAILBUFFER_H
#define GAME_MOTIONTRAILBUFFER_H

#include <dolphin/types.h>

/**
 * The global "motion trail" buffer (defined in game/DolphinRuntimeState.c,
 * 0x130 bytes). Zeroed in one go by OpResetTrailBufferAndComputeScale at
 * the start of each frog-launcher sequence (TickFrogLauncher's AIM_CURVE_PHASE_WAIT), so
 * every counter below starts back at 0 each cycle.
 *
 * The script natives fill it with "shape index + time" records, and
 * TickFrogLauncher's WAIT and REBUILD_TRAIL phases drain them into AppendAnimationFrame
 * calls on the launcher mark's two trail actors (trailA and trailB). Every
 * time is a frame count scaled by 1/30, and every kind is a shape index.
 *
 *  - entryTimes/entryKinds (+0x00/+0x40, 16 entries each): a parallel
 *    f32/u16 pair appended by OpAppendTrailBufferEntry (indexed by
 *    `entryCount`). The WAIT phase replays each pair onto trailA. Nothing bounds
 *    the 16 entries.
 *  - pairKindA/pairKindB/pairKindADup (+0x60/+0x62/+0x64): written once by
 *    OpSetTrailBufferPairKindsAndMode, pairKindA and pairKindADup with the
 *    same value. The WAIT phase appends the three to trailB (0.5, 0.5 and 0.0
 *    seconds).
 *  - entryKinds2/entryTimes2 (+0x66/+0xC8, 5 entries each): a second
 *    parallel u16/f32 pair, appended by OpAppendMotionTrailHistoryEntries
 *    (indexed by `entryCount2`). No reader is known.
 *  - entryCount (+0x70): the count of entryTimes/entryKinds.
 *  - mode (+0x72): set to 3 by OpSetTrailBufferPairKindsAndMode; no reader
 *    is known.
 *  - entryCount2 (+0x74): the count of entryKinds2/entryTimes2.
 *  - distanceScale (+0x78): 0.4575f / 57.6000061, set by
 *    OpResetTrailBufferAndComputeScale right after the clear. The WAIT phase
 *    divides a distance by it.
 *  - ring/ringCounter (+0x7C/+0xC4, 6 entries): a color/time/prev-counter
 *    ring written by OpAppendMotionTrailHistoryEntries. The entry at
 *    `ringCounter` gets a packed RGBA color (alpha forced to 0xFF) and a
 *    time; the entry before it (clamped at 0) gets `ringCounter` as its
 *    `prevCounter`. `ringCounter` then counts up with no wraparound: only the
 *    clear at the start of a cycle resets it, so more than 6 entries in one
 *    cycle overwrite `ringCounter` itself and what follows. No reader is
 *    known.
 *  - trackedKinds (+0xDC): see the field.
 *  - ptrCount (+0xE6): the count of actorEntries/floatEntries
 *    (AppendMotionTrailActor in game/SetFrogLauncherAimPoint.c).
 *  - actorEntries/floatEntries (+0xE8/+0x10C, 9 entries each): actors and
 *    times appended by AppendMotionTrailActor. The REBUILD_TRAIL phase appends each actor's
 *    shape index with its time to trailA. Nothing bounds the 9 entries.
 */
typedef struct MotionTrailBufferEntry {
    u32 color;         /* +0x00 rel - packed RGBA, alpha forced 0xFF */
    f32 time;          /* +0x04 rel */
    u16 prevCounter;   /* +0x08 rel - the OTHER slot's raw pre-increment ringCounter */
} MotionTrailBufferEntry; /* 0xC bytes */

typedef struct MotionTrailBuffer {
    f32 entryTimes[16];              /* +0x00 */
    u16 entryKinds[16];              /* +0x40 */
    u16 pairKindA;                   /* +0x60 */
    u16 pairKindB;                   /* +0x62 */
    u16 pairKindADup;                /* +0x64 - duplicate of pairKindA, see above */
    u16 entryKinds2[5];              /* +0x66 */
    u16 entryCount;                  /* +0x70 */
    u16 mode;                        /* +0x72 - always written literal 3 */
    u16 entryCount2;                 /* +0x74 */
    f32 distanceScale;               /* +0x78 */
    MotionTrailBufferEntry ring[6];  /* +0x7C */
    u16 ringCounter;                 /* +0xC4 - UNMASKED increment, see above */
    f32 entryTimes2[5];              /* +0xC8 */
    u16 trackedKinds[5];             /* +0xDC - the primitive texture ids the decal hook TrailDecalPrimitiveHook binds a texture for */
    u16 ptrCount;                    /* +0xE6 */
    struct Actor *actorEntries[9];  /* +0xE8 */
    f32 floatEntries[9];             /* +0x10C */
} MotionTrailBuffer; /* 0x130 bytes */

#endif
