#ifndef GAME_ACTORTICK_H
#define GAME_ACTORTICK_H

#include <dolphin/types.h>

/* The first argument of an actor's tick callback. */
typedef struct ActorTick {
    f32 time; /* 0x00: running time */
    f32 dt; /* 0x04: frame time */
    u8 pad08[4];
    struct SceneCamera *camera; /* 0x0C: the camera the frame is drawn with */
    u8 pad10[0x44 - 0x10];
    struct ActorEventRecordManager *eventRecords; /* 0x44: the scene's (StartActorEvent's owner) */
} ActorTick;

#endif
