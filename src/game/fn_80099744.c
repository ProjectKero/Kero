#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/BuildNodeWorldToLocalMtx.h"
#include "game/CollisionNode.h"
#include "game/GameState.h"
#include "game/PsVec.h"
#include "game/TransformPoint.h"
#include "game/fn_80099744.h"

/**
 * @note Address: 0x80099744
 * @note Size: 0x134
 * @note Match: 99.62% (fuzzy)
 *
 * fn_8009987C's box sibling: whether `target`, taken into the local space of
 * `node` and made relative to `center`, lies in the box minX <= x < maxX and
 * minZ <= z < maxZ (y is ignored). 0 while the level's flags word has bit
 * 0x20 or 0x800 set.
 */
BOOL fn_80099744(CollisionNode *node, Vec *center, f32 minX, f32 maxX, f32 minZ, f32 maxZ, Actor *target) {
    AlignedMtx44 toLocal;
    Vec local;
    BOOL inside;
    f32 x;
    f32 z;

    if (*(u32 *) ((u8 *) g_levelData + 4) & 0x820) {
        return FALSE;
    }
    BuildNodeWorldToLocalMtx(toLocal.m, node);
    TransformPoint(&local, &target->pos, toLocal.m);
    SubVec(&local, &local, center);
    x = local.x;
    z = local.z;
    if (minX <= x && x < maxX && minZ <= z && z < maxZ) {
        inside = TRUE;
    } else {
        inside = FALSE;
    }
    if (inside) {
        return TRUE;
    }
    return FALSE;
}
