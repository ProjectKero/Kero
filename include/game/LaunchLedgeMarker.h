#ifndef _GAME_LAUNCHLEDGEMARKER
#define _GAME_LAUNCHLEDGEMARKER

#include <dolphin/types.h>
#include "game/CalcProjectileRange.h"
#include "game/MTRandomFloat.h"
#include "game/SharedConstants.h"
#include "game/TryCollectMotionSweep.h"
#include "game/FireActorMovementEvent.h"

/* Launches the actor's trail marker along obj's direction (+0xF8) from the
 * actor's position, its speed from a random factor in [base, base + spread)
 * and its lifetime `range`; returns whether the marker was accepted and the
 * event fired. */
static inline s32 LaunchLedgeMarker(void *actor, u8 *obj, f32 range, f32 spread, f32 base) {
    MotionSweep *marker;
    f32 angle = MTRandomFloat();

    marker = *(MotionSweep **) (obj + 0x110);
    marker->angle = range;
    marker->speed = CalcProjectileSpeed((spread * angle) + base, range, *(f32 *) (obj + 0x18));
    marker->anchor = *(Vec *) (obj + 0xF8);
    marker->origin = *(Vec *) ((u8 *) actor + 0x38);
    marker->sideAccel = lbl_8029CAD4;

    if (TryCollectMotionSweep(marker)) {
        FireActorMovementEvent(actor, 0xA);
        return 1;
    }
    return 0;
}

#endif
