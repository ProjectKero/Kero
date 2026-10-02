#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/HitComboTarget.h"
#include "game/CompareAndTriggerHeight.h"


/**
 * @note Address: 0x8006766C
 * @note Size: 0x3C
 * @note Match: 100.00% (fuzzy)
 *
 * A hit handler: if the target's height (pos.y) is below the mover's, runs
 * HitComboTarget with all three arguments and returns TRUE, else returns FALSE.
 */
s32 CompareAndTriggerHeight(Actor *target, Actor *mover, Vec *moverPos) {
    if (target->pos.y < mover->pos.y) {
        HitComboTarget(target, mover, moverPos);
        return 1;
    }
    return 0;
}
