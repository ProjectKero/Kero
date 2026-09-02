#include <dolphin/types.h>

extern u8 lbl_80269990[0x70];

/**
 * @note Address: 0x800CDA60
 * @note Size: 0x14
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * No argument used - sets lbl_80269990's own +4 byte field to the
 * constant 1. Real struct/field names unconfirmed.
 */
void MaybeSetDebugFlagByte0x4(void) {
    lbl_80269990[4] = 1;
}
