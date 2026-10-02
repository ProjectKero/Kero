#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/AllocTask.h"
#include "game/PsVec.h"
#include "game/TrailPool.h"
#include "game/StepTrailPool.h"
#include "game/BuildWavePool.h"
#include "game/UpdateTrailPoolEmitter.h"
#include "game/BuildRibbonPool.h"
#include "game/BuildNoisePool.h"

extern const f32 lbl_8029D214;

/**
 * @note Address: 0x8003B620
 * @note Size: 0x1CC
 * @note Match: 94.03% (fuzzy)
 *
 * Operates on the trail pool `owner`'s table holds at `index` (owner+0x68):
 * mode 0 runs BuildNoisePool, 2 BuildRibbonPool and 4 BuildWavePool on it with
 * `params`; mode 3 builds it. Building allocates a task for the pool
 * (UpdateTrailPoolEmitter is its callback), links it to `owner`, copies `params` in
 * (with three packed colors unpacked to floats and the per-step value at
 * +0x6C worked out from +0x68/+0x70) and marks every particle unused. Other
 * modes do nothing.
 *
 * NonMatching: register numbering and instruction scheduling, and retail loads
 * the color scale pair once for all three unpacks where each UnpackColor4f
 * loads it itself.
 */
void StepTrailPool(Actor *owner, s32 index, s32 mode, void *params) {
    TrailPoolParams *p = (TrailPoolParams *) params;
    TrailPool *pool;
    TrailParticle *particle;
    s32 i;
    u32 packedC;
    u32 packedB;
    u32 packedA;

    switch (mode) {
    case 0:
        BuildNoisePool(owner, index, params);
        break;
    case 4:
        BuildWavePool(owner, index, params);
        break;
    case 2:
        BuildRibbonPool(owner, index, params);
        break;
    case 3:
        pool = AllocTask(p->taskCount, NULL, UpdateTrailPoolEmitter, 0, 0x50);
        if (pool != NULL) {
            ((TrailPool **) ((u8 *) owner + 0x68))[index] = pool;
            pool->bounds = (Actor *) owner;
            pool->flags = 0;
            pool->emitRate = p->unk4;
            pool->life = p->unk8;
            pool->lifeSpread = p->unkC;
            pool->tRate = p->unk10;
            pool->tRateSpread = p->unk14;
            pool->coneAngle = p->unk18;
            pool->tStart = p->unk1C;
            pool->tSpread = p->unk20;
            pool->size = p->unk24;
            pool->sizeEnd = p->unk28;
            pool->sizeSpread = lbl_8029D214 * (pool->sizeEnd - pool->size);
            packedA = p->colorA;
            UnpackColor4f(pool->colorStart, (u8 *) &packedA, lbl_8029BFFC);
            packedB = p->colorB;
            UnpackColor4f(pool->colorEnd, (u8 *) &packedB, lbl_8029BFFC);
            packedC = p->colorC;
            UnpackColor4f(pool->colorSpread, (u8 *) &packedC, lbl_8029BFFC);
            pool->vertexArray = p->unk38;
            pool->state = 6;
            particle = pool->particles;
            for (i = 0; i < pool->count; i++, particle++) {
                particle->age = lbl_8029D218;
            }
        }
        break;
    }
}
