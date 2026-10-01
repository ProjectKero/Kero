#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/GameState.h"
#include "game/IntegrateClampedValue.h"
#include "game/MTRandom.h"
#include "game/MTRandomFloat.h"
#include "game/PsVec.h"
#include "game/SparkPool.h"
#include "game/fn_80050470.h"

extern const f32 lbl_8029D8E4;
extern const f32 lbl_8029D8E8;
extern const f32 lbl_8029D8EC;

/**
 * @note Address: 0x80050470
 * @note Size: 0x184
 * @note Match: 99.74% (fuzzy)
 *
 * Spawns a spark at the position `v` points to: finds the first free slot of
 * the level's particle pool (age below the starting age), starts it there,
 * gives it a random value, two values integrated from the pool's ranges and
 * a velocity that carries its start values to the pool's end values, and two
 * random small fields (+0x40, +0x42). Returns whether a slot was free.
 *
 * NonMatching: a swapped register pair in the age test.
 */
BOOL fn_80050470(f32 *v) {
    SparkSystem *system = *(SparkSystem **) ((u8 *) g_levelData + 0x2A0);
    SparkPool *pool;
    SparkParticle *p;
    f32 rate;
    s32 i;

    if (system != NULL) {
        pool = system->pool;
        p = pool->particles;
        for (i = pool->count; i > 0; i--, p++) {
            if (p->age >= lbl_8029D858) {
                continue;
            }
            p->age = lbl_8029D858;
            p->pos = *(Vec *) v;
            p->unk10 = lbl_8029D88C * (lbl_8029D890 * MTRandomFloat());
            p->lifetime = IntegrateClampedValue(pool->range0Start, pool->range0End, lbl_8029D8D4, lbl_8029D8E4);
            rate = lbl_8029D87C / p->lifetime;
            p->size = IntegrateClampedValue(pool->range1Start, pool->range1End, lbl_8029D8E8, lbl_8029D8EC);
            p->growth = rate * (pool->unk48 - p->size);
            p->start = pool->start;
            SubScaleFloat4(p->velocity.v, pool->end.v, p->start.v, rate);
            p->unk42 = (MTRandomSmall() & 1) ? 1 : 5;
            p->unk40 = -(MTRandomSmall() & 1) + 0xE;
            return TRUE;
        }
    }
    return FALSE;
}
