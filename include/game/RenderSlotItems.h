#ifndef GAME_RENDERSLOTITEMS_H
#define GAME_RENDERSLOTITEMS_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/MorphShapeData.h"
#include "game/ModelNodeDraw.h"
#include "game/Scene.h"
#include "game/ShapeRecord.h"

void FlushActorItems(SceneView *view, Actor *node, Actor *child, ShapeRecord *from,
                          ShapeRecord *to, MorphShapeData *morph, Vec *corners, f32 depth);

void FlushActorItemsStatic(SceneView *view, Actor *node, Actor *child, ShapeRecord *from,
                                ShapeRecord *to, MorphShapeData *morph, f32 depth);

#endif
