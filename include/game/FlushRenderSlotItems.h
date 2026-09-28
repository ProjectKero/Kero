#ifndef GAME_FLUSHRENDERSLOTITEMS
#define GAME_FLUSHRENDERSLOTITEMS

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/CollisionNode.h"
#include "game/DrawModelNodes.h"
#include "game/Scene.h"
#include "game/ShapeRecord.h"

void FlushRenderSlotItems(SceneView *view, CollisionNode *node, CollisionNode *child, ShapeRecord *from,
                          ShapeRecord *to, MorphShapeData *morph, Vec *corners, f32 depth);

#endif
