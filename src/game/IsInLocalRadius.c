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
#include "game/IsInLocalRadius.h"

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
