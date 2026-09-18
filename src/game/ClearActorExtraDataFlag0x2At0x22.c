#include <dolphin/types.h>
#include "game/Actor.h"

/**
 * @note Address: 0x8005B340
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Clears bit 0x2 of a u16 field at the actor's own extra-data buffer
 * +0x22. No decompiled `bl` caller found yet - real field meaning
 * unconfirmed beyond the offset/width.
 */
void MaybeClearActorExtraDataFlag0x2At0x22(void *actor) {
    void *extraData = ((Actor *) actor)->extraData;
    *(u16 *) ((u8 *) extraData + 0x22) &= 0xFFFFFFFD;
}
