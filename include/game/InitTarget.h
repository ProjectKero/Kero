#ifndef GAME_INITTARGET_H
#define GAME_INITTARGET_H

#include <dolphin/types.h>
#include "game/Actor.h"

void InitTarget(Actor *ctx);

/* value is s32-wide here, not s8: the real body (game/
 * SetTargetTable.c) only ever STORES this into an
 * 8-bit field (`*(s8 *)(extraData+0x27) = value`), which truncates
 * identically via `stb` no matter how wide the incoming parameter is
 * declared - so widening it to the sole real caller's own actual s32
 * (game/KeroNatives_8002D9D4.c's OpSetTargetTable,
 * which forwards a raw un-narrowed argSlot word) costs the callee
 * nothing while letting that caller use this header directly instead
 * of a local s32-typed override. Verified both ends stay 100%/100%
 * fuzzy-matched after this change. */
void SetTargetTable(Actor *actor, s32 value);

#endif
