#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/Actor.h"
#include "game/IndexedElementArray.h"
#include "game/MTRandom.h"
#include "game/MotionSweep.h"
#include "game/StartWalkerSweep.h"
#include "game/CollectSweepHits.h"
#include "game/SimulateProjectileLanding.h"


/**
 * @note Address: 0x8002226C
 * @note Size: 0xFC
 * @note Match: 100% (fuzzy)
 *
 * Starts a sweep for `actor` with the record `sweep` (kept at
 * extraData+0x110): clears extraData+0x44, sets +0x45 to a random bit, keeps
 * the actor's position at +0xEC and the sweep's direction (`anchor`) at
 * +0xF8, scales the sweep's speed by the float at +8 of `power`, creates the
 * path array on first use, has SimulateProjectileLanding and CollectSweepHits collect the
 * contacts, clears +0x7E, and finally scales the speed by 0.1. Real struct
 * names past the offsets used here are unconfirmed - kept as raw offset
 * casts like game/ResetWalkerForLaunch.c.
 */
void StartWalkerSweep(Actor *actor, MotionSweep *sweep, void *power) {
    u8 *extra = (u8 *) actor->extraData;

    extra[0x44] = 0;
    extra[0x45] = (u8) (MTRandomSmall() & 1);
    *(MotionSweep **) (extra + 0x110) = sweep;
    *(Vec *) (extra + 0xEC) = actor->pos;
    *(Vec *) (extra + 0xF8) = sweep->anchor;
    sweep->speed = sweep->speed * *(f32 *) ((u8 *) power + 8);
    if (sweep->path == NULL) {
        sweep->path = CreateIndexedElementArray(0xC, 0x100, 0x40);
    }
    if (SimulateProjectileLanding(sweep, &sweep->landing, 1) != 0) {
        CollectSweepHits(sweep);
    }
    sweep->unk7E = 0;
    sweep->speed = sweep->speed * lbl_8029CB40;
}
