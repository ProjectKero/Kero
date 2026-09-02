#include <dolphin/types.h>

/**
 * @note Address: 0x80051194
 * @note Size: 0x34
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Part of a small contiguous getter/setter cluster (see
 * game/SetChainedFieldFlag.c's siblings 2/3 and the paired
 * MaybeIsChainedFieldClear/2/3); walks ctx+8 then that+0x68 to reach a
 * sub-object and, if found, ORs bit 0x4 into its +0x18 u16 flags field.
 * Always returns 0. No direct bl callers found - likely
 * function-pointer-table referenced. Real struct/field names
 * unconfirmed.
 */
s32 MaybeSetChainedFieldFlag3(void *ctx) {
    void *owner;
    void *sub;

    owner = *(void **) ((u8 *) ctx + 8);
    if (owner == NULL) {
        return 0;
    }
    sub = *(void **) ((u8 *) owner + 0x68);
    if (sub != NULL) {
        *(u16 *) ((u8 *) sub + 0x18) |= 4;
    }
    return 0;
}
