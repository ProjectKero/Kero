#ifndef GAME_TICKFROZO_H
#define GAME_TICKFROZO_H

#include <dolphin/types.h>
#include "game/Actor.h"

void TickFrozo(void *scene, Actor *self);
s32 TickFrozoSwing(void *scene, Actor *self, void *extra);

#endif
