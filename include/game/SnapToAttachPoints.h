#ifndef _GAME_SNAPTOATTACHPOINTS
#define _GAME_SNAPTOATTACHPOINTS

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ComputeNormalizedDelta.h"
#include "game/PsVec.h"
#include "game/Vec3NormalizeH.h"
#include "game/GetAttachPointPositions.h"

/* Puts `actor` on `host`'s first three attach points: at point 0, its
 * forward axis (rot[2]) from point 1 to point 2, and its other axes squared
 * up against host's rot[0]. Returns 0 and changes nothing when
 * GetAttachPointPositions reports no points. */
static inline s32 SnapToAttachPoints(Actor *host, Actor *actor) {
    u16 nodes[3] = {0, 1, 2};
    Vec out[3];

    if (GetAttachPointPositions(host, 3, nodes, out, 0) != 0) {
        actor->pos = out[0];
        ComputeNormalizedDelta(&actor->rot[2], &out[1], &out[2]);
        CrossVec(&actor->rot[2], &host->rot[0], &actor->rot[1]);
        NormalizeVec3(&actor->rot[1]);
        CrossVec(&actor->rot[1], &actor->rot[2], &actor->rot[0]);
        return 1;
    }
    return 0;
}

#endif
