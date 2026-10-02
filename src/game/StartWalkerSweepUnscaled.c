#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/IndexedElementArray.h"
#include "game/MTRandom.h"
#include "game/MotionSweep.h"
#include "game/StartWalkerSweepUnscaled.h"
#include "game/CollectSweepHits.h"
#include "game/SimulateProjectileLanding.h"

/**
 * @note Address: 0x80022368
 * @note Size: 0xF8
 * @note Match: 100% (fuzzy)
 *
 * StartWalkerSweep without the final speed scaling, and with +0x45 set to the
 * byte at +0x25 of the record at extraData+0x118 plus a random bit.
 */
void StartWalkerSweepUnscaled(Actor *actor, MotionSweep *sweep, void *power) {
    u8 *extra = (u8 *) actor->extraData;

    extra[0x44] = 0;
    extra[0x45] = (u8) (*(u8 *) (*(u8 **) (extra + 0x118) + 0x25) + (MTRandomSmall() & 1));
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
}
