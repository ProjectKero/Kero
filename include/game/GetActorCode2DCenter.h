#ifndef _GAME_GETACTOREXTRADATAINTFIELD0X28
#define _GAME_GETACTOREXTRADATAINTFIELD0X28

#include <dolphin/types.h>
#include "game/Actor.h"

s32 GetActorCode2DCenter(Actor *actor);

/* shortValue is s32-wide here, not s16: the real body (game/
 * ClassifySlotHeight.c) only ever STORES this into a 16-bit field
 * (`*(s16 *)(extraData+0x34) = shortValue`), which truncates
 * identically via `sth` no matter how wide the incoming parameter is
 * declared - so widening it lets the sole real caller (game/
 * ActorEventHandlerCluster_8002D488.c's OpSetActorCode2DLaunch, which
 * forwards a raw un-narrowed argSlot word) use this header directly.
 * Verified 100% fuzzy-matched on both this function and its caller
 * after this change. */
void SetActorCode2DLaunch(Actor *actor, s32 shortValue, f32 floatValue);

#endif
