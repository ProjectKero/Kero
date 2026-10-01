#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/AlignedVec4.h"
#include "game/FloatSplitUtil.h"
#include "game/SinPoly.h"
#include "game/WavePool.h"
#include "game/fn_8003C208.h"
#include "game/PsVec.h"
#include "perlin/noise.h"

extern const f32 lbl_8029D21C;
extern const f32 lbl_8029D228; /* 1.0f */
extern const f32 lbl_8029D22C;
extern const f32 lbl_8029D238;
extern const f32 lbl_8029D23C;

/**
 * @note Address: 0x8003C208
 * @note Size: 0x298
 * @note Match: 96.04% (fuzzy)
 *
 * Steps a wave pool by `dt`: while it is active, advances its noise time and
 * sets each particle's height from the noise at its position on top of a
 * base that eases from `base` to `peak` over `duration` seconds, growing the
 * owner's extents to hold the particle. Then advances the spin, wrapping it
 * between two limits, and in mode 4 cycles the hue and stores the color
 * packed into the pool. Returns 0.
 *
 * NonMatching: register numbering and the order of a few float loads.
 */
s32 fn_8003C208(WavePool *pool, f32 dt) {
    NoiseParticle *particle;
    Actor *owner = pool->owner;
    s32 i;
    Vec world;
    f32 top;
    f32 ratio;
    f32 shape;
    AlignedVec4 rgba;
    u32 packed;
    f32 spin;

    if (pool->active > 0) {
        particle = pool->particles;
        i = 0;
        pool->time = pool->time + dt;
        for (; i < pool->count; i++, particle++) {
            ratio = pool->time / pool->duration;
            if (ratio > lbl_8029D228) {
                ratio = lbl_8029D228;
            }
            shape = SinPoly(lbl_8029D21C * ratio * lbl_8029D238) * (pool->peak - pool->base) + pool->base;
            particle->height = pool->amplitude * noise3(particle->pos.x, pool->time, particle->pos.z) + shape;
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
    if ((pool->mode & 7) == 4) {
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
