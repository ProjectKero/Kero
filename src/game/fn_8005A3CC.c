#include <dolphin/types.h>
#include <string.h>
#include "game/fn_8005A3CC.h"
#include "game/AllocActor.h"
#include "game/ActorType8ExtraData.h"

/**
 * @note Address: 0x8005A3CC
 * @note Size: 0xA0
 * @note Match: 78.00% (fuzzy)
 *
 * Allocates a type-8 actor (`AllocActor(8, a, -1)`), sets its
 * extraData's own `kind` field to 0x1A, zeroes its own kind-0x1A data
 * (embedded at extraData+0x10, 0x48 bytes), then stores `b` into that
 * data's own +0x24 field. Also mutates `a` itself: replaces the low 6
 * bits of `a`'s own +0x1B byte with 7, sets bit 0x8000 of `a`'s own
 * +0x10 flags word, and stores the new actor's own extraData pointer
 * into `a`'s own +0x74 field. Was previously unclaimed; no real caller
 * found via static analysis - may be reached via a still-unidentified
 * indirect call. Real kind-0x1A data layout beyond the confirmed
 * +0x24 field unconfirmed - kept as a raw offset.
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
    *(void **) (aB + 0x74) = sub;
}
