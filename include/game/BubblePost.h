#ifndef GAME_BUBBLEPOST_H
#define GAME_BUBBLEPOST_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

s32 HitBubblePost(Actor *target, Actor *mover, Vec *moverPos);
void TickBubblePost(void *a, Actor *self);

#endif
