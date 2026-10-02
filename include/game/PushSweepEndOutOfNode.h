#ifndef GAME_PUSHSWEEPENDOUTOFNODE_H
#define GAME_PUSHSWEEPENDOUTOFNODE_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

BOOL PushSweepEndOutOfNode(Actor *node, Actor *self, Vec *from, Vec *to, f32 radius);

#endif
