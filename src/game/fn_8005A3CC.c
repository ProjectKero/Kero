#include <dolphin/types.h>
#include <string.h>
#include "game/fn_8005A3CC.h"
#include "game/AllocActor.h"
#include "game/ActorType8ExtraData.h"

/**
 * @note Address: 0x8005A3CC
 * @note Size: 0xA0
 * @note Match: 78.33% (fuzzy)
 *
 * Allocates a type-8 actor (`AllocActor(8, a, -1)`), sets its
 * extraData's own `kind` field to 0x1A, zeroes its own kind-0x1A data
 * (embedded at extraData+0x10, 0x48 bytes), then stores `b` into that
 * data's own +0x24 field. Also mutates `a` itself: replaces the low 6
 * bits of `a`'s own +0x1B byte with 7, sets bit 0x8000 of `a`'s own
 * +0x10 flags word, and stores extraData+0x10 (the kind-data payload,
 * see the M5 note below) into `a`'s own +0x74 field. Was previously unclaimed; no real caller
 * found via static analysis - may be reached via a still-unidentified
 * indirect call. Real kind-0x1A data layout beyond the confirmed
 * +0x24 field unconfirmed - kept as a raw offset.
 *
 * M5 pass notes (2026-09-25): the final store writes extraData+0x10 -
 * NOT `sub` - into a+0x74, exactly matching retail (`stw r30,
 * 0x74(r28)` with r30 = extraData+0x10); the earlier first cut had
 * stored `sub`, a real (latent) value bug since no static caller exists
 * to have caught it. Consistent with ActorType8ExtraData.h's own note
 * that kind data payloads are embedded at +0x10: a->extraData ends up
 * pointing at the payload, not the kind/unk5 header. Writing that store
 * as `(u8 *) obj->extraData + 0x10` (re-deriving from obj, instead of
 * reusing the `extra` local) is what reproduces retail's register
 * allocation: keeping obj live across the byte-mutation block is what
 * makes MWCC place sub in r3 / extra in r30 / a in r28 exactly like
 * retail does, and it also matches retail's 160-byte length within 4
 * bytes. `a`'s own +0x10/+0x1B/+0x74 offsets are Actor.flags / the high
 * byte of Actor.renderSlotBits / Actor.extraData (see include/game/
 * Actor.h) - kept as raw byte offsets because retail accesses them as a
 * plain byte buffer (lbz/stb/lwz/stw); an Actor*-typed u16
 * renderSlotBits access compiles to lhz/sth, which retail does NOT do.
 * Residual vs retail is pure register allocation/scheduling (li r0 / lwz
 * ordering, li r5 scheduling, rlwimi vs rlwinm+ori, oris vs ori, the
 * 3-instruction re-derive store vs retail's single stw) - 24 raw-word
 * diffs, 78.33% fuzzy (up from the first cut's 78.00%).
 */
void fn_8005A3CC(void *a, s32 b) {
    u8 *aB = (u8 *) a;
    Actor *obj = AllocActor(8, (u32) a, -1);
    ActorType8ExtraData *sub = (ActorType8ExtraData *) obj->extraData;
    u8 *extra = (u8 *) sub + 0x10;

    sub->kind = 0x1a;
    memset(extra, 0, 0x48);
    *(s32 *) (extra + 0x24) = b;

    aB[0x1b] = (u8) ((aB[0x1b] & 0xC0) | 7);
    *(u32 *) (aB + 0x10) |= 0x8000;
    *(void **) (aB + 0x74) = (u8 *) obj->extraData + 0x10;
}
