#ifndef GAME_AIMLINE_H
#define GAME_AIMLINE_H

#include "game/Actor.h"
#include "game/GameState.h"
#include "game/PsVec.h"
#include "game/Vec3Math.h"
#include <dolphin/mtx.h>
#include <dolphin/types.h>

static inline Actor *GetCatapult(PlayerState *rec) {
    return rec->catapult;
}

/* Puts `dst` on the line behind `actor` along its facing, as far back as
 * `from` is now. */
static inline void PutOnAimLine(Vec *dst, Vec *from, Actor *actor) {
    Vec delta;
    f32 distance;

    SubVec(&delta, from, &actor->pos);
    distance = -ComputeDistance3D(&delta.x);
    ScaleAddVec(dst, &actor->rot[2], distance, &actor->pos);
}

#endif
