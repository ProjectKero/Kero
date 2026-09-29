#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/PsVec.h"
#include "game/TrailPool.h"
#include "game/fn_80140FF4.h"

extern const f32 lbl_8029D210; /* 0.0f */
extern const f32 lbl_8029D218; /* -1.0f */

/**
 * @note Address: 0x8003CAE0
 * @note Size: 0x1B0
 * @note Match: 100% (fuzzy)
 *
 * Steps every particle of `pool` whose age is not negative by `dt` seconds:
 * ages it (retiring it once it reaches its lifetime), advances its `t`
 * (retiring it when that reaches 0) and its first channel, steps its color
 * (fn_80140FF4), places it at origin + velocity * t and grows the pool's
 * bounds to include that point. Returns how many were stepped.
 */
s32 fn_8003CAE0(TrailPool *pool, f32 dt) {
    f32 zero;
    TrailParticle *p;
    s32 i;
    s32 live;
    CollisionNode *bounds = pool->bounds;
    Vec pos;
    f32 age;
    f32 t;

    p = pool->particles;
    zero = lbl_8029D210;
    i = 0;
    live = 0;
    for (; i < pool->count; i++, p++) {
        if (p->age < zero) {
            continue;
        }
        age = p->age + dt;
        p->age = age;
        if (age >= p->lifetime) {
            p->age = lbl_8029D218;
            continue;
        }
        p->t = p->t + p->tRate;
        if (p->t <= zero) {
            p->age = lbl_8029D218;
            continue;
        }
        p->unk8 = p->unk8 + p->unkC;
        fn_80140FF4(p->color, p->colorStep, dt);
        if (bounds != NULL) {
            t = p->t;
            ScaleAddVec(&pos, &p->velocity, t, &p->origin);
            if (bounds->extentMin.x > pos.x) {
                bounds->extentMin.x = pos.x;
            }
            if (bounds->extentMin.y > pos.y) {
                bounds->extentMin.y = pos.y;
            }
            if (bounds->extentMin.z > pos.z) {
                bounds->extentMin.z = pos.z;
            }
            if (bounds->extentMax.x < pos.x) {
                bounds->extentMax.x = pos.x;
            }
            if (bounds->extentMax.y < pos.y) {
                bounds->extentMax.y = pos.y;
            }
            if (bounds->extentMax.z < pos.z) {
                bounds->extentMax.z = pos.z;
            }
        }
        live++;
    }
    return live;
}
