#include <dolphin/types.h>
#include "game/SparkPool.h"
#include "game/fn_800505F4.h"
#include "game/fn_80140FF4.h"

extern const f32 lbl_8029D858; /* 0.0f */
extern const f32 lbl_8029D8F4; /* -1.0f */

/**
 * @note Address: 0x800505F4
 * @note Size: 0x194
 * @note Match: 100.00% (fuzzy)
 *
 * Steps every live particle of `pool` (age not negative) by `dt` seconds:
 * ages it (retiring it with age -1 once it reaches its lifetime), grows its
 * size, advances its color toward its end values (fn_80140FF4) and grows the
 * pool's bounds to hold the particle's box (x and z by the size, y by the
 * point alone). `liveCount` becomes how many were stepped. Returns 0.
 */
s32 fn_800505F4(void *task, f32 dt) {
    SparkPool *pool = (SparkPool *) task;
    f32 zero;
    SparkParticle *p;
    s32 i;
    CollisionNode *bounds = pool->bounds;

    zero = lbl_8029D858;
    p = pool->particles;
    pool->liveCount = 0;
    for (i = 0; i < pool->count; i++, p++) {
        f32 age;

        if (p->age < zero) {
            continue;
        }
        age = p->age + dt;
        p->age = age;
        if (age >= p->lifetime) {
            p->age = lbl_8029D8F4;
            continue;
        }
        p->size = p->growth * dt + p->size;
        fn_80140FF4(p->start.v, p->velocity.v, dt);
        if (bounds != NULL) {
            if (bounds->extentMin.x > p->pos.x - p->size) {
                bounds->extentMin.x = p->pos.x - p->size;
            }
            if (bounds->extentMin.y > p->pos.y) {
                bounds->extentMin.y = p->pos.y;
            }
            if (bounds->extentMin.z > p->pos.z - p->size) {
                bounds->extentMin.z = p->pos.z - p->size;
            }
            if (bounds->extentMax.x < p->pos.x + p->size) {
                bounds->extentMax.x = p->pos.x + p->size;
            }
            if (bounds->extentMax.y < p->pos.y) {
                bounds->extentMax.y = p->pos.y;
            }
            if (bounds->extentMax.z < p->pos.z + p->size) {
                bounds->extentMax.z = p->pos.z + p->size;
            }
        }
        pool->liveCount = pool->liveCount + 1;
    }
    return 0;
}
