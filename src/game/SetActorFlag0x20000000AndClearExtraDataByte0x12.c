#include <dolphin/types.h>

/**
 * @note Address: 0x80032AA4
 * @note Size: 0x1C
 *
 * Zeroes the actor's own extra-data (*(void**)((u8*)actor+0x74)) byte at
 * +0x12, then ORs 0x20000000 into the actor's own flags word at +0x10 -
 * the same actor+0x10 flags word and bit 0x20000000 that
 * game/CreateFadeTask.c clears (`*(s32*)((u8*)obj+0x10) &= 0xDFFFFFBF`),
 * confirming this is a real actor-level flag bit, not per-extra-data.
 * No decompiled `bl` caller found yet. True 100%. Graduated out of the
 * sweep pile.
 */
void MaybeSetActorFlag0x20000000AndClearExtraDataByte0x12(void *actor) {
    void *extraData = *(void **) ((u8 *) actor + 0x74);
    *(s8 *) ((u8 *) extraData + 0x12) = 0;
    *(s32 *) ((u8 *) actor + 0x10) |= 0x20000000;
}
