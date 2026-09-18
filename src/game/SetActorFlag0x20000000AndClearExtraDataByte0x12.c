#include <dolphin/types.h>
#include "game/Actor.h"

/**
 * @note Address: 0x80032AA4
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Zeroes the actor's own extraData byte at +0x12, then ORs 0x20000000
 * into the actor's own flags word - the same flags word and bit
 * 0x20000000 that game/CreateFadeTask.c clears
 * (`*(s32*)((u8*)obj+0x10) &= 0xDFFFFFBF`), confirming this is a real
 * actor-level flag bit, not per-extra-data.
 */
void SetActorFlag0x20000000AndClearExtraDataByte0x12(void *actor) {
    Actor *a = (Actor *) actor;
    void *extraData = a->extraData;
    *(s8 *) ((u8 *) extraData + 0x12) = 0;
    a->flags |= 0x20000000;
}
