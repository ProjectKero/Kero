#include <dolphin/types.h>

#include "game/TickApproachIntegratorWidget.h"
#include "game/ApproachValue.h"

/**
 * @note Address: 0x800699A8
 * @note Size: 0x48
 * @note Match: 100%
 *
 * A 4-float "approach" integrator: current@0, target@4, rate@8,
 * threshold@0xC. If `target-current` is still past the threshold in
 * either direction, nudges current toward target by rate and returns
 * TRUE; otherwise snaps current to target and returns FALSE. This
 * signature was already confirmed and used by
 * TickThrowResultApproachValues; this is the previously-
 * unclaimed definition itself.
 */
s32 TickApproachIntegratorWidget(ApproachValue *approach) {
    f32 delta = approach->target - approach->current;

    if (delta < approach->threshold && delta > -approach->threshold) {
        approach->current = approach->target;
        return 0;
    }

    approach->current += delta * approach->rate;
    return 1;
}
