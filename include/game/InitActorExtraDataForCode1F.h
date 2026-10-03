#ifndef GAME_INITACTOREXTRADATAFORCODE1F_H
#define GAME_INITACTOREXTRADATAFORCODE1F_H

#include <dolphin/types.h>
#include "game/Actor.h"

/* The set-up InitCtxSubtypeAndAllocExtraData does after allocating the
 * extra data of codes 0x1F and 0x42: a random phase, the node's position
 * and scale to remember, draw kind 9, and the callback ApplySharedTexMtxTexGen. */
void InitActorExtraDataForCode1F(Actor *node);

#endif
