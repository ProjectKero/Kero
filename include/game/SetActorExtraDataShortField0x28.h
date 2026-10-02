#ifndef _GAME_SETACTOREXTRADATASHORTFIELD0X28
#define _GAME_SETACTOREXTRADATASHORTFIELD0X28

#include <dolphin/types.h>
#include "game/Actor.h"

/* value is s32-wide here, not s16: the real body (game/
 * SetActorExtraDataShortField0x28.c) only ever STORES this into a
 * 16-bit field (`*(s16 *)(extraData+0x28) = value`), which truncates
 * identically via `sth` no matter how wide the incoming parameter is
 * declared - so widening it lets the sole real caller (game/
 * ActorEventHandlerCluster_8002C040.c's OpSetActorExtraDataShortField0x28, which
 * forwards a raw un-narrowed argSlot word) use this header directly.
 * Verified 100% fuzzy-matched on both this function and its caller
 * after this change. */
void *SetActorExtraDataShortField0x28(Actor *actor, s32 value);

#endif
