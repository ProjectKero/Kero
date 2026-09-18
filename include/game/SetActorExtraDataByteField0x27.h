#ifndef _GAME_SETACTOREXTRADATABYTEFIELD0X27
#define _GAME_SETACTOREXTRADATABYTEFIELD0X27

#include <dolphin/types.h>
#include "game/Actor.h"

/* value is s32-wide here, not s8: the real body (game/
 * SetActorExtraDataByteField0x27.c) only ever STORES this into an
 * 8-bit field (`*(s8 *)(extraData+0x27) = value`), which truncates
 * identically via `stb` no matter how wide the incoming parameter is
 * declared - so widening it to the sole real caller's own actual s32
 * (game/ActorEventHandlerCluster_8002D9D4.c's OpForwardTwoValues33,
 * which forwards a raw un-narrowed argSlot word) costs the callee
 * nothing while letting that caller use this header directly instead
 * of a local s32-typed override. Verified both ends stay 100%/100%
 * fuzzy-matched after this change. */
void MaybeSetActorExtraDataByteField0x27(Actor *actor, s32 value);

#endif
