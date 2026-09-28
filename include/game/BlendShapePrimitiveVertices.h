#ifndef GAME_BLENDSHAPEPRIMITIVEVERTICES_H
#define GAME_BLENDSHAPEPRIMITIVEVERTICES_H

#include <dolphin/types.h>
#include "game/ShapeRecord.h"

void *BlendShapePrimitiveVertices(void *dst, ShapePrimitive *from, ShapePrimitive *to, f32 t);

#endif
