#ifndef _GAME_REFRESHCOURSEBASIS
#define _GAME_REFRESHCOURSEBASIS

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ComputeNormalizedDelta.h"
#include "game/PsVec.h"
#include "game/Vec3NormalizeH.h"
#include "game/GetAttachPointPositions.h"

/* Re-derives the course state's frame (courseState + 0x38 position, 0x44 /
 * 0x50 / 0x5C axes) from the actor's first three node points. Returns 0 and
 * changes nothing when GetAttachPointPositions reports no points. */
static inline s32 RefreshCourseBasis(Actor *actor, u8 *courseState) {
    u16 nodes[3] = {0, 1, 2};
    Vec out[3];

    if (GetAttachPointPositions(actor, 3, nodes, out, 0) != 0) {
        *(Vec *) (courseState + 0x38) = out[0];
        ComputeNormalizedDelta((Vec *) (courseState + 0x5c), &out[1], &out[2]);
        CrossVec((Vec *) (courseState + 0x5c), (Vec *) ((u8 *) actor + 0x44), (Vec *) (courseState + 0x50));
        NormalizeVec3(courseState + 0x50);
        CrossVec((Vec *) (courseState + 0x50), (Vec *) (courseState + 0x5c), (Vec *) (courseState + 0x44));
        return 1;
    }
    return 0;
}

#endif
