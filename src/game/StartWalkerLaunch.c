#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/Actor.h"
#include "game/MTRandom.h"
#include "game/MotionSweep.h"
#include "game/NormalizeVec3Into.h"
#include "game/StartWalkerLaunch.h"
#include "game/FireActorMovementEvent.h"
#include "game/CollectSweepHits.h"
#include "game/SimulateProjectileLanding.h"


/**
 * @note Address: 0x80021A18
 * @note Size: 0x118
 * @note Match: 97.29% (fuzzy)
 *
 * Sets up the walker sweep record at extraData+0x110 for a launch along
 * `dir`: clears its angle and +0x8C, stores the normalised direction in
 * `anchor` (and at extraData+0xF8), the actor's position in `origin` (and at
 * extraData+0xEC) and `speed`, clears extraData+0x44 and sets +0x45 to the
 * byte at +0x25 of the record at +0x118 plus a random bit less one. When
 * SimulateProjectileLanding accepts the sweep it collects the contacts, clears +0x7E,
 * fires event 13 on the actor and returns 1; otherwise returns 0. Real
 * struct names past the offsets used here are unconfirmed - kept as raw
 * offset casts like game/ResetWalkerForLaunch.c.
 *
 * NonMatching: register numbering only (retail keeps the sweep in r31, the
 * actor in r30 and the extra data in r29; here they come out in the reverse
 * order).
 */
s32 StartWalkerLaunch(Actor *actor, Vec *dir, f32 speed, f32 angle) {
    u8 *extra = (u8 *) actor->extraData;
    MotionSweep *sweep = *(MotionSweep **) (extra + 0x110);
    s32 bias;


    sweep->angle = lbl_8029CAD4;
    sweep->sideAccel = lbl_8029CAD4;
    NormalizeVec3Into(&sweep->anchor, dir);
    sweep->origin = actor->pos;
    sweep->speed = speed;
    *(Vec *) (extra + 0xF8) = sweep->anchor;
    extra[0x44] = 0;
    bias = (MTRandomSmall() & 1) - 1;
    extra[0x45] = (u8) (*(u8 *) (*(u8 **) (extra + 0x118) + 0x25) + bias);
    *(Vec *) (extra + 0xEC) = actor->pos;
    if (SimulateProjectileLanding(sweep, &sweep->landing, 1) != 0) {
        CollectSweepHits(sweep);
        sweep->unk7E = 0;
        FireActorMovementEvent(actor, 13);
        return 1;
    }
    return 0;
}
