#ifndef _GAME_LIQUIDABOVEGROUND
#define _GAME_LIQUIDABOVEGROUND

#include <dolphin/types.h>
#include <float.h>
#include <dolphin/mtx.h>
#include "game/GroundProbe.h"
#include "game/CourseMeshCollision.h"
#include "game/Scene.h"
#include "game/GroundHeightProbes.h"


/* Is there a liquid surface at `pos` above the course mesh's ground there
 * (so the frog would be in the liquid, not on the ground)? The surface below
 * `pos` is preferred, the one above is used otherwise; `*out` receives its
 * height. Returns 0 when neither qualifies. */
static inline s32 LiquidAboveGround(Vec *pos, f32 *out) {
    GroundProbe probe;
    f32 nearest;

    if (FindNearestNodeAndStoreResult(g_scene->courseMesh, pos, &nearest) == 0) {
        nearest = -FLT_MAX;
    }
    probe.pos = *pos;
    switch (FindLiquidSurface(&probe)) {
    case 1:
        if (probe.floorY > nearest) {
            *out = probe.floorY;
            return 1;
        }
        break;
    case 2:
        if (probe.ceilY > nearest) {
            *out = probe.ceilY;
            return 1;
        }
        break;
    case 3:
        if (probe.floorY > nearest) {
            *out = probe.floorY;
            return 1;
        }
        if (probe.ceilY > nearest) {
            *out = probe.ceilY;
            return 1;
        }
        break;
    }
    return 0;
}

#endif
