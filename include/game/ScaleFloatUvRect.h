#ifndef GAME_SCALEFLOATUVRECT_H
#define GAME_SCALEFLOATUVRECT_H

#include "game/DrawFloatUvRectQuad.h"
#include "game/PsVec.h"

/* Scales `rect` about `pivot` by `k`. */
static inline void ScaleFloatUvRect(FloatUvRect *rect, f32 *pivot, f32 k) {
    ScalePointAboutPivot(&rect->x0, pivot, k);
    ScalePointAboutPivot(&rect->x1, pivot, k);
}

#endif
