#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/Actor.h"
#include "game/GameState.h"
#include "game/Scene.h"
#include "game/SinCosPoly.h"
#include "game/TickLilyPadSpiral.h"
#include "game/BindActorEventRecord.h"

extern const f32 lbl_8029D950;
extern const f32 lbl_8029D954;

/**
 * @note Address: 0x80051B8C
 * @note Size: 0x240
 * @note Match: 99.76% (fuzzy)
 *
 * One tick of the lily pad's inward spiral around `anchor`. Advances the
 * spiral's progress (+0x38) by an eased step; when it reaches its limit the
 * pad switches to the launch mode (4) and starts its event. Otherwise the offset direction
 * (+0x28, +0x2C) turns by that step and places the level's player (level
 * data +0x294) at `anchor` plus the direction scaled by the remaining
 * distance, lowers the player and turns its three basis rows by a second
 * angle that accumulates in +0x48, then hands the follower actor, if any,
 * the player's offset from `anchor`.
 *
 * NonMatching: register numbering only (the early loads and the eased step
 * use f2-f4 in a different order).
 */
void TickLilyPadSpiral(ActorTick *tick, Actor *anchor, LilyPadState *state) {
    Actor *player = g_levelData->player;
    f32 cosine;
    f32 sine;
    f32 step;
    f32 dirX;
    f32 dirZ;
    f32 remaining;
    f32 x;
    f32 z;
    s32 i;

    step = lbl_8029D934 * (tick->dt * (lbl_8029D930 * state->progress + kFadeOne));
    state->progress = state->progress + step;
    if (state->progress >= lbl_8029D950) {
        state->mode = 4;
        BindActorEventRecord(g_scene->eventRecords, state->eventIndex, anchor, (void *) 2);
        return;
    }

    dirX = state->dirX;
    dirZ = state->dirZ;
    SinCosPoly(&sine, &cosine, step);
    remaining = state->radius - state->radius * (state->progress / lbl_8029D950);
    state->dirX = dirX * cosine + dirZ * sine;
    state->dirZ = dirZ * cosine - dirX * sine;
    player->pos.x = state->dirX * remaining + anchor->pos.x;
    player->pos.z = state->dirZ * remaining + anchor->pos.z;
    player->pos.y = player->pos.y - lbl_8029D954 * (lbl_8029D934 * tick->dt);
    state->spinAngle = kFadeJitterScale * tick->dt + state->spinAngle;
    SinCosPoly(&sine, &cosine, state->spinAngle);
    for (i = 0; i < 3; i++) {
        x = player->rot[i].x;
        z = player->rot[i].z;
        player->rot[i].x = x * cosine - z * sine;
        player->rot[i].z = z * cosine + x * sine;
    }
    if (state->follower != NULL) {
        u8 *followerData = (u8 *) state->follower->extraData;

        *(f32 *) (followerData + 0x28) = player->pos.x - anchor->pos.x;
        *(f32 *) (followerData + 0x30) = player->pos.z - anchor->pos.z;
    }
}
