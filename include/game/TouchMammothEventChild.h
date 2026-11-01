#ifndef GAME_TOUCHMAMMOTHEVENTCHILD_H
#define GAME_TOUCHMAMMOTHEVENTCHILD_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

struct Actor;

s32 TouchMammothEventChild(struct Actor *target, struct Actor *mover, Vec *moverPos);

#endif
