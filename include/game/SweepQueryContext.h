#ifndef _GAME_SWEEPQUERYCONTEXT
#define _GAME_SWEEPQUERYCONTEXT

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* The segment-sweep query record (0x160 bytes) shared by the collision-sweep
 * functions: TestSweepVsFaceMesh, TestSweepVsFaceWithComputedNormal,
 * PushSweepOutOfModelMeshes, TestSweepHitsModelMeshes,
 * the sweep tests in game/SweepCollision.c (TestPointVsActor builds its own local one) and
 * ResolveActorSweepCollision, whose doc comment describes every field.
 * TestLocalSweepVsFacePlaneAndPolygon, written
 * in asm, reads the same fields (+0x4/+0xB8/+0xC0/+0xA0) by offset. */
typedef struct SweepQueryContext {
    struct Actor *self;                 /* 0x00 - the querying object (set once) */
    f32 threshold;                 /* 0x04 - margin/band threshold (called "margin" by the TestSweepVs* family) */
    struct Actor *winnerNode;                 /* 0x08 - winning candidate node, NULL until a hit improves; ResolveActorSweepCollision's own retry condition */
    f32 bestFraction;                    /* 0x0C - running best time-of-impact fraction, seeded from a large "no hit yet" sentinel (kCollisionFltMax) */
    Vec delta0;                             /* 0x10 - cached raw world-space "other - self" delta, re-derived from other's current position every retry pass */
    u8 pad1C[0x28 - 0x1c];
    Vec srcPoints[2];                          /* 0x28 - self's cached position (set once) @0x28, other's cached position (RE-READ every retry pass) @0x34; also the 2 local-space input points TransformPoints(mtx, &transformedPoints, &srcPoints, 2) transforms */
    Vec boxCorners[8];                         /* 0x40 - 8 world-space box corners of the querying actor (ResolveActorSweepCollision); nothing reads them back */
    Vec delta;                                     /* 0xA0 - "remaining sweep" vector, transformedPoints[1] - transformedPoints[0] (a DIFFERENT, later-stage delta than delta0 above) */
    u8 padAC[0xb8 - 0xac];
    Vec transformedPoints[2];                         /* 0xB8 - posA/posB, world-space transformed point pair */
    u8 padD0[0x154 - 0xd0];
    Vec contactPoint;                                     /* 0x154 - final contact-point output, copied to *other on commit */
} SweepQueryContext; /* size 0x160 */

#endif
