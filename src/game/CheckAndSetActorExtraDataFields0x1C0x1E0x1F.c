#include <dolphin/types.h>
#include "game/CheckAndSetActorExtraDataFields0x1C0x1E0x1F.h"

/**
 * @note Address: 0x8006279C
 * @note Size: 0x14
 *
 * Returns whether the actor's own extra-data buffer
 * (*(void**)((u8*)actor+0x74)) +0x1E byte counter (the same field
 * game/ActorCounterByte0x1E_1.c/_2.c decrement/increment,
 * game/ResetActorCounterByte0x1E_1.c/_2.c reset to 1) is currently 0.
 * No decompiled `bl` caller found yet. True 100%. Graduated out of the
 * sweep pile.
 */
BOOL MaybeIsActorCounterByte0x1EZero(void *actor) {
    void *extraData = *(void **) ((u8 *) actor + 0x74);
    return *(u8 *) ((u8 *) extraData + 0x1E) == 0;
}

/**
 * @note Address: 0x800627B0
 * @note Size: 0xC
 * @note Match: 100%
 *
 * Stores a s16 into the actor's own extra-data buffer at +0x1C. Reached
 * only through g_actorInitValueHandlers via
 * game/ActorEventHandlerCluster_8002DC24.c's OpForwardTwoValues31.
 */
void MaybeSetActorExtraDataShortField0x1C(void *actor, s32 value) {
    void *extraData = *(void **) ((u8 *) actor + 0x74);
    *(s16 *) ((u8 *) extraData + 0x1C) = value;
}

/**
 * @note Address: 0x800627BC
 * @note Size: 0x48
 *
 * Reached through game/ActorEventHandlerCluster_8002DC24.c's OpForwardIntEvent3. If a
 * 2-bit sub-field of the actor's own extra-data +0x1F byte (the same
 * byte game/ActorEventHandlerCluster_8002DC24.c's own OpForwardSetExtraDataFlagBits0x1F
 * documents as a `field:7,bit0:1` bitfield - `(byte>>1)&0x30` reads 2
 * bits inside that 7-bit `field`) is not already fully set (!= 0x30):
 * resets the extra-data +0x1E byte counter to 0, sets its own +0x2C
 * float to a shared default constant, and updates the actor's own
 * +0x10 flags word with the exact same clear-mask
 * (0xDFFFFFBF, clearing bits 0x20000000/0x40) game/CreateFadeTask.c is
 * confirmed to use, then sets bit 4. True 100%.
 */
void MaybeResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(void *actor) {
    extern const f32 kExtraDataField0x2CZero;
    void *extraData = *(void **) ((u8 *) actor + 0x74);

    if (((*(u8 *) ((u8 *) extraData + 0x1F) >> 1) & 0x30) != 0x30) {
        *(s8 *) ((u8 *) extraData + 0x1E) = 0;
        *(f32 *) ((u8 *) extraData + 0x2C) = kExtraDataField0x2CZero;
        *(s32 *) ((u8 *) actor + 0x10) &= 0xDFFFFFBF;
        *(s32 *) ((u8 *) actor + 0x10) |= 4;
    }
}
