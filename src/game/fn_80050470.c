#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/IntegrateClampedValue.h"
#include "game/MTRandom.h"
#include "game/MTRandomFloat.h"
#include "game/SparkPool.h"
#include "game/fn_80050470.h"

extern const f32 lbl_8029D858; /* the age a spawned particle starts at */
extern const f32 lbl_8029D87C;
extern const f32 lbl_8029D88C;
extern const f32 lbl_8029D890;
extern const f32 lbl_8029D8D4;
extern const f32 lbl_8029D8E4;
extern const f32 lbl_8029D8E8;
extern const f32 lbl_8029D8EC;

/**
 * @note Address: 0x80050470
 * @note Size: 0x184
 * @note Match: 83.25% (fuzzy)
 *
 * Spawns a spark at the position `v` points to: finds the first free slot of
 * the level's particle pool (age below the starting age), starts it there,
 * gives it a random value, two values integrated from the pool's ranges and
 * a velocity that carries its start values to the pool's end values, and two
 * random small fields (+0x40, +0x42). Returns whether a slot was free.
 *
 * NonMatching: retail computes the velocity with paired-single subtracts and
 * scales (two pairs at once); PsVec.h has no pair subtract or pair store, so
 * this is scalar C, plus a swapped register pair in the age test.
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
            p->velocity.v[0] = (pool->end.v[0] - p->start.v[0]) * rate;
            p->velocity.v[1] = (pool->end.v[1] - p->start.v[1]) * rate;
            p->velocity.v[2] = (pool->end.v[2] - p->start.v[2]) * rate;
            p->velocity.v[3] = (pool->end.v[3] - p->start.v[3]) * rate;
            p->unk42 = (MTRandomSmall() & 1) ? 1 : 5;
            p->unk40 = -(MTRandomSmall() & 1) + 0xE;
            return TRUE;
        }
    }
    return FALSE;
}
