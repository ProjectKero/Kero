#include <dolphin/types.h>

extern u8 lbl_802641C0[0x18];

/**
 * @note Address: 0x800869F8
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Resets lbl_802641C0's own bytes: +0x1 first, then the 5 contiguous s32
 * words spanning +0x4..+0x18 (the rest of the struct), then +0x0 last -
 * real write order confirmed via disasm, not address order. Sits inside a
 * large still-mostly-unclaimed gap (0x80086658-0x80086D90+) alongside
 * several sibling functions not yet decompiled. Real struct/field names
 * and caller unconfirmed.
 */
void fn_800869F8(void) {
    lbl_802641C0[1] = 0;
    *(s32 *) (lbl_802641C0 + 4) = 0;
    *(s32 *) (lbl_802641C0 + 8) = 0;
    *(s32 *) (lbl_802641C0 + 0xC) = 0;
    *(s32 *) (lbl_802641C0 + 0x10) = 0;
    *(s32 *) (lbl_802641C0 + 0x14) = 0;
    lbl_802641C0[0] = 0;
}
