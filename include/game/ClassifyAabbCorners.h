#ifndef GAME_CLASSIFYAABBCORNERS_H
#define GAME_CLASSIFYAABBCORNERS_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/PlaneOutcode.h"
#include "game/Actor.h"
#include "game/Scene.h"

struct Actor;

/* Produces the 8 world-space corners of a Actor's own local AABB -
 * see game/BuildNodeWorldAabbCorners.c's own doc comment. Shared by 2 real
 * callers that used to each hand-copy their own separate extern for it. */
void BuildNodeWorldAabbCorners(Vec *out, struct Actor *node, Mtx44 scratch);

s32 ClassifyAabbCorners(Vec *corners, s32 planeCount, Plane *planes);
struct SceneView;
s32 ClassifyNodeWorldAabbCorners(struct SceneView *view, Actor *node, s32 planeCount, Plane *planes);
void BuildAabbCorners(Vec *dest, Vec *min, Vec *max, Mtx44 mtx);
void ResolveNodeAabb(struct Actor *node, Vec *outMin, Vec *outMax);

#endif
