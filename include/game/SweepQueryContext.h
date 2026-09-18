#ifndef _GAME_SWEEPQUERYCONTEXT
#define _GAME_SWEEPQUERYCONTEXT

#include <dolphin/types.h>
#include <dolphin/vec.h>

/* The shared segment-sweep query record (`a`/`a1` in every consumer)
 * used throughout the large collision-sweep cluster - cross-confirmed
 * field-by-field across game/fn_800B3C44.c/game/TestSweepVsFaceWithComputedNormal.c/
 * game/TestSweepVsSkinnedMeshEntry.c/game/TestSweepVsStaticMeshEntry.c
 * (see each function's own doc comment for the derivation). Real total
 * size and most fields beyond the ones below are still unconfirmed -
 * kept as `unkNN` padding; this is deliberately a PARTIAL struct, not a
 * claim that the gaps are meaningless. `game/TestSweepVsFacePlaneAndPolygonAlt.c`/
 * game/fn_800B3D4C.c's own hand-transcribed-asm sibling accesses the
 * same fields (`+0x4`/`+0xb8`/`+0xc0`/`+0xa0`) but bakes the offsets
 * directly into inline PPC asm text rather than C-level pointer
 * arithmetic - not converted to use this struct, since there is no
 * real C-level access to retype there. */
typedef struct SweepQueryContext {
    u8 unk0[4];
    f32 margin;              /* 0x04 - segment-vs-face band/margin threshold */
    u8 unk8[0x28 - 0x8];
    Vec srcPoints[2];           /* 0x28 - 2 local-space input points, transformed into transformedPoints via TransformPoints(mtx, &transformedPoints, &srcPoints, 2) */
    u8 unk40[0xa0 - 0x40];
    Vec delta;                     /* 0xA0 - "remaining sweep" vector, transformedPoints[1] - transformedPoints[0] */
    u8 unkAC[0xb8 - 0xac];
    Vec transformedPoints[2];         /* 0xB8 - world-space transformed point pair (posA @0xB8, posB @0xC4) */
} SweepQueryContext; /* size at least 0xD0 (0xC4 + sizeof(Vec)) - real total size unconfirmed */

#endif
