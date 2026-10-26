#ifndef GAME_ALLOCACTORWITHBYTES_H
#define GAME_ALLOCACTORWITHBYTES_H

#include <dolphin/types.h>
#include "game/Actor.h"

Actor *AllocAnimationNode(Actor *parent, s8 kind, s8 easing);
s32 RandomSign(void);

#endif
