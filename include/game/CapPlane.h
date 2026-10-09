#ifndef GAME_CAPPLANE_H
#define GAME_CAPPLANE_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/PlaneOutcode.h"
#include "game/SceneCamera.h"
#include "game/PsVec.h"
#include "game/SharedConstants.h"
#include "game/fabsf.h"

/* Sets `plane` to the horizontal plane {0, ny, 0, d}. */
static inline void MakeCapPlane(Plane *plane, f32 ny, f32 d) {
    plane->normal.x = kSegmentIntersectZero;
    plane->normal.y = ny;
    plane->normal.z = kSegmentIntersectZero;
    plane->d = d;
}

/* Where the segment `delta` from `start` crosses `plane`, if it does so
 * heading into the plane's front face. */
static inline s32 CrossesPlane(Plane *plane, Vec *delta, Vec *start, Vec *hit) {
    f32 denom;
    f32 t;

    denom = DotVec(delta, &plane->normal);
    if (fabsf(denom) < kSegmentIntersectEpsilon) {
        return 0;
    }
    if (denom > kSegmentIntersectZero) {
        return 0;
    }
    t = -(plane->d + DotVec(start, &plane->normal)) / denom;
    if (t <= kSegmentIntersectZero || t >= kSegmentIntersectOne) {
        return 0;
    }
    ScaleAddVec(hit, delta, t, start);
    return 1;
}

#endif
