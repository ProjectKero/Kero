#ifndef GAME_STEERHEADING_H
#define GAME_STEERHEADING_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/NormalizeVec3Into.h"
#include "game/PsVec.h"
#include "game/SharedConstants.h"
#include "game/UnitAxes.h"
#include "game/Vec3NormalizeH.h"
#include "game/fabsf.h"

extern f32 kSteerRate;
extern const f32 kSteerEpsilon;

/* Puts in `heading` the direction `actor` faces turned toward the unit
 * direction `want`: kSteerRate times the difference, over `dt` seconds. */
static inline void SteerHeadingToward(Vec *heading, Actor *actor, Vec *want, f32 dt) {
    Vec delta;
    f32 turn;
    f32 step;

    SubVec(&delta, want, &actor->rot[2]);
    turn = kSteerRate * NormalizeVec3(&delta);
    if (fabsf(turn) <= kSteerEpsilon) {
        heading->x = actor->rot[2].x;
        heading->y = actor->rot[2].y;
        heading->z = actor->rot[2].z;
        NormalizeVec3(heading);
    } else {
        step = turn * dt;
        ScaleAddVec(heading, &delta, step, &actor->rot[2]);
        NormalizeVec3(heading);
    }
}

/* Faces the basis `rot` (an actor's rot) along `heading` and rebuilds the rest
 * of it around the world up axis. */
static inline void FaceBasisAlong(Vec *rot, Vec *heading) {
    NormalizeVec3Into(&rot[2], heading);
    CrossVec(&g_unitAxes[1], &rot[2], &rot[0]);
    NormalizeVec3(&rot[0]);
    CrossVec(&rot[2], &rot[0], &rot[1]);
    NormalizeVec3(&rot[1]);
}

#endif
