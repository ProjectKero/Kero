#ifndef GAME_TICKFROZO_H
#define GAME_TICKFROZO_H

#include <dolphin/types.h>
#include "game/Actor.h"

void TickFrozo(void *a, Actor *self);
s32 TickFrozoSwing(void *a, Actor *self, void *extra);

#endif
