#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/MysterySpaceExtraData.h"
#include "game/SetActorPosFromExtraData.h"
#include "game/GetActorExtraDataFloatField0x2C.h"

/**
 * @note Address: 0x8007D2A0
 * @note Size: 0x54
 * @note Match: 100% (TRUE)
 *
 * Moves `dest` to a position built from the Mystery Space `source`'s extra
 * data: x and z from its home, y from groundY plus `lift`. Nothing happens if either actor is
 * NULL. The position is built in a Vec and copied, as the stack shows.
 */
void SetActorPosFromExtraData(Actor *source, Actor *dest, f32 lift) {
    if (source != NULL && dest != NULL) {
        MysterySpaceExtraData *extraData = source->extraData;
        Vec pos;

        pos.x = extraData->home.x;
        pos.y = extraData->groundY + lift;
        pos.z = extraData->home.z;
        dest->pos = pos;
    }
}

/**
 * @note Address: 0x8007D2F4
 * @note Size: 0xC
 * @note Match: 100% (fuzzy)
 *
 * Returns the Mystery Space actor's radius (MysterySpaceExtraData +0x2C). Reached
 * only through g_actorEventOpcodeTable via game/ActorEventHandlerCluster_8002D488.c.
 */
f32 GetActorExtraDataFloatField0x2C(Actor *actor) {
    MysterySpaceExtraData *extraData = actor->extraData;
    return extraData->radius;
}
