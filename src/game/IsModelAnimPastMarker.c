#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/IsModelAnimPastMarker.h"
#include "game/ModelAnimMarkerTimes.h"
#include "game/RenderSlotExtraData.h"

/**
 * @note Address: 0x80010B8C
 * @note Size: 0xC8
 * @note Match: 100% (fuzzy)
 *
 * For animations 3 to 6 of the actor's render slot, whether its animation
 * time has reached the marker time (marker[0] to marker[3]) that its model
 * kind's row of g_modelAnimMarkerTimes gives; -1 for any other animation.
 */
s32 IsModelAnimPastMarker(Actor *actor) {
    RenderSlotExtraData *extra = (RenderSlotExtraData *) actor->extraData;
    ModelAnimMarkerTimes *times = &g_modelAnimMarkerTimes[extra->modelKind];

    switch (extra->animIndex) {
    case 3:
        return extra->animTime >= times->marker[0];
    case 4:
        return extra->animTime >= times->marker[1];
    case 5:
        return extra->animTime >= times->marker[2];
    case 6:
        return extra->animTime >= times->marker[3];
    default:
        return -1;
    }
}
