#include <dolphin/types.h>

/**
 * @note Address: 0x800510F0
 * @note Size: 0x38
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly:
 * `return field(ctx->8->0x68, +0x38) == 0;`, via a cntlzw/srwi bool-from-
 * zero idiom). Part of a small contiguous getter/setter cluster (see
 * game/IsChainedFieldClear.c's siblings 2/3 and the paired
 * MaybeSetChainedFieldFlag/2/3); walks ctx+8 then that+0x68 to reach a
 * sub-object, returning TRUE (and TRUE if either pointer is NULL) when
 * its +0x38 flag word is all-clear. No direct bl callers found -
 * likely function-pointer-table referenced. Real struct/field names
 * unconfirmed.
 */
BOOL MaybeIsChainedFieldClear2(void *ctx) {
    void *owner;
    void *sub;

    owner = *(void **) ((u8 *) ctx + 8);
    if (owner == NULL) {
        return TRUE;
    }
    sub = *(void **) ((u8 *) owner + 0x68);
    if (sub == NULL) {
        return TRUE;
    }
    return *(s32 *) ((u8 *) sub + 0x38) == 0;
}
