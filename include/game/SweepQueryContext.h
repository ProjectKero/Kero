#ifndef _GAME_SWEEPQUERYCONTEXT
#define _GAME_SWEEPQUERYCONTEXT

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* The shared segment-sweep query record (`a`/`a1`/`sweep`/`record` in
 * various consumers) used throughout the large collision-sweep cluster -
 * cross-confirmed field-by-field across game/TestSweepVsFaceMesh.c/
 * game/TestSweepVsFaceWithComputedNormal.c/game/TestSweepVsSkinnedMeshEntry.c/
 * game/TestSweepVsStaticMeshEntry.c/game/TestNodeCollisionCluster.c
 * (TestPointVsActor's own local scratch build of it) and
 * game/ResolveActorSweepCollision.c's own extensively-documented driver
 * (real confirmed total size 0x160, from that file's own doc comment -
 * see it for the full per-field derivation, not repeated here). Real
 * total size is now confirmed; fields beyond the ones below are still
 * unconfirmed - kept as `unkNN` padding. `game/TestSweepVsFacePlaneAndPolygonAlt.c`/
 * game/fn_800B3D4C.c's own hand-transcribed-asm sibling accesses the
 * same fields (`+0x4`/`+0xb8`/`+0xc0`/`+0xa0`) but bakes the offsets
 * directly into inline PPC asm text rather than C-level pointer
 * arithmetic - not converted to use this struct, since there is no
 * real C-level access to retype there. */
typedef struct SweepQueryContext {
    void *self;                 /* 0x00 - the querying object (set once) */
    f32 threshold;                 /* 0x04 - margin/band threshold (called "margin" by the TestSweepVs* family) */
    void *winnerNode;                 /* 0x08 - winning candidate node, NULL until a hit improves; ResolveActorSweepCollision.c's own retry condition */
    f32 bestFraction;                    /* 0x0C - running best time-of-impact fraction, seeded from a large "no hit yet" sentinel (kCollisionFltMax) */
    Vec delta0;                             /* 0x10 - cached raw world-space "other - self" delta, re-derived from other's current position every retry pass */
    u8 unk1C[0x28 - 0x1c];
    Vec srcPoints[2];                          /* 0x28 - self's cached position (set once) @0x28, other's cached position (RE-READ every retry pass) @0x34; also the 2 local-space input points TransformPoints(mtx, &transformedPoints, &srcPoints, 2) transforms */
    u8 unk40[0xa0 - 0x40];
    Vec delta;                                     /* 0xA0 - "remaining sweep" vector, transformedPoints[1] - transformedPoints[0] (a DIFFERENT, later-stage delta than delta0 above) */
    u8 unkAC[0xb8 - 0xac];
    Vec transformedPoints[2];                         /* 0xB8 - posA/posB, world-space transformed point pair */
    u8 unkD0[0x154 - 0xd0];
    Vec contactPoint;                                     /* 0x154 - final contact-point output, copied to *other on commit */
} SweepQueryContext; /* size 0x160, confirmed via game/ResolveActorSweepCollision.c's own doc comment */

#endif
