#include <dolphin/types.h>
#include "game/SetCurrentActorContext.h"
#include "game/CheckAndSetActorExtraDataFields0x1C0x1E0x1F.h"
#include "game/Actor.h"

/* This unit's .sbss, defined last-first: MWCC emits uninitialized small data in reverse order. */
Actor *g_currentActor;
void *g_currentActorExtra;


/* The handlers below are called only from fn_8002DB84/OpForwardLookupToSetCurrentActorContext (still
 * undecompiled), themselves confirmed g_actorEventOpcodeTable dispatch
 * table members (table indices 326/325 respectively, found via raw
 * table-bytes scan - see game/ActorEventHandlerCluster_80026A30.c's OpForwardActorInitValueWithResolvedOffset
 * for the same table/technique). g_currentActor/g_currentActorExtra are read back by
 * SetActorExtraDataShortField0x1C's own real signature
 * `(void *actor, s16 value)` after being set here - consistent with a
 * small "currently active actor" context the dispatch table keeps
 * across calls rather than re-threading a pointer through every
 * handler. Names below reflect that hypothesis; not independently
 * confirmed against a screenshot/gameplay moment. */

/**
 * @note Address: 0x800747FC
 * @note Size: 0x3C
 * @note Match: 100% (fuzzy)
 *
 * Sibling of SetCurrentActorExtraDataShortField0x1C below: same
 * forward to SetActorExtraDataShortField0x1C for the current actor
 * context, but ALSO ORs bit 2 into `dest->extraData`'s own +0x26 byte -
 * `dest` here is this function's OWN dispatcher-provided argument (the
 * ActorEventRecord being processed), not necessarily the SAME object as
 * g_currentActor, though in practice the dispatch table almost certainly
 * keeps them in sync (SetCurrentActorContext is index 325, this
 * function's caller fn_8002DB84 is index 326 - adjacent codes,
 * consistent with "set context" then "act on it" being 2 steps of one
 * logical operation). `value` (2nd param) is never read by this
 * function's own body - confirmed via disasm that r4 is left completely
 * untouched and forwarded straight through to
 * SetCurrentActorExtraDataShortField0x1C's own call, the same
 * "transparent register forwarding" pattern as this project's other
 * historical-mismatch cases (see
 * game/ForwardActorResultFromGameStateResults.c's own comment).
 */
void SetCurrentActorExtraDataField0x1CAndFlag0x26(Actor *dest, s32 value) {

    void *extraData = dest->extraData;

    SetActorExtraDataShortField0x1C(g_currentActor, value);
    *(u8 *) ((u8 *) extraData + 0x26) = (u8) (*(u8 *) ((u8 *) extraData + 0x26) | 2);
}

/**
 * @note Address: 0x80074838
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Forwards `value` to SetActorExtraDataShortField0x1C for
 * whichever actor SetCurrentActorContext below most recently set.
 */
void SetCurrentActorExtraDataShortField0x1C(s32 value) {

    SetActorExtraDataShortField0x1C(g_currentActor, value);
}

/**
 * @note Address: 0x80074860
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Sets the global "current actor" context: g_currentActor = actor,
 * g_currentActorExtra = actor's own +0x74 field (the same sub-object offset
 * SetActorExtraDataShortField0x1C itself reads as "extraData" -
 * see game/CheckAndSetActorExtraDataFields0x1C0x1E0x1F.c), and sets
 * bit 0x40 on the actor's own +0x10 flags word.
 */
void SetCurrentActorContext(Actor *actor) {

    g_currentActor = actor;
    g_currentActorExtra = actor->extraData;
    actor->flags |= ACTOR_FLAG_HIDDEN;
}
