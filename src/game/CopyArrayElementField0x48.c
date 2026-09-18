#include <dolphin/types.h>

/**
 * @note Address: 0x800A60A8
 * @note Size: 0x18
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm; struct/field names
 * unconfirmed. Element stride 0x60, base offset 0xC. Copies an
 * element's field at +0x48 into its own field at +0x4.
 */
void MaybeCopyArrayElementField0x48(void *base, s32 index) {
    u8 *elem = (u8 *) base + index * 0x60 + 0xC;
    *(s32 *) (elem + 4) = *(s32 *) (elem + 0x48);
}
