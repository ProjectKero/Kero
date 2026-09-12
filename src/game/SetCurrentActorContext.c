#include <dolphin/types.h>
#include "game/CheckAndSetActorExtraDataFields0x1C0x1E0x1F.h"


/* Both handlers below are called only from fn_8002DB84/OpForwardLookupToSetCurrentActorContext (still
 * undecompiled), themselves confirmed g_actorInitValueHandlers dispatch
 * table members (table indices 326/325 respectively, found via raw
 * table-bytes scan - see game/ActorEventHandlerCluster_80026A30.c's OpForwardActorInitValueWithResolvedOffset
 * for the same table/technique). lbl_8029C0EC/lbl_8029C0E8 (both
 * currently just raw `u8[4]` gap fillers in
 * game/OSInternalStateGap1a.c, not independently typed) are read back by
 * MaybeSetActorExtraDataShortField0x1C's own real signature
 * `(void *actor, s16 value)` after being set here - consistent with a
 * small "currently active actor" context the dispatch table keeps
 * across calls rather than re-threading a pointer through every
 * handler. Names below reflect that hypothesis; not independently
 * confirmed against a screenshot/gameplay moment. */

/**
 * @note Address: 0x80074860
 * @note Size: 0x1C
 * @note Match: 100%
 *
 * Sets the global "current actor" context: lbl_8029C0EC = actor,
 * lbl_8029C0E8 = actor's own +0x74 field (the same sub-object offset
 * MaybeSetActorExtraDataShortField0x1C itself reads as "extraData" -
 * see game/CheckAndSetActorExtraDataFields0x1C0x1E0x1F.c), and sets
 * bit 0x40 on the actor's own +0x10 flags word.
 */
void MaybeSetCurrentActorContext(void *actor) {
    extern s32 lbl_8029C0E8;
    extern void *lbl_8029C0EC;

    lbl_8029C0EC = actor;
    lbl_8029C0E8 = *(s32 *) ((u8 *) actor + 0x74);
    *(s32 *) ((u8 *) actor + 0x10) = (s32) (*(s32 *) ((u8 *) actor + 0x10) | 0x40);
}

/**
 * @note Address: 0x80074838
 * @note Size: 0x28
 * @note Match: 100%
 *
 * Forwards `value` to MaybeSetActorExtraDataShortField0x1C for
 * whichever actor MaybeSetCurrentActorContext above most recently set.
 */
void MaybeSetCurrentActorExtraDataShortField0x1C(s32 value) {
    extern void *lbl_8029C0EC;

    MaybeSetActorExtraDataShortField0x1C(lbl_8029C0EC, value);
}

/**
 * @note Address: 0x800747FC
 * @note Size: 0x3C
 *
 * Sibling of MaybeSetCurrentActorExtraDataShortField0x1C above: same
 * forward to MaybeSetActorExtraDataShortField0x1C for the current actor
 * context, but ALSO ORs bit 2 into `dest->0x74`'s own +0x26 byte -
 * `dest` here is this function's OWN dispatcher-provided argument (the
 * ActorEventRecord being processed), not necessarily the SAME object as
 * lbl_8029C0EC, though in practice the dispatch table almost certainly
 * keeps them in sync (MaybeSetCurrentActorContext is index 325, this
 * function's caller fn_8002DB84 is index 326 - adjacent codes,
 * consistent with "set context" then "act on it" being 2 steps of one
 * logical operation). `value` (2nd param) is never read by this
 * function's own body - confirmed via disasm that r4 is left completely
 * untouched and forwarded straight through to
 * MaybeSetCurrentActorExtraDataShortField0x1C's own call, the same
 * "transparent register forwarding" pattern as this project's other
 * historical-mismatch cases (see
 * game/ForwardActorResultFromGameStateResults.c's own comment). True
 * 100%.
 */
void MaybeSetCurrentActorExtraDataField0x1CAndFlag0x26(void *dest, s32 value) {
    extern void *lbl_8029C0EC;

    void *extraData = *(void **) ((u8 *) dest + 0x74);

    MaybeSetActorExtraDataShortField0x1C(lbl_8029C0EC, value);
    *(u8 *) ((u8 *) extraData + 0x26) = (u8) (*(u8 *) ((u8 *) extraData + 0x26) | 2);
}
