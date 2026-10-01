#ifndef _GAME_GROUNDHEIGHTABOVE
#define _GAME_GROUNDHEIGHTABOVE

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/GroundProbe.h"
#include "game/OctreeCollision.h"
#include "game/Scene.h"
#include "game/fn_800AFFB4.h"

extern const f32 lbl_8029CAE0; /* -FLT_MAX, "no surface yet" sentinel */

/* The movement states' shared check: does a ground surface under `pos` lie
 * above the octree's nearest one? The probe's floor is preferred, the ceiling
 * is used when there is no floor above that height; `*out` receives the
 * height found. Returns 0 when neither surface qualifies. */
static inline s32 GroundHeightAbove(Vec *pos, f32 *out) {
    GroundProbe probe;
    f32 nearest;

    if (FindNearestNodeAndStoreResult(g_scene->field0x1C, pos, &nearest) == 0) {
        nearest = lbl_8029CAE0;
    }
    probe.pos = *pos;
    switch (fn_800AFFB4(&probe)) {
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
