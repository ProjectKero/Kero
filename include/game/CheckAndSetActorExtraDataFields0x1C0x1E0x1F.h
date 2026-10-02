#ifndef _GAME_CHECKANDSETACTOREXTRADATAFIELDS0X1C0X1E0X1F
#define _GAME_CHECKANDSETACTOREXTRADATAFIELDS0X1C0X1E0X1F

#include <dolphin/types.h>
#include "game/Actor.h"

void ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(Actor *actor);
BOOL IsActorCounterByte0x1EZero(Actor *actor);

/* value is s32-wide here, not s16: the real body (game/
 * CheckAndSetActorExtraDataFields0x1C0x1E0x1F.c) only ever STORES this
 * into a 16-bit field (`*(s16 *)(extraData+0x1C) = value`), which
 * truncates identically via `sth` no matter how wide the incoming
 * parameter is declared - so widening it lets every real caller
 * (game/SetCurrentActorContext.c's own forwarders, and game/
 * ActorEventHandlerCluster_8002DC24.c's OpSetActorExtraDataShortField0x1C, both of
 * which forward raw un-narrowed argSlot words) use this header
 * directly. Verified 100% fuzzy-matched on this function and all 3
 * real callers after this change. */
void SetActorExtraDataShortField0x1C(Actor *actor, s32 value);

#endif
