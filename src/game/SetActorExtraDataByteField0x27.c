#include <dolphin/types.h>

/**
 * @note Address: 0x8007494C
 * @note Size: 0xC
 *
 * Stores a byte into the actor's own extra-data buffer
 * (*(void**)((u8*)actor+0x74)) at +0x27. Confirmed caller is
 * MaybeForwardTwoValues33 (game/ForwardTwoValues33.c), reached only
 * through g_actorInitValueHandlers. Real field meaning unconfirmed
 * beyond the offset/width. True 100%. Graduated out of the sweep pile.
 */
void MaybeSetActorExtraDataByteField0x27(void *actor, s8 value) {
    void *extraData = *(void **) ((u8 *) actor + 0x74);
    *(s8 *) ((u8 *) extraData + 0x27) = value;
}
