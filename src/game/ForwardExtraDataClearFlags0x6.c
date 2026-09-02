#include <dolphin/types.h>

/**
 * @note Address: 0x80029138
 * @note Size: 0x1C
 *
 * Real logic confirmed via ground-truth disasm; field name unconfirmed.
 * Event-forwarder shape, but with owner/list roles swapped versus the
 * usual convention - list-8 is the actor, list-4 is the mask. Clears
 * `mask` bits out of actor's extra-data buffer (+0x74)'s own +6 u16
 * field. Sibling of MaybeForwardExtraDataSetFlags0x6 (sets instead of
 * clears).
 */
void MaybeForwardExtraDataClearFlags0x6(void *owner, void *list) {
    void *actor = *(void **) ((u8 *) list - 8);
    s32 mask = *(s32 *) ((u8 *) list - 4);
    u16 *extraData = *(void **) ((u8 *) actor + 0x74);

    *(u16 *) ((u8 *) extraData + 6) &= ~mask;
}
