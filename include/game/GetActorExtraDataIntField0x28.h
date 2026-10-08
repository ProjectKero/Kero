#ifndef _GAME_GETACTOREXTRADATAINTFIELD0X28
#define _GAME_GETACTOREXTRADATAINTFIELD0X28

#include <dolphin/types.h>
#include "game/Actor.h"

s32 GetActorExtraDataIntField0x28(Actor *actor);

/* shortValue is s32-wide here, not s16: the real body (game/
 * ClassifySlotHeight.c) only ever STORES this into a 16-bit field
 * (`*(s16 *)(extraData+0x34) = shortValue`), which truncates
 * identically via `sth` no matter how wide the incoming parameter is
 * declared - so widening it lets the sole real caller (game/
 * ActorEventHandlerCluster_8002D488.c's OpSetActorExtraDataFields0x34And0x38, which
 * forwards a raw un-narrowed argSlot word) use this header directly.
 * Verified 100% fuzzy-matched on both this function and its caller
 * after this change. */
void SetActorExtraDataFields0x34And0x38(Actor *actor, s32 shortValue, f32 floatValue);

#endif
