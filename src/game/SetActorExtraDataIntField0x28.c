#include <dolphin/types.h>

/**
 * @note Address: 0x80099C44
 * @note Size: 0xC
 *
 * Stores a s32 into the actor's own extra-data buffer
 * (*(void**)((u8*)actor+0x74)) at +0x28 - the setter counterpart to
 * the already-landed getter MaybeGetActorExtraDataIntField0x28
 * (game/GetActorExtraDataIntField0x28.c). Confirmed caller is
 * MaybeForwardTwoValues26 (game/ForwardTwoValues26.c), reached only
 * through g_actorInitValueHandlers. True 100%. Graduated out of the
 * sweep pile.
 */
void MaybeSetActorExtraDataIntField0x28(void *actor, s32 value) {
    void *extraData = *(void **) ((u8 *) actor + 0x74);
    *(s32 *) ((u8 *) extraData + 0x28) = value;
}
