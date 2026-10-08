#ifndef GAME_FLUSHACTORITEMSSTATIC
#define GAME_FLUSHACTORITEMSSTATIC

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/DrawModelNodes.h"
#include "game/Scene.h"
#include "game/ShapeRecord.h"

void FlushActorItemsStatic(SceneView *view, Actor *node, Actor *child, ShapeRecord *from,
                                ShapeRecord *to, MorphShapeData *morph, f32 depth);

#endif
