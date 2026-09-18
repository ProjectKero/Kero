#ifndef _GAME_SETACTOREXTRADATABYTEFIELD0X25
#define _GAME_SETACTOREXTRADATABYTEFIELD0X25

#include <dolphin/types.h>
#include "game/Actor.h"

/* value is s32-wide here, not s8: the real body (game/
 * SetActorExtraDataByteField0x25.c) only ever STORES this into an
 * 8-bit field (`*(s8 *)(extraData+0x25) = value`), which truncates
 * identically via `stb` no matter how wide the incoming parameter is
 * declared - so widening it lets the sole real caller (game/
 * ActorEventHandlerCluster_8002E2AC.c's OpForwardTwoValues25, which
 * forwards a raw un-narrowed argSlot word) use this header directly.
 * Verified 100% fuzzy-matched on both this function and its caller
 * after this change. */
void MaybeSetActorExtraDataByteField0x25(Actor *actor, s32 value);

/* MaybeSetActorExtraDataIntField0xA4's real signature is (void *actor,
 * s32 value) - deliberately NOT declared here. Its sole caller (game/
 * ActorEventHandlerCluster_8002E2AC.c's OpForwardParams3_2) is a
 * documented historical mismatch (extra dead float argument) and keeps
 * its own local extern; putting the real prototype here would conflict
 * with that. */

#endif
