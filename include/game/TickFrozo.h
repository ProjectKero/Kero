#ifndef GAME_TICKFROZO_H
#define GAME_TICKFROZO_H

#include <dolphin/types.h>
#include "game/Actor.h"

void TickFrozo(void *scene, Actor *actor);
s32 TickFrozoSwing(void *scene, Actor *actor, void *extra);

#endif
