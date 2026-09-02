#include <dolphin/types.h>

/**
 * @note Address: 0x8002DDE0
 * @note Size: 0x1C
 *
 * true 100% - byte-exact match required reproducing retail's own real
 * bitfield struct layout (a 7-bit `field` followed by a 1-bit
 * reserved/flag bit sharing the same byte), confirming retail's own
 * source really did declare +0x1F this way rather than using raw
 * pointer/mask arithmetic (same class of evidence as
 * kero_indexed_load_store_plateau's struct-array-subscript fix, but
 * for bitfields instead of array strides). Event-forwarder shape
 * (owner, list) - only uses list-4 (the actor), the event's own value
 * is never read (a hardcoded constant is inserted instead). Sets
 * actor's extra-data buffer (+0x74)'s own +0x1F byte's 7-bit `field`
 * sub-field to 1. Struct/field name still unconfirmed.
 */
typedef struct {
    u8 field : 7;
    u8 bit0 : 1;
} FlagByte;

void MaybeForwardSetExtraDataFlagBits0x1F(void *owner, void *list) {
    void *actor = *(void **) ((u8 *) list - 4);
    FlagByte *extraData = *(void **) ((u8 *) actor + 0x74);

    extraData[0x1F].field = 1;
}
