#ifndef GAME_SHAPETABLE_H
#define GAME_SHAPETABLE_H

#include <dolphin/types.h>
#include "game/Scene.h"
#include "game/ShapeRecord.h"

struct ShapeTable *AllocShapeTable(s32 count);

s32 AppendShapeTableEntry(ShapeTable *table, ShapeRecord *shape);

ShapeRecord *GetShapeTableFaceMeshes(ShapeTable *table, s32 index);

void ResetShapeTable(ShapeTable *table);

#endif
