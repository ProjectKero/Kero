#ifndef _GAME_PROJECTACTORDECAL
#define _GAME_PROJECTACTORDECAL

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/OctreeNode.h"
#include "game/Scene.h"

struct OctreeRoot;
struct Actor;
s32 ProjectActorDecal(struct OctreeRoot *octree, struct Actor *actor, f32 radius);

#endif
