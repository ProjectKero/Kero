#include <dolphin/types.h>

/**
 * @note Address: 0x800F5ED0
 * @note Size: 0xA4
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_800F5E70_text.s).
 * Resets a 0x20-byte record to fixed default values (a "new game"/default
 * save-slot record, given the shape: 2 short header-ish values (0x7A,
 * 0x4F) followed by mostly-zero fields with a few small non-zero flags at
 * +0x10/+0x12/+0x1A/+0x1F). True 100% (needed a plain u8* rather than s8*
 * for the record pointer - an explicit (s8) cast on the 0x80 literal at
 * +0x1F made MWCC load it as the sign-extended `li r0, -0x80` instead of
 * retail's unsigned `li r0, 0x80`).
 */
s32 MaybeInitDefaultSaveRecord(void *arg0) {
    u8 *r = (u8 *) arg0;

    r[0x00] = 0x7A;
    r[0x01] = 0;
    r[0x02] = 0x4F;
    r[0x03] = 7;
    r[0x04] = 0;
    r[0x05] = 0;
    r[0x06] = 0;
    r[0x07] = 0;
    r[0x08] = 0;
    r[0x09] = 0;
    r[0x0A] = 0;
    r[0x0B] = 0;
    r[0x0C] = 0;
    r[0x0D] = 0;
    r[0x0E] = 0;
    r[0x0F] = 0;
    r[0x10] = 1;
    r[0x11] = 0;
    r[0x12] = 3;
    r[0x13] = 0;
    r[0x14] = 0;
    r[0x15] = 0;
    r[0x16] = 0;
    r[0x17] = 0;
    r[0x18] = 0;
    r[0x19] = 0;
    r[0x1A] = 3;
    r[0x1B] = 0;
    r[0x1C] = 0;
    r[0x1D] = 0;
    r[0x1E] = 0;
    r[0x1F] = 0x80;
    return 0;
}
