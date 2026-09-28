#ifndef GAME_SKINSHAPEPRIMITIVE_H
#define GAME_SKINSHAPEPRIMITIVE_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/ParseResourceBlobAndComputeBounds.h"
#include "game/RenderSlotExtraData.h"
#include "game/ShapeRecord.h"

ShapeSkinVertex *SkinShapePrimitive(ParsedBlobHeader *model, RenderSlotExtraData *slot, ShapePrimitive *prim, Vec *bounds);

#endif
