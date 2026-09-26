#ifndef _GAME_SETCURRENTACTORCONTEXT
#define _GAME_SETCURRENTACTORCONTEXT

#include <dolphin/types.h>
#include "game/Actor.h"

void MaybeSetCurrentActorContext(Actor *actor);

/* Both value params are s32-wide here, not s16: neither real body ever
 * computes with this argument beyond a straight forward into
 * MaybeSetActorExtraDataShortField0x1C (see game/
 * CheckAndSetActorExtraDataFields0x1C0x1E0x1F.h's own comment - that
 * function only STORES it into a 16-bit field, truncating identically
 * via `sth` regardless of the passed-in width) or, for the
 * Flag0x26 sibling, never reads it at all (transparent register
 * forward). Widening lets game/ActorEventHandlerCluster_8002D9D4.c's
 * real callers (which forward raw un-narrowed argSlot words) use this
 * header directly. Verified 100%/100%/100% fuzzy-matched (both real
 * bodies plus the caller) after this change. */
void MaybeSetCurrentActorExtraDataField0x1CAndFlag0x26(Actor *dest, s32 value);
void MaybeSetCurrentActorExtraDataShortField0x1C(s32 value);

/* The actor set by MaybeSetCurrentActorContext, and its extraData. */
extern Actor *lbl_8029C0EC;
extern void *lbl_8029C0E8;

#endif
