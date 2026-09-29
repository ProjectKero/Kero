#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/AlignedVec4.h"
#include "game/FloatSplitUtil.h"
#include "game/NoisePool.h"
#include "game/PsVec.h"
#include "perlin/noise.h"

extern const f32 lbl_8029D228;
extern const f32 lbl_8029D22C;
extern const f32 lbl_8029D238;
extern const f32 lbl_8029D23C;

/**
 * @note Address: 0x8003E1BC
 * @note Size: 0x218
 * @note Match: 97.1% (fuzzy)
 *
 * Steps a noise pool by `dt`: while it is active, advances its noise time
 * and sets each particle's height from the noise at its position, growing
 * the owner's extents to hold the particle (its height added to the top).
 * Then advances the spin, wrapping it between two limits, and in mode 4
 * cycles the hue (its value wraps at lbl_8029D228) and stores the color
 * packed into the pool. Returns 0.
 *
 * NonMatching: register numbering and the order of a few float loads.
 */
s32 fn_8003E1BC(NoisePool *pool, f32 dt) {
    NoiseParticle *particle;
    Actor *owner = pool->owner;
    s32 i;
    Vec world;
    f32 top;
    AlignedVec4 rgba;
    u32 packed;
    f32 spin;

    if (pool->active > 0) {
        particle = pool->particles;
        i = 0;
        pool->time = pool->time + dt;
        for (; i < pool->count; i++, particle++) {
            particle->height = pool->scale * noise3(particle->pos.x, pool->time, particle->pos.z) + pool->base;
            if (owner != NULL) {
                AddVec(&world, &owner->pos, &particle->pos);
                if (owner->vecA.x > world.x) {
                    owner->vecA.x = world.x;
                }
                if (owner->vecA.y > world.y) {
                    owner->vecA.y = world.y;
                }
                if (owner->vecA.z > world.z) {
                    owner->vecA.z = world.z;
                }
                if (owner->vecB.x < world.x) {
                    owner->vecB.x = world.x;
                }
                top = world.y + particle->height;
                if (owner->vecB.y < top) {
                    owner->vecB.y = top;
                }
                if (owner->vecB.z < world.z) {
                    owner->vecB.z = world.z;
                }
            }
        }
    }
    pool->spin = pool->spin + pool->spinRate;
    spin = pool->spin;
    if (spin > lbl_8029D22C) {
        pool->spin = spin - lbl_8029D22C;
    } else if (spin < lbl_8029D23C) {
        pool->spin = spin + lbl_8029D22C;
    }
    if (pool->mode == 4) {
        pool->hsv[0] = dt * lbl_8029D238 + pool->hsv[0];
        if (pool->hsv[0] >= lbl_8029D228) {
            pool->hsv[0] = pool->hsv[0] - lbl_8029D228;
        }
        HsvToRgb(rgba.v, pool->hsv);
        QuantizeColor4f((u8 *) &packed, rgba.v);
        pool->color = packed;
    }
    return 0;
}
