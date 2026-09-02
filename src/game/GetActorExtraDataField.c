#include <dolphin/types.h>

/**
 * @note Address: 0x80029784
 * @note Size: 0x28
 *
 * A getter: reads `*(arg1-4)`'s own extra-data buffer (`+0x74`, same
 * field game/AllocExtraBuffer.c manages) and writes its first word
 * into `dest+0x10`, or 0 if the extra-data pointer is NULL. Part of
 * the same 0x800296E8-0x800298B8 function cluster as
 * MaybeForwardActorPoolValue's own dispatch table (see
 * game/ForwardActorPoolValue.c) - `arg1` here is dereferenced only via
 * a fixed -4 offset, the same "read backward from an incoming pointer"
 * shape several neighbors in that cluster share; real calling
 * convention (who sets up `arg1` this way) not investigated. TRUE 100%
 * match, confirmed via ground-truth disasm
 * (build/GKREB2/asm/auto_01_800296E8_text.s).
 */
void MaybeGetActorExtraDataField(void *dest, void *arg1) {
    void *actor = *(void **) ((u8 *) arg1 - 4);
    void *extraData = *(void **) ((u8 *) actor + 0x74);

    if (extraData != NULL) {
        *(s32 *) ((u8 *) dest + 0x10) = *(s32 *) extraData;
    } else {
        *(s32 *) ((u8 *) dest + 0x10) = 0;
    }
}

/**
 * @note Address: 0x800297AC
 * @note Size: 0x28
 *
 * Sibling of MaybeGetActorExtraDataField immediately above it in
 * retail: same shape, but reads the extra-data buffer's `+0xBC` field
 * instead of its first word, and falls back to -1 (not 0) when the
 * extra-data pointer is NULL. TRUE 100% match, confirmed via
 * ground-truth disasm (build/GKREB2/asm/auto_01_800296E8_text.s).
 */
void MaybeGetActorExtraDataField2(void *dest, void *arg1) {
    void *actor = *(void **) ((u8 *) arg1 - 4);
    void *extraData = *(void **) ((u8 *) actor + 0x74);

    if (extraData != NULL) {
        *(s32 *) ((u8 *) dest + 0x10) = *(s32 *) ((u8 *) extraData + 0xBC);
    } else {
        *(s32 *) ((u8 *) dest + 0x10) = -1;
    }
}
