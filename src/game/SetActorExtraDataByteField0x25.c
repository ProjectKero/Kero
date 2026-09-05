#include <dolphin/types.h>
#include "game/SetActorExtraDataByteField0x25.h"

/**
 * @note Address: 0x80063114
 * @note Size: 0xC
 *
 * Stores a byte into the actor's own extra-data buffer
 * (*(void**)((u8*)actor+0x74)) at +0x25. Confirmed caller is
 * OpForwardTwoValues25 (game/ForwardTwoValues25.c), reached only
 * through g_actorInitValueHandlers. Real field meaning unconfirmed
 * beyond the offset/width. True 100%. Graduated out of the sweep pile.
 */
void MaybeSetActorExtraDataByteField0x25(void *actor, s32 value) {
    void *extraData = *(void **) ((u8 *) actor + 0x74);
    *(s8 *) ((u8 *) extraData + 0x25) = value;
}

/**
 * @note Address: 0x80063120
 * @note Size: 0xC
 *
 * Sibling of MaybeSetActorExtraDataByteField0x25 above
 * (retail-contiguous, immediately following it): same
 * actor-extra-data-setter shape, storing a s32 at +0xA4 instead. No
 * decompiled `bl` caller found yet. True 100%.
 */
void MaybeSetActorExtraDataIntField0xA4(void *actor, s32 value) {
    void *extraData = *(void **) ((u8 *) actor + 0x74);
    *(s32 *) ((u8 *) extraData + 0xA4) = value;
}
