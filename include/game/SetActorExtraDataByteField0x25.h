#ifndef _GAME_SETACTOREXTRADATABYTEFIELD0X25
#define _GAME_SETACTOREXTRADATABYTEFIELD0X25

#include <dolphin/types.h>
#include "game/Actor.h"

/* value is s32-wide here, not s8: the real body (game/
 * SetActorExtraDataByteField0x25.c) only ever STORES this into an
 * 8-bit field (`*(s8 *)(extraData+0x25) = value`), which truncates
 * identically via `stb` no matter how wide the incoming parameter is
 * declared - so widening it lets the sole real caller (game/
 * ActorEventHandlerCluster_8002E2AC.c's OpSetActorExtraDataByteField0x25, which
 * forwards a raw un-narrowed argSlot word) use this header directly.
 * Verified 100% fuzzy-matched on both this function and its caller
 * after this change. */
void SetActorExtraDataByteField0x25(Actor *actor, s32 value);

/* 3rd param confirmed genuinely dead - the function's sole real caller
 * (game/ActorEventHandlerCluster_8002E2AC.c's OpSetActorExtraDataIntField0xA4) sets
 * it up as a real (if unread) float argument, the widest available
 * evidence for this function's true historical signature. */
void SetActorExtraDataIntField0xA4(Actor *actor, s32 value, f32 unused);

#endif
