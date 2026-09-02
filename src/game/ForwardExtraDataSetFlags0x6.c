#include <dolphin/types.h>

/**
 * @note Address: 0x80029154
 * @note Size: 0x1C
 *
 * Real logic confirmed via ground-truth disasm; field name unconfirmed.
 * Sibling of MaybeForwardExtraDataClearFlags0x6 immediately above it in
 * retail - same shape (list-8 actor, list-4 mask), but ORs the mask
 * into actor's extra-data buffer (+0x74)'s own +6 u16 field instead of
 * clearing.
 */
void MaybeForwardExtraDataSetFlags0x6(void *owner, void *list) {
    void *actor = *(void **) ((u8 *) list - 8);
    s32 mask = *(s32 *) ((u8 *) list - 4);
    u16 *extraData = *(void **) ((u8 *) actor + 0x74);

    *(u16 *) ((u8 *) extraData + 6) |= mask;
}
