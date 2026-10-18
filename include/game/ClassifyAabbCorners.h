#ifndef GAME_CLASSIFYAABBCORNERS_H
#define GAME_CLASSIFYAABBCORNERS_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/PlaneOutcode.h"
#include "game/SceneCamera.h"

s32 ClassifyAabbCorners(Vec *corners, s32 planeCount, Plane *planes);
struct SceneView;
s32 ClassifyNodeWorldAabbCorners(struct SceneView *view, void *node, s32 planeCount, Plane *planes);
void BuildAabbCorners(void *dest, f32 *minVec, f32 *maxVec, void *mtx);
void ResolveNodeAabb(struct Actor *node, Vec *outMin, Vec *outMax);

#endif
