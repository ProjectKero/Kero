#include <dolphin/types.h>
#include "game/SetActorExtraDataByteField0x25.h"
#include "game/Actor.h"

/**
 * @note Address: 0x80063114
 * @note Size: 0xC
 * @note Match: 100% (fuzzy)
 *
 * Stores a byte into the actor's own extra-data buffer at +0x25.
 * Confirmed caller is OpForwardTwoValues25 (game/ForwardTwoValues25.c),
 * reached only through g_actorEventOpcodeTable.
 */
void MaybeSetActorExtraDataByteField0x25(Actor *actor, s32 value) {
    void *extraData = actor->extraData;
    *(s8 *) ((u8 *) extraData + 0x25) = value;
}

/**
 * @note Address: 0x80063120
 * @note Size: 0xC
 * @note Match: 100.00% (fuzzy)
 *
 * Sibling of MaybeSetActorExtraDataByteField0x25 above
 * (retail-contiguous, immediately following it): same
 * actor-extra-data-setter shape, storing a s32 at +0xA4 instead.
 */
void MaybeSetActorExtraDataIntField0xA4(Actor *actor, s32 value, f32 unused) {
    void *extraData = actor->extraData;
    *(s32 *) ((u8 *) extraData + 0xA4) = value;
}
