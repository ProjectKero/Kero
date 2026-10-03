#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/SetActorPosFromExtraData.h"
#include "game/GetActorExtraDataFloatField0x2C.h"

/**
 * @note Address: 0x8007D2A0
 * @note Size: 0x54
 * @note Match: 100% (TRUE)
 *
 * Moves `dest` to a position built from `source`'s extra data: x from +0x34,
 * y from +0x40 plus `lift`, z from +0x3c. Nothing happens if either actor is
 * NULL. The position is built in a Vec and copied, as the stack shows.
 */
void SetActorPosFromExtraData(Actor *source, Actor *dest, f32 lift) {
    if (source != NULL && dest != NULL) {
        u8 *extraData = source->extraData;
        Vec pos;

        pos.x = *(f32 *) (extraData + 0x34);
        pos.y = *(f32 *) (extraData + 0x40) + lift;
        pos.z = *(f32 *) (extraData + 0x3c);
        dest->pos = pos;
    }
}

/**
 * @note Address: 0x8007D2F4
 * @note Size: 0xC
 * @note Match: 100% (fuzzy)
 *
 * Reads a f32 from the actor's own extra-data buffer at +0x2C. Reached
 * only through g_actorEventOpcodeTable via game/ActorEventHandlerCluster_8002D488.c.
 */
f32 GetActorExtraDataFloatField0x2C(Actor *actor) {
    void *extraData = actor->extraData;
    return *(f32 *) ((u8 *) extraData + 0x2C);
}
