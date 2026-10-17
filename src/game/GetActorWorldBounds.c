#include <dolphin/types.h>

#include "game/GetActorWorldBounds.h"
#include "dolphin/mtx.h"
#include "game/Actor.h"

/**
 * @note Address: 0x800B7C14
 * @note Size: 0x7C
 * @note Match: 100%
 *
 * The world-space box of `actor`: its local extents moved to its position
 * and grown by `margin` on every side, as box[0] (min) and box[1] (max).
 */
void GetActorWorldBounds(Actor *actor, Vec *box, f32 margin) {
    box[0].x = (actor->pos.x + actor->extentMin.x) - margin;
    box[0].y = (actor->pos.y + actor->extentMin.y) - margin;
    box[0].z = (actor->pos.z + actor->extentMin.z) - margin;
    box[1].x = margin + (actor->pos.x + actor->extentMax.x);
    box[1].y = margin + (actor->pos.y + actor->extentMax.y);
    box[1].z = margin + (actor->pos.z + actor->extentMax.z);
}
