#include <dolphin/types.h>
#include "game/Actor.h"

/**
 * @note Address: 0x80099C44
 * @note Size: 0xC
 * @note Match: 100% (fuzzy)
 *
 * Stores a s32 into the actor's own extra-data buffer at +0x28 - the
 * setter counterpart to the already-landed getter
 * GetActorExtraDataIntField0x28 (game/GetActorExtraDataIntField0x28.c).
 * Confirmed caller is OpSetActorExtraDataIntField0x28 (game/ForwardTwoValues26.c),
 * reached only through g_actorEventOpcodeTable.
 */
void SetActorExtraDataIntField0x28(Actor *actor, s32 value) {
    void *extraData = actor->extraData;
    *(s32 *) ((u8 *) extraData + 0x28) = value;
}
