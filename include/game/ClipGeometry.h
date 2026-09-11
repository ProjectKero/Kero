#ifndef GAME_CLIPGEOMETRY_H
#define GAME_CLIPGEOMETRY_H

#include <dolphin/types.h>
#include "game/PlaneOutcode.h"

/* A clipped-polygon vertex: position plus 2 extra interpolated floats
 * (real meaning unconfirmed - plausibly a decal/UV projection coordinate
 * pair, see game/fn_800C91EC.c's own doc comment). Stride confirmed 0x14
 * bytes (5 floats) via ClipPolygonAgainstPlane's own disasm - all 5
 * fields are lerped identically on a clipped edge, and the output
 * pointer advances by exactly 0x14 per emitted vertex. */
typedef struct ClipVertex {
    f32 x, y, z;
    f32 u, v;
} ClipVertex;

s32 ClipPolygonAgainstPlane(s32 count, ClipVertex *in, Plane *plane, ClipVertex *out);

#endif
