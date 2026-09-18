#include <dolphin/types.h>
#include "game/Actor.h"

/**
 * @note Address: 0x80099C44
 * @note Size: 0xC
 * @note Match: 100%
 *
 * Stores a s32 into the actor's own extra-data buffer at +0x28 - the
 * setter counterpart to the already-landed getter
 * MaybeGetActorExtraDataIntField0x28 (game/GetActorExtraDataIntField0x28.c).
 * Confirmed caller is OpForwardTwoValues26 (game/ForwardTwoValues26.c),
 * reached only through g_actorEventOpcodeTable.
 */
void MaybeSetActorExtraDataIntField0x28(void *actor, s32 value) {
    void *extraData = ((Actor *) actor)->extraData;
    *(s32 *) ((u8 *) extraData + 0x28) = value;
}
