#ifndef GAME_ACTIVATEACTORMANAGERWIDGET_H
#define GAME_ACTIVATEACTORMANAGERWIDGET_H

#include <dolphin/types.h>

/* `pool` is the ActorManager; returns &pool->widgets[index]. */
void *ActivateActorManagerWidget(void *pool, s32 index);

#endif
