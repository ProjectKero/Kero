#ifndef GAME_FROZO_H
#define GAME_FROZO_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/Scene.h"

struct Scene;

void TickFrozo(struct Scene *scene, Actor *actor);
struct FrozoExtraData;
s32 TickFrozoSwing(void *scene, Actor *actor, struct FrozoExtraData *extra);
void AddFrozoBonusBubble(struct Actor *actor, struct Actor *bubble);
Actor *SpawnFrozo(Actor *model);

#endif
