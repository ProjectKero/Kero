#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/GameState.h"
#include "game/Scene.h"
#include "game/SinCosPoly.h"
#include "game/fn_80051B8C.h"
#include "game/fn_80134C74.h"

extern const f32 kFadeOne; /* 1.0f */
extern const f32 kFadeJitterScale; /* 0.2f */
extern const f32 lbl_8029D930;
extern const f32 lbl_8029D934;
extern const f32 lbl_8029D950;
extern const f32 lbl_8029D954;

/**
 * @note Address: 0x80051B8C
 * @note Size: 0x240
 * @note Match: 99.76% (fuzzy)
 *
 * One tick of a fade-in orbit effect around `anchor`. Advances the fade's
 * progress (+0x38) by an eased step; when it reaches its limit the effect
 * switches to mode 4 and starts its event. Otherwise the offset direction
 * (+0x28, +0x2C) turns by that step and places the level's player (level
 * data +0x294) at `anchor` plus the direction scaled by the remaining
 * distance, lowers the player and turns its three basis rows by a second
 * angle that accumulates in +0x48, then hands the follower actor, if any,
 * the player's offset from `anchor`.
 *
 * NonMatching: register numbering only (the early loads and the eased step
 * use f2-f4 in a different order).
 */
void fn_80051B8C(ActorTick *tick, Actor *anchor, FadeOrbitExtraData *fade) {
    Actor *player = *(Actor **) ((u8 *) g_levelData + 0x294);
    f32 cosine;
    f32 sine;
    f32 step;
    f32 dirX;
    f32 dirZ;
    f32 remaining;
    f32 x;
    f32 z;
    s32 i;

    step = lbl_8029D934 * (tick->dt * (lbl_8029D930 * fade->progress + kFadeOne));
    fade->progress = fade->progress + step;
    if (fade->progress >= lbl_8029D950) {
        fade->mode = 4;
        fn_80134C74(g_scene->eventRecords, fade->eventIndex, anchor, (void *) 2);
        return;
    }

    dirX = fade->dirX;
    dirZ = fade->dirZ;
    SinCosPoly(&sine, &cosine, step);
    remaining = fade->radius - fade->radius * (fade->progress / lbl_8029D950);
    fade->dirX = dirX * cosine + dirZ * sine;
    fade->dirZ = dirZ * cosine - dirX * sine;
    player->pos.x = fade->dirX * remaining + anchor->pos.x;
    player->pos.z = fade->dirZ * remaining + anchor->pos.z;
    player->pos.y = player->pos.y - lbl_8029D954 * (lbl_8029D934 * tick->dt);
    fade->spinAngle = kFadeJitterScale * tick->dt + fade->spinAngle;
    SinCosPoly(&sine, &cosine, fade->spinAngle);
    for (i = 0; i < 3; i++) {
        x = player->rot[i].x;
        z = player->rot[i].z;
        player->rot[i].x = x * cosine - z * sine;
        player->rot[i].z = z * cosine + x * sine;
    }
    if (fade->follower != NULL) {
        u8 *followerData = (u8 *) fade->follower->extraData;

        *(f32 *) (followerData + 0x28) = player->pos.x - anchor->pos.x;
        *(f32 *) (followerData + 0x30) = player->pos.z - anchor->pos.z;
    }
}
