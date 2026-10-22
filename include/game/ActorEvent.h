#ifndef GAME_ACTOREVENT_H
#define GAME_ACTOREVENT_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/KeroVM.h"
#include "game/Scene.h"
#include "game/ResolvedCourseHandle.h"

/* Starts event `index` of the actor's script, if it has one. */
static inline void StartActorEvent(Actor *actor, s32 index) {
    if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
        StartKeroEvent(g_scene->vm, actor->eventIndex, actor, index);
    }
}

/* Starts the course script's event, if the course has one, with the two
 * event arguments. */
static inline void StartCourseEvent(void *arg0, s32 arg1) {
    if (g_resolvedCourseHandle.hazardSoundSlot != 0) {
        StartKeroEvent(g_scene->vm, g_resolvedCourseHandle.hazardSoundSlot, arg0, arg1);
    }
}

#endif
