#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/CheckAndSetActorExtraDataFields0x1C0x1E0x1F.h"
#include "game/Actor.h"

/**
 * @note Address: 0x8006279C
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Returns whether the actor's own extra-data buffer +0x1E byte counter
 * (the same field game/ActorCounterByte0x1E_1.c/_2.c decrement/increment,
 * game/ResetActorCounterByte0x1E_1.c/_2.c reset to 1) is currently 0.
 */
BOOL IsActorCounterByte0x1EZero(Actor *actor) {
    void *extraData = actor->extraData;
    return *(u8 *) ((u8 *) extraData + 0x1E) == 0;
}

/**
 * @note Address: 0x800627B0
 * @note Size: 0xC
 * @note Match: 100% (fuzzy)
 *
 * Stores a s16 into the actor's own extra-data buffer at +0x1C. Reached
 * only through g_actorEventOpcodeTable via
 * game/ActorEventHandlerCluster_8002DC24.c's OpSetActorExtraDataShortField0x1C.
 */
void SetActorExtraDataShortField0x1C(Actor *actor, s32 value) {
    void *extraData = actor->extraData;
    *(s16 *) ((u8 *) extraData + 0x1C) = value;
}

/**
 * @note Address: 0x800627BC
 * @note Size: 0x48
 * @note Match: 100% (fuzzy)
 *
 * Reached through game/ActorEventHandlerCluster_8002DC24.c's OpResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete. If a
 * 2-bit sub-field of the actor's own extra-data +0x1F byte (the same
 * byte game/ActorEventHandlerCluster_8002DC24.c's own OpForwardSetExtraDataFlagBits0x1F
 * documents as a `field:7,bit0:1` bitfield - `(byte>>1)&0x30` reads 2
 * bits inside that 7-bit `field`) is not already fully set (!= 0x30):
 * resets the extra-data +0x1E byte counter to 0, sets its own +0x2C
 * float to a shared default constant, and updates the actor's own
 * flags word with the exact same clear-mask (0xDFFFFFBF, clearing bits
 * 0x20000000/0x40) game/CreateFadeTask.c is confirmed to use, then sets
 * bit 4.
 */
void ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(Actor *actor) {
    void *extraData = actor->extraData;

    if (((*(u8 *) ((u8 *) extraData + 0x1F) >> 1) & 0x30) != 0x30) {
        *(s8 *) ((u8 *) extraData + 0x1E) = 0;
        *(f32 *) ((u8 *) extraData + 0x2C) = kExtraDataField0x2CZero;
        actor->flags &= 0xDFFFFFBF;
        actor->flags |= 4;
    }
}
