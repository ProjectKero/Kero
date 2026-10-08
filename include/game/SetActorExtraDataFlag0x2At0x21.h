#ifndef _GAME_SETACTOREXTRADATAFLAG0X2AT0X21
#define _GAME_SETACTOREXTRADATAFLAG0X2AT0X21

#include <dolphin/types.h>
#include "game/Actor.h"

/* shortValue is s32-wide here, not s16: the real body (game/
 * SetActorExtraDataFlag0x2At0x21.c) only ever STORES this value into a
 * 16-bit field (`*(s16 *)(extraData+0x22) = shortValue`), which
 * truncates identically via `sth` no matter how wide the incoming
 * parameter is declared - so widening it to the caller's own actual
 * s32 costs the callee nothing, while letting the sole real caller
 * (game/ActorEventHandlerCluster_8002D9D4.c's OpSetActorExtraDataFields0x22And0x60, which
 * forwards a raw un-narrowed argSlot word) use this header directly
 * instead of a local s32-typed override. Verified both ends stay
 * 100%/100% fuzzy-matched after this change. */
void SetActorExtraDataFields0x22And0x60(Actor *actor, s32 shortValue, f32 floatValue);

void SetActorExtraDataFlag0x2At0x21(Actor *actor);

#endif
