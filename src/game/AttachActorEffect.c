#include <dolphin/types.h>
#include <string.h>
#include "game/AttachActorEffect.h"
#include "game/Actor.h"
#include "game/AllocActor.h"
#include "game/ActorType8ExtraData.h"

/**
 * @note Address: 0x8005A3CC
 * @note Size: 0xA0
 * @note Match: 100% (fuzzy)
 *
 * Allocates a type-8 actor (`AllocActor(8, a, -1)`), sets its
 * extraData's own `kind` field to 0x1A, zeroes its own kind-0x1A data
 * (embedded at extraData+0x10, 0x48 bytes), then stores `callback` into that
 * data's own +0x24 field. Also mutates `a` itself: replaces the low 6
 * bits of `a`'s own +0x1B byte with 7, sets bit 0x80000000 of `a`'s own
 * +0x10 flags word, and stores extraData+0x10 (the kind-data payload, see
 * ActorType8ExtraData.h) into `a`'s own +0x74 field. Returns the new actor.
 * Real kind-0x1A data layout beyond the confirmed +0x24 field unconfirmed -
 * kept as a raw offset.
 */
Actor *AttachActorEffect(Actor *a, void *callback) {
    Actor *obj = AllocActor(8, (u32) a, -1);
    ActorType8ExtraData *sub = (ActorType8ExtraData *) obj->extraData;
    u8 *extra = (u8 *) sub + 0x10;

    sub->kind = 0x1a;
    memset(extra, 0, 0x48);
    *(void **) (extra + 0x24) = callback;

    a->unk1B_lo = 7;
    a->flags |= 0x80000000;
    a->extraData = extra;
    return obj;
}
