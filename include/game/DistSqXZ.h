#ifndef GAME_DISTSQXZ_H
#define GAME_DISTSQXZ_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* The squared ground-plane (XZ) distance between `a` and `b`, computed in
 * place in `dx` (retail keeps every value in its load register). */
static inline f32 DistSqXZ(Vec *a, Vec *b) {
    f32 dx = a->x;
    f32 dz = a->z;

    dx -= b->x;
    dz -= b->z;
    dx *= dx;
    dx += dz * dz;
    return dx;
}

#endif
