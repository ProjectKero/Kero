#ifndef _GAME_BUILDANDFLUSHACTORCHILDREN
#define _GAME_BUILDANDFLUSHACTORCHILDREN

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Scene.h"
#include "game/Actor.h"

s32 BuildAndFlushActorChildren(SceneView *view, Actor *node, ShapeTable *shapeTable, Mtx44Ptr parentMtx);

#endif
