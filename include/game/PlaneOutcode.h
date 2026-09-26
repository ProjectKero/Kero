#ifndef GAME_PLANE_OUTCODE_H
#define GAME_PLANE_OUTCODE_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* A single clip plane: nx*x + ny*y + nz*z + d. Tightly packed, stride
 * confirmed 0x10 bytes (ComputePointPlaneOutcode.c's own real disasm
 * advances its plane pointer by exactly 0x10 per iteration). */
typedef struct Plane {
    Vec normal;
    f32 d;
} Plane;

s32 ComputePointPlaneOutcode(f32 *point, s32 planeCount, Plane *planes);

#endif
