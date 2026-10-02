#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AlignedVec4.h"
#include "game/AllocTask.h"
#include "game/BuildNoisePool.h"
#include "game/FloatSplitUtil.h"
#include "game/NoisePool.h"
#include "game/PsVec.h"
#include "game/SharedConstants.h"
#include "game/SinCosPoly.h"

/**
 * @note Address: 0x8003D7C4
 * @note Size: 0x488
 *
 * Builds the noise pool of `owner` at `index` (owner+0x68 + index*4) from
 * `params`: allocates its task (StepNoisePool is the callback), links it to
 * `owner`, copies the values in and puts one particle on each of `count`
 * evenly spaced points of a ring of `radius` on the ground. Each particle's
 * two colors are the pool's own, or, per the color mode, the hue-shifting
 * versions of them: the hue of the first (mode 1), the second (mode 2) or
 * both (mode 3) steps a count-th of the way round the color wheel from one
 * particle to the next.
 */
void BuildNoisePool(Actor *owner, s32 index, void *params) {
    NoisePoolParams *p = (NoisePoolParams *) params;
    NoisePool *pool;
    NoiseParticle *particle;
    AlignedVec4 rgbA;
    AlignedVec4 rgbB;
    AlignedVec4 hsvA;
    AlignedVec4 hsvB;
    f32 sinA;
    f32 cosA;
    f32 angle;
    f32 hueStep;
    f32 angleStep;
    f32 radius;
    s32 i;

    pool = AllocTask(p->count, NULL, StepNoisePool, 0, 0x18);
    if (pool != NULL) {
        ((NoisePool **) ((u8 *) owner + 0x68))[index] = pool;
        pool->owner = owner;
        pool->vertexArray = p->vertexArray;
        pool->flags |= 0x180;
        pool->active = p->count;
        pool->time = lbl_8029D210;
        pool->spin = lbl_8029D210;
        pool->spinRate = lbl_8029D21C * p->spinSpeed / lbl_8029D220;
        pool->base = p->base;
        pool->scale = p->scale;
        pool->mode = p->mode;
        pool->color = p->colorA;
        pool->colorB = p->colorB;
        rgbA.v[0] = (f32) ((u8 *) &pool->color)[0] / lbl_8029D224;
        rgbA.v[1] = (f32) ((u8 *) &pool->color)[1] / lbl_8029D224;
        rgbA.v[2] = (f32) ((u8 *) &pool->color)[2] / lbl_8029D224;
        rgbA.v[3] = (f32) ((u8 *) &pool->color)[3] / lbl_8029D224;
        rgbB.v[0] = (f32) ((u8 *) &pool->colorB)[0] / lbl_8029D224;
        rgbB.v[1] = (f32) ((u8 *) &pool->colorB)[1] / lbl_8029D224;
        rgbB.v[2] = (f32) ((u8 *) &pool->colorB)[2] / lbl_8029D224;
        rgbB.v[3] = (f32) ((u8 *) &pool->colorB)[3] / lbl_8029D224;
        RgbToHsv(hsvA.v, rgbA.v);
        RgbToHsv(hsvB.v, rgbB.v);
        particle = pool->particles;
        angle = lbl_8029D210;
        pool->hsv[0] = hsvA.v[0];
        pool->hsv[1] = hsvA.v[1];
        pool->hsv[2] = hsvA.v[2];
        pool->hsv[3] = hsvA.v[3];
        radius = p->radius;
        hueStep = lbl_8029D228 / (f32) p->count;
        angleStep = lbl_8029D22C / (f32) p->count;
        for (i = 0; i < p->count; i++, particle++) {
            SinCosPoly(&sinA, &cosA, angle);
            particle->pos.x = radius * cosA;
            particle->pos.y = lbl_8029D210;
            particle->pos.z = radius * sinA;
            switch (p->mode) {
            case 0:
            default:
                particle->colorA = pool->color;
                particle->colorB = pool->colorB;
                break;
            case 1: {
                u8 packed[4];

                HsvToRgb(rgbA.v, hsvA.v);
                QuantizeColor4f(packed, rgbA.v);
                particle->colorA = *(u32 *) packed;
                particle->colorB = pool->colorB;
                break;
            }
            case 2: {
                u8 packed[4];

                HsvToRgb(rgbB.v, hsvB.v);
                particle->colorA = pool->color;
                QuantizeColor4f(packed, rgbB.v);
                particle->colorB = *(u32 *) packed;
                break;
            }
            case 3: {
                u8 packedA[4];
                u8 packedB[4];

                HsvToRgb(rgbA.v, hsvA.v);
                QuantizeColor4f(packedA, rgbA.v);
                particle->colorA = *(u32 *) packedA;
                HsvToRgb(rgbB.v, hsvB.v);
                QuantizeColor4f(packedB, rgbB.v);
                particle->colorB = *(u32 *) packedB;
                break;
            }
            }
            hsvA.v[0] = hsvA.v[0] + hueStep;
            if (hsvA.v[0] >= lbl_8029D228) {
                hsvA.v[0] = hsvA.v[0] - lbl_8029D228;
            }
            hsvB.v[0] = hsvB.v[0] + hueStep;
            if (hsvB.v[0] >= lbl_8029D228) {
                hsvB.v[0] = hsvB.v[0] - lbl_8029D228;
            }
            particle->height = pool->base;
            angle = angle + angleStep;
        }
        pool->state = 4;
    }
}
