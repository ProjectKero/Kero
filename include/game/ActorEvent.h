#ifndef GAME_ACTOREVENT_H
#define GAME_ACTOREVENT_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/KeroVM.h"
#include "game/Scene.h"

/* Starts event `index` of the actor's script, if it has one. */
static inline void StartActorEvent(Actor *actor, s32 index) {
    if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
        StartKeroEvent(g_scene->vm, actor->eventIndex, actor, index);
    }
}

#endif
