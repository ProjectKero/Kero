#ifndef GAME_PLANE_OUTCODE_H
#define GAME_PLANE_OUTCODE_H

#include <dolphin/types.h>

/* A single clip plane: nx*x + ny*y + nz*z + d. Tightly packed, stride
 * confirmed 0x10 bytes (ComputePointPlaneOutcode.c's own real disasm
 * advances its plane pointer by exactly 0x10 per iteration). */
typedef struct Plane {
    f32 nx, ny, nz, d;
} Plane;

s32 ComputePointPlaneOutcode(f32 *point, s32 planeCount, Plane *planes);
s32 ClassifyBoxVsPlanes(void *box, s32 planeCount, Plane *planes);

#endif
