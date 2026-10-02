#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/Actor.h"
#include "game/AddPlayerSlotFloatDelta.h"
#include "game/GameState.h"
#include "game/IndexedElementArray.h"
#include "game/MTRandom.h"
#include "game/MotionSweep.h"
#include "game/ResetWalkerForLaunch.h"
#include "game/FireActorMovementEvent.h"
#include "game/CollectSweepHits.h"
#include "game/SimulateProjectileLanding.h"


/**
 * @note Address: 0x80022108
 * @note Size: 0x164
 * @note Match: 100% (fuzzy)
 *
 * Resets the walker state at `actor->extraData` for a new launch: clears
 * +0x44, sets +0x45 to the byte at +0x25 of the record at +0x118 plus a
 * random bit, keeps the actor's position at +0xEC and the sub-record's
 * position (+0x24) at +0xF8, then puts the actor's position in the
 * sub-record at +0x110 (+0x18), stores `arg2`/`arg3` in its +0x0/+0xC,
 * clears +0x8C, creates its element array (+0x78) on first use, has it
 * reset by SimulateProjectileLanding (and CollectSweepHits when that succeeds), clears +0x7E,
 * fires event 10 (9 when `flag` is set) on the actor, cancels pending level
 * event 9 and clears bit 0 of g_levelData's flags word (+0x4). Every caller
 * passes 0 for `flag`. Real struct names past the offsets used here are
 * unconfirmed - kept as raw offset casts like game/FireActorMovementEvent.c.
 */
void ResetWalkerForLaunch(Actor *actor, s32 flag, f32 arg2, f32 arg3) {
    u8 *extra = (u8 *) actor->extraData;
    MotionSweep *sweep = *(MotionSweep **) (extra + 0x110);

    extra[0x44] = 0;
    extra[0x45] = (u8) (*(u8 *) (*(u8 **) (extra + 0x118) + 0x25) + (MTRandomSmall() & 1));
    *(Vec *) (extra + 0xEC) = actor->pos;
    *(Vec *) (extra + 0xF8) = sweep->anchor;
    sweep->origin = actor->pos;
    sweep->speed = arg2;
    sweep->angle = arg3;
    sweep->sideAccel = lbl_8029CAD4;
    if (sweep->path == NULL) {
        sweep->path = CreateIndexedElementArray(0xC, 0x100, 0x40);
    }
    if (SimulateProjectileLanding(sweep, &sweep->landing, 0) != 0) {
        CollectSweepHits(sweep);
    }
    sweep->unk7E = 0;
    FireActorMovementEvent(actor, ((-flag | flag) >> 31) + 10);
    CancelPendingLevelEventId(9);
    g_levelData->flags &= ~1;
}
