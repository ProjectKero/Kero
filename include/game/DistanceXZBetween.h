#ifndef GAME_DISTANCEXZBETWEEN_H
#define GAME_DISTANCEXZBETWEEN_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/PsVec.h"
#include "game/Vec3Math.h"

/* The distance from `b` to `a` in the XZ plane. */
static inline f32 DistanceXZBetween(Vec *a, Vec *b) {
    Vec delta;

    SubVecXZ(&delta, a, b);
    return ComputeXZDistance(&delta.x);
}

#endif
