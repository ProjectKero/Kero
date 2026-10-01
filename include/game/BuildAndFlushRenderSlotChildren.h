#ifndef _GAME_BUILDANDFLUSHRENDERSLOTCHILDREN
#define _GAME_BUILDANDFLUSHRENDERSLOTCHILDREN

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Scene.h"
#include "game/Actor.h"

s32 BuildAndFlushRenderSlotChildren(SceneView *view, Actor *node, ShapeTable *shapeTable, Mtx44Ptr parentMtx);

#endif
