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
        StartKeroEvent(g_scene->vm, actor->eventIndex, (s32) actor, index);
    }
}

/* StartActorEvent that keeps the started fiber in `*fiber`; `*fiber` is left
 * alone when the actor has no event. */
static inline void StartActorEventFiber(Actor *actor, s32 index, KeroFiber **fiber) {
    if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
        *fiber = StartKeroEvent(g_scene->vm, actor->eventIndex, (s32) actor, index);
    }
}

/* Starts the course script's event, if the course has one, with message
 * `arg0` (a CourseEventMessage) and value `arg1`. */
static inline void StartCourseEvent(s32 arg0, s32 arg1) {
    if (g_resolvedCourseHandle.courseEventId != 0) {
        StartKeroEvent(g_scene->vm, g_resolvedCourseHandle.courseEventId, arg0, arg1);
    }
}

#endif
