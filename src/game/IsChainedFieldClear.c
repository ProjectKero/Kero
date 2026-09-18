#include <dolphin/types.h>

/**
 * @note Address: 0x80051084
 * @note Size: 0x38
 * @note Match: 100%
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
BOOL MaybeIsChainedFieldClear(void *ctx) {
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

/**
 * @note Address: 0x800510BC
 * @note Size: 0x34
 * @note Match: 100%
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
s32 MaybeSetChainedFieldFlag(void *ctx) {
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

/**
 * @note Address: 0x800510F0
 * @note Size: 0x38
 * @note Match: 100%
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

/**
 * @note Address: 0x80051128
 * @note Size: 0x34
 * @note Match: 100%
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
s32 MaybeSetChainedFieldFlag2(void *ctx) {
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

/**
 * @note Address: 0x8005115C
 * @note Size: 0x38
 * @note Match: 100%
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
BOOL MaybeIsChainedFieldClear3(void *ctx) {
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

/**
 * @note Address: 0x80051194
 * @note Size: 0x34
 * @note Match: 100%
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
