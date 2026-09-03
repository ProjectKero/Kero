#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x80029F64
 * @note Size: 0x24
 *
 * True 100%. Reached only through g_actorInitValueHandlers, 0-arg (no
 * `list` use). If dest->flags2 (record's own +0x16 field, see
 * game/ActorEventRecord.h) has bit 0xC0 set, clears it and zeroes
 * dest->ownerPtr's own +0x4D4 field. Sibling of
 * MaybeForwardSetActorFlag0x40Field0x16 below (retail-contiguous,
 * immediately following it) - together they look like a paired
 * set/clear toggle on the same owner +0x4D4 state. Graduated out of the
 * sweep pile as one unit.
 */
void MaybeForwardClearActorFlag0xC0Field0x16(ActorEventRecord *dest) {
    if (dest->flags2 & 0xC0) {
        dest->flags2 &= ~0xC0;
        *(s32 *) ((u8 *) dest->ownerPtr + 0x4D4) = 0;
    }
}

/**
 * @note Address: 0x80029F88
 * @note Size: 0x1C
 *
 * Sibling of MaybeForwardClearActorFlag0xC0Field0x16 above
 * (retail-contiguous, immediately preceding it): unconditionally sets bit
 * 0x40 of dest->flags2 and stores 1 into dest->ownerPtr's own +0x4D4
 * field - the same field the sibling clears/zeroes. True 100%.
 */
void MaybeForwardSetActorFlag0x40Field0x16(ActorEventRecord *dest) {
    dest->flags2 |= 0x40;
    *(s32 *) ((u8 *) dest->ownerPtr + 0x4D4) = 1;
}
