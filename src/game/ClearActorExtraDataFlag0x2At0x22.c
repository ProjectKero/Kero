#include <dolphin/types.h>

/**
 * @note Address: 0x8005B340
 * @note Size: 0x14
 *
 * Clears bit 0x2 of a u16 field at the actor's own extra-data buffer
 * (*(void**)((u8*)actor+0x74)) +0x22. No decompiled `bl` caller found
 * yet - real field meaning unconfirmed beyond the offset/width. True
 * 100%. Graduated out of the sweep pile.
 */
void MaybeClearActorExtraDataFlag0x2At0x22(void *actor) {
    void *extraData = *(void **) ((u8 *) actor + 0x74);
    *(u16 *) ((u8 *) extraData + 0x22) &= 0xFFFFFFFD;
}
