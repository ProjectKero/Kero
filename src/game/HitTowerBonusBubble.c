#include <dolphin/types.h>

#include "game/Actor.h"
#include "game/BillboardNumberActor.h"
#include "game/HitTowerBonusBubble.h"
#include "dolphin/mtx.h"


/**
 * @note Address: 0x8006766C
 * @note Size: 0x3C
 * @note Match: 100%
 *
 * A hit handler: if the target's height (pos.y) is below the mover's, runs
 * HitBonusBubble with all three arguments and returns TRUE, else returns FALSE.
 */
s32 HitTowerBonusBubble(Actor *target, Actor *mover, Vec *moverPos) {
    if (target->pos.y < mover->pos.y) {
        HitBonusBubble(target, mover, moverPos);
        return 1;
    }
    return 0;
}
