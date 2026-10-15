#ifndef GAME_LEVELPLAYERPROXIMITY_H
#define GAME_LEVELPLAYERPROXIMITY_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/FastSqrt.h"
#include "game/GameState.h"

/* Whether there is a level player and it is within `reach` of `actor` on the
 * ground. */
static inline s32 IsLevelPlayerFlatNear(Actor *actor, f32 reach) {
    Actor *player = g_levelData->player;

    if (player == NULL) {
        return 0;
    }
    if (actor == NULL) {
        return 0;
    }
    {
        f32 dx = player->pos.x - actor->pos.x;
        f32 dz = player->pos.z - actor->pos.z;

        if (FastSqrt(dx * dx + dz * dz) < reach) {
            return 1;
        }
        return 0;
    }
}

/* Whether there is a level player that is less than `above` over `actor` and
 * within `reach` of it on the ground. */
static inline s32 IsLevelPlayerNear(Actor *actor, f32 above, f32 reach) {
    Actor *player = g_levelData->player;
    s32 near;

    if (player == NULL) {
        return 0;
    }
    if (actor == NULL) {
        return 0;
    }
    {
        f32 dy = player->pos.y - actor->pos.y;
        f32 dx = player->pos.x - actor->pos.x;
        f32 dz = player->pos.z - actor->pos.z;

        near = dy < above;
        if (near) {
            near = FastSqrt(dx * dx + dz * dz) < reach;
        }
    }
    return near != 0;
}

/* Whether there is a level player and it is within `reach` of `actor` in 3D. */
static inline s32 IsLevelPlayerWithin(Actor *actor, f32 reach) {
    Actor *player = g_levelData->player;

    if (player == NULL) {
        return 0;
    }
    if (actor == NULL) {
        return 0;
    }
    {
        f32 dx = player->pos.x - actor->pos.x;
        f32 dy = player->pos.y - actor->pos.y;
        f32 dz = player->pos.z - actor->pos.z;

        if (FastSqrt(dz * dz + (dx * dx + dy * dy)) < reach) {
            return 1;
        }
        return 0;
    }
}

#endif
