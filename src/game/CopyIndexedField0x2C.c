#include <dolphin/types.h>

/**
 * @note Address: 0x80135750
 * @note Size: 0x18
 *
 * NonMatching: real logic 100% correct (confirmed via ground-truth
 * disasm) - same lwzx-vs-immediate-offset residual as
 * MaybeGetArrayElementField0xC (see kero_indexed_load_store_plateau
 * memory), not chased. Struct/field names unconfirmed. Reads an index
 * from self+8, uses it as a raw 4-byte offset from self (not self+8),
 * and copies that element's field at +0x2C into self+0x10.
 */
void MaybeCopyIndexedField0x2C(void *self) {
    s32 idx = *(s32 *) ((u8 *) self + 8);
    u8 *elem = (u8 *) self + (idx << 2);
    *(s32 *) ((u8 *) self + 0x10) = *(s32 *) (elem + 0x2C);
}
