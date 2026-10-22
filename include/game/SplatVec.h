#ifndef GAME_SPLATVEC_H
#define GAME_SPLATVEC_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* Sets all of `v`'s components to `value`. */
static inline void SplatVec(Vec *v, f32 value) {
    v->x = value;
    v->y = value;
    v->z = value;
}

#endif
