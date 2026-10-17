#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/ModelNodeDraw.h"
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/NowLoadingState.h"
#include "game/PsVec.h"
#include "game/TransformPoints.h"
#include "game/IsInLocalBox.h"

/**
 * @note Address: 0x80099744
 * @note Size: 0x134
 * @note Match: 100%
 *
 * IsInLocalRadius's box sibling: whether `target`, taken into the local space of
 * `node` and made relative to `center`, lies in the box minX <= x < maxX and
 * minZ <= z < maxZ (y is ignored). 0 while the level's flags word has bit
 * 0x20 or 0x800 set.
 *
 * The extra `localXCopy` temp (the chained assignment into `x`) and the
 * `local.z` read in the box test have no confirmed basis in retail source. They
 * only shift register allocation, and both are needed for the retail object's
 * bytes.
 */
BOOL IsInLocalBox(Actor *node, Vec *center, f32 minX, f32 maxX, f32 minZ, f32 maxZ, Actor *target) {
    AlignedMtx44 toLocal;
    Vec local;
    BOOL inside;
    f32 x;
    f32 z;
    f32 localXCopy;

    if (g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING) {
        return FALSE;
    }
    BuildNodeWorldToLocalMtx(toLocal.m, node);
    TransformPoint(&local, &target->pos, toLocal.m);
    SubVec(&local, &local, center);
    x = (localXCopy = local.x);
    z = local.z;
    if (minX <= x && x < maxX && minZ <= z && local.z < maxZ) {
        inside = TRUE;
    } else {
        inside = FALSE;
    }
    if (inside) {
        return TRUE;
    }
    return FALSE;
}
