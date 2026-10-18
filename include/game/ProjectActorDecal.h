#ifndef _GAME_PROJECTACTORDECAL
#define _GAME_PROJECTACTORDECAL

#include <dolphin/types.h>

struct OctreeRoot;
struct Actor;
s32 ProjectActorDecal(struct OctreeRoot *octree, struct Actor *actor, f32 radius);

#endif
