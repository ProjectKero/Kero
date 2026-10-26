#ifndef GAME_INITTARGET_H
#define GAME_INITTARGET_H

#include <dolphin/types.h>
#include "game/Actor.h"

void InitTarget(Actor *ctx);

/* Stores `value` into the target's 8-bit field at extraData+0x27. Its
 * caller (OpSetTargetTable) passes a raw argSlot word. */
void SetTargetTable(Actor *actor, s32 value);

#endif
