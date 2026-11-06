#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/ModelNodeDraw.h"
#include "game/GameState.h"
#include "game/PsVec.h"
#include "game/Mtx44.h"
#include "game/IsInLocal.h"

/**
 * @note Address: 0x8009987C
 * @note Size: 0xC8
 * @note Match: 100%
 *
 * Whether `target` lies within `radius` of `center`, where `center` is in
 * the local space of `node`: 0 while the level's flags word has bit 0x20 or
 * 0x800 set; otherwise the target's position is taken into `node`'s space
 * and its squared distance from `center` compared with `radius` squared.
 */
BOOL IsInLocalRadius(Actor *node, Vec *center, f32 radius, Actor *target) {
    AlignedMtx44 toLocal;
    Vec local;

    if (g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING) {
        return FALSE;
    }
    BuildNodeWorldToLocalMtx(toLocal.m, node);
    TransformPoint(&local, &target->pos, toLocal.m);
    SubVec(&local, &local, center);
    return DotVec(&local, &local) < radius * radius;
}

/* Whether (x, z) lies in minX <= x < maxX, minZ <= z < maxZ. */
static inline BOOL IsInRect(f32 x, f32 z, f32 minX, f32 maxX, f32 minZ, f32 maxZ) {
    if (minX <= x && x < maxX && minZ <= z && z < maxZ) {
        return TRUE;
    }
    return FALSE;
}

/**
 * @note Address: 0x80099744
 * @note Size: 0x134
 * @note Match: 100%
 *
 * IsInLocalRadius's box sibling: whether `target`, taken into the local space of
 * `node` and made relative to `center`, lies in the box minX <= x < maxX and
 * minZ <= z < maxZ (y is ignored). 0 while the level's flags word has bit
 * 0x20 or 0x800 set.
 */
BOOL IsInLocalBox(Actor *node, Vec *center, f32 minX, f32 maxX, f32 minZ, f32 maxZ, Actor *target) {
    AlignedMtx44 toLocal;
    Vec local;

    if (g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING) {
        return FALSE;
    }
    BuildNodeWorldToLocalMtx(toLocal.m, node);
    TransformPoint(&local, &target->pos, toLocal.m);
    SubVec(&local, &local, center);
    if (IsInRect(local.x, local.z, minX, maxX, minZ, maxZ)) {
        return TRUE;
    }
    return FALSE;
}
