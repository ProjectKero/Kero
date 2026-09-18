#include <dolphin/types.h>
#include "game/SetActorExtraDataAngle0x14FromDegrees.h"
#include "game/Actor.h"

extern const f32 lbl_8029D07C; /* real .sdata2 constant, pi */
extern const f32 lbl_8029D080; /* real .sdata2 constant, 180.0f */

/**
 * @note Address: 0x80032B20
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Converts `degrees` to radians (`degrees * pi / 180`, using the two
 * separate pooled float constants rather than a pre-multiplied
 * `0.017453292f` - same raw computation shape as the many
 * SetActorSubStateAnglesAt0xNN.c siblings, just without a pre-folded
 * constant), clears the actor's own extra-data +0x10 (u16) and +0x12
 * (u8) fields, and stores the radians result at +0x14. Real field
 * names/meaning beyond the offsets unconfirmed.
 */
void MaybeSetActorExtraDataAngle0x14FromDegrees(Actor *actor, f32 degrees) {
    f32 radians = lbl_8029D07C * degrees / lbl_8029D080;
    void *extraData = actor->extraData;

    *(u16 *) ((u8 *) extraData + 0x10) = 0;
    extraData = actor->extraData;
    *((u8 *) extraData + 0x12) = 0;
    extraData = actor->extraData;
    *(f32 *) ((u8 *) extraData + 0x14) = radians;
}
