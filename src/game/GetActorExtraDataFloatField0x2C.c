#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/fn_8007D2A0.h"

/**
 * @note Address: 0x8007D2A0
 * @note Size: 0x54
 * @note Match: 99.81% (fuzzy) - 4/21 insns differ, pure stack-slot
 * swap for 2 of the 3 scratch locals (v0x34/v0x3c land at r1+0x8/+0x10
 * in retail, this compile picks +0x10/+0x8); tried 3 declaration/
 * store-order permutations, all regressed to 6-8 mismatches. Confirmed
 * plateau, do not re-attempt via declaration reorder.
 *
 * If both `a` and `b` are non-NULL: reads `a`'s own +0x74 extraData
 * substruct's own +0x34/+0x3c/+0x40 float fields, then writes into
 * `b`'s own +0x38/+0x3c/+0x40 fields with a real component swap and
 * offset: `b->0x38 = extraData->0x34`, `b->0x3c = extraData->0x40 + c`,
 * `b->0x40 = extraData->0x3c` (confirmed via ground-truth disasm - a
 * genuine y/z-style swap with `c` added to one component, not a plain
 * copy). No-op if either `a` or `b` is NULL. Was previously unclaimed,
 * address-contiguous right before this file's own function; confirmed
 * 1 real caller (game/ActorEventHandlerCluster_8002D488.c's
 * OpForwardParams3_4). Real struct/field names unconfirmed - kept as
 * raw offsets.
 */
void fn_8007D2A0(void *a, void *b, f32 c) {
    if (a != NULL && b != NULL) {
        u8 *extraData = *(void **) ((u8 *) a + 0x74);
        u8 *dst = (u8 *) b;

        f32 v0x34 = *(f32 *) (extraData + 0x34);
        f32 sum = *(f32 *) (extraData + 0x40) + c;
        f32 v0x3c = *(f32 *) (extraData + 0x3c);

        *(s32 *) (dst + 0x38) = *(s32 *) &v0x34;
        *(s32 *) (dst + 0x3c) = *(s32 *) &sum;
        *(s32 *) (dst + 0x40) = *(s32 *) &v0x3c;
    }
}

/**
 * @note Address: 0x8007D2F4
 * @note Size: 0xC
 * @note Match: 100% (fuzzy)
 *
 * Reads a f32 from the actor's own extra-data buffer at +0x2C. Reached
 * only through g_actorEventOpcodeTable via game/ActorEventHandlerCluster_8002D488.c.
 */
f32 MaybeGetActorExtraDataFloatField0x2C(Actor *actor) {
    void *extraData = actor->extraData;
    return *(f32 *) ((u8 *) extraData + 0x2C);
}
