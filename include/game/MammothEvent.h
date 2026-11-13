#ifndef GAME_MAMMOTHEVENT_H
#define GAME_MAMMOTHEVENT_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/Scene.h"

struct Scene;

s32 TickMammothEvent(struct Scene *scene, Actor *actor);

Actor *SpawnMammothEvent(Actor *source, Actor *nearActor, s32 eventIndex);

void ResumeMammothEvent(Actor *actor);
void PauseMammothEvent(Actor *actor);

struct Actor;

s32 MarkMammothEventTouched(struct Actor *actor);

#endif
