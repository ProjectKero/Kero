#include <dolphin/types.h>

extern void fn_80130614(s32 slot, s32 texCacheIndex);

/**
 * @note Address: 0x8004EFB0
 * @note Size: 0x38
 *
 * Binds texture cache slot 0 (via fn_80130614, the same texture-cache
 * bind helper game/SetActorTexturedBlendState.c calls on its own
 * texture-id field) from a nested actor's extra-data +0x32 s16 field:
 * `actor+8` is dereferenced to get a sub-object, whose own extra-data
 * (*(void**)(sub+0x74)) +0x32 supplies the texture cache index. Always
 * returns 1. No decompiled `bl` caller found yet. True 100%. Graduated
 * out of the sweep pile.
 */
s32 MaybeBindTextureFromNestedActorExtraDataField0x32_1(void *actor) {
    void *sub = *(void **) ((u8 *) actor + 8);
    void *extraData = *(void **) ((u8 *) sub + 0x74);
    fn_80130614(0, *(s16 *) ((u8 *) extraData + 0x32));
    return 1;
}

/**
 * @note Address: 0x8004EFE8
 * @note Size: 0x3C
 *
 * Sibling of MaybeBindTextureFromNestedActorExtraDataField0x32_1 above
 * (retail-contiguous, immediately following it): same
 * bind-slot-0-from-a-nested-extraData-+0x32-field shape, but reaching
 * the nested sub-object through one extra level of indirection -
 * `actor`'s own extra-data (+0x74), then that buffer's own +0x90
 * pointer, then that object's own extra-data (+0x74) supplies the
 * +0x32 texture cache index. Always returns 1. No decompiled `bl`
 * caller found yet. True 100%.
 */
s32 MaybeBindTextureFromNestedActorExtraDataField0x32_2(void *actor) {
    void *extraData = *(void **) ((u8 *) actor + 0x74);
    void *sub = *(void **) ((u8 *) extraData + 0x90);
    void *subExtraData = *(void **) ((u8 *) sub + 0x74);
    fn_80130614(0, *(s16 *) ((u8 *) subExtraData + 0x32));
    return 1;
}
