#ifndef GAME_FLUSHRENDERSLOTITEMSSTATIC
#define GAME_FLUSHRENDERSLOTITEMSSTATIC

#include <dolphin/types.h>
#include "game/CollisionNode.h"
#include "game/DrawModelNodes.h"
#include "game/Scene.h"
#include "game/ShapeRecord.h"

void FlushRenderSlotItemsStatic(SceneView *view, CollisionNode *node, CollisionNode *child, ShapeRecord *from,
                                ShapeRecord *to, MorphShapeData *morph, f32 depth);

#endif
