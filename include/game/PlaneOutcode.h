#ifndef GAME_PLANEOUTCODE_H
#define GAME_PLANEOUTCODE_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* A single clip plane: nx*x + ny*y + nz*z + d, 0x10 bytes and kept 16-byte
 * aligned (a local Plane sits on a 16-byte boundary of the realigned frame,
 * as in TestSphereVsOrientedBoxNode). */
typedef struct Plane {
    Vec normal;
    f32 d;
} Plane __attribute__((aligned(16)));

#endif
