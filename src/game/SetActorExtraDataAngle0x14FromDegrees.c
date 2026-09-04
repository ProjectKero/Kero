#include <dolphin/types.h>
#include "game/SetActorExtraDataAngle0x14FromDegrees.h"

/**
 * @note Address: 0x80032B20
 * @note Size: 0x30
 *
 * Converts `degrees` to radians (`degrees * pi / 180`, using the two
 * separate pooled float constants rather than a pre-multiplied
 * `0.017453292f` - same raw computation shape as the many
 * SetActorSubStateAnglesAt0xNN.c siblings, just without a pre-folded
 * constant), clears the actor's own extra-data +0x10 (u16) and +0x12
 * (u8) fields, and stores the radians result at +0x14. True 100%
 * except 2 accepted anonymous-vs-named pooled-float-constant
 * relocation gaps (pi and 180.0f, same class as game/Mtx33ToMtx44.c).
 * Real field names/meaning beyond the offsets unconfirmed.
 */
void MaybeSetActorExtraDataAngle0x14FromDegrees(void *actor, f32 degrees) {
    f32 radians = degrees * 3.1415927f / 180.0f;
    void *extraData = *(void **) ((u8 *) actor + 0x74);

    *(u16 *) ((u8 *) extraData + 0x10) = 0;
    extraData = *(void **) ((u8 *) actor + 0x74);
    *((u8 *) extraData + 0x12) = 0;
    extraData = *(void **) ((u8 *) actor + 0x74);
    *(f32 *) ((u8 *) extraData + 0x14) = radians;
}
