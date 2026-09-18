#include <dolphin/types.h>
#include "game/TickApproachIntegratorWidget.h"

/**
 * @note Address: 0x800699A8
 * @note Size: 0x48
 * @note Match: 100% (fuzzy)
 *
 * A 4-float "approach" integrator: current@0, target@4, rate@8,
 * threshold@0xC. If `target-current` is still past the threshold in
 * either direction, nudges current toward target by rate and returns
 * TRUE; otherwise snaps current to target and returns FALSE. This
 * signature was already confirmed and used by
 * game/TickChannelApproachValues.c; this is the previously-
 * unclaimed definition itself.
 */
s32 TickApproachIntegratorWidget(f32 *approach) {
    f32 delta = approach[1] - approach[0];

    if (delta < approach[3] && delta > -approach[3]) {
        approach[0] = approach[1];
        return 0;
    }

    approach[0] += delta * approach[2];
    return 1;
}
