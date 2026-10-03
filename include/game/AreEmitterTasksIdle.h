#ifndef GAME_AREEMITTERTASKSIDLE
#define GAME_AREEMITTERTASKSIDLE

#include <dolphin/types.h>

/* The two sub-state callbacks SpawnActorCode08Emitter installs. */
s32 AreEmitterTasksIdle(void *arg0);
s32 PauseEmitterTasks(void *arg0);

#endif
