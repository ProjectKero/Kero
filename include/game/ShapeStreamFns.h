#ifndef GAME_SHAPESTREAMFNS_H
#define GAME_SHAPESTREAMFNS_H

#include <dolphin/types.h>

/* Draws `count` primitives from an index stream in vertex format `fmt` and
 * returns the stream just past them. The ReturnThirdArg entries only return
 * `data` (layouts no shape uses). */
typedef void *(*ShapeStreamFn)(s32 fmt, s32 count, void *data);

/* Indexed by vertex layout: 9 * (hasColor + 2 * separateUvs) + uvSetCount,
 * where hasColor/separateUvs are SHAPE_PRIMITIVE_HAS_COLOR/
 * SHAPE_PRIMITIVE_SEPARATE_UVS and uvSetCount is ShapePrimitive.uvSetCount. */
extern ShapeStreamFn g_shapeTriangleStreamFns[36]; /* GX_TRIANGLES */
extern ShapeStreamFn g_shapeQuadStreamFns[36]; /* GX_QUADS */

#endif
