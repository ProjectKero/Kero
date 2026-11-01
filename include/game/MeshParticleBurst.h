#ifndef GAME_MESHPARTICLEBURST_H
#define GAME_MESHPARTICLEBURST_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/Scene.h"

BOOL SuppressShapeDraw(Actor *node, void *item);
s32 TickMeshParticleBurst(Scene *scene, Actor *actor);
Actor *SpawnMeshParticleBurstActor(Actor *source, f32 duration, f32 speed, f32 drag, f32 gravity);

struct Actor;

/* The bytes of MeshBurstGroups a mesh burst of `source`'s shape needs. */
s32 MeshBurstGroupsSize(struct Actor *source);

#endif
