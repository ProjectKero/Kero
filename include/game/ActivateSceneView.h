#ifndef GAME_ACTIVATEACTORMANAGERWIDGET_H
#define GAME_ACTIVATEACTORMANAGERWIDGET_H

#include <dolphin/types.h>

/* `pool` is the Scene; returns &pool->widgets[index]. */
void *ActivateSceneView(void *pool, s32 index);

#endif
