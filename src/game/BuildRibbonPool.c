#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/AllocTask.h"
#include "game/PsVec.h"
#include "game/RibbonPool.h"
#include "game/BuildRibbonPool.h"
#include "game/UpdateRibbonPool.h"

extern const f32 lbl_8029D270;

/**
 * @note Address: 0x8003CC90
 * @note Size: 0x214
 * @note Match: 85.6% (fuzzy)
 *
 * Builds the ribbon pool of `owner` at `index` (owner+0x68 + index*4) from
 * `params`: allocates its task (UpdateRibbonPool is the callback), links it to
 * `owner`, copies the values in (with two per-step values worked out from
 * the ranges at +0x48/+0x50 and +0x54/+0x5C), unpacks the six colors to
 * floats, clears two of the color slots and marks every particle unused.
 *
 * NonMatching: register numbering and scheduling - retail loads the color
 * scale pair once for all six unpacks where each UnpackColor4f loads it
 * itself.
 */
void BuildRibbonPool(Actor *owner, s32 index, void *params) {
    RibbonPoolParams *p = (RibbonPoolParams *) params;
    RibbonPool *pool;
    RibbonParticle *particle;
    s32 i;
    u32 packed0;
    u32 packed1;
    u32 packed2;
    u32 packed3;
    u32 packed4;
    u32 packed5;

    pool = AllocTask(p->taskCount, NULL, UpdateRibbonPool, 0, 0x80);
    if (pool != NULL) {
        ((RibbonPool **) ((u8 *) owner + 0x68))[index] = pool;
        pool->bounds = (Actor *) owner;
        pool->flags = 0;
        pool->emitRate = p->unk4;
        pool->life = p->unk8;
        pool->lifeSpread = p->unkC;
        pool->length = p->unk10;
        pool->lengthEnd = p->unk14;
        pool->lengthSpread = lbl_8029D270 * (pool->lengthEnd - pool->length);
        pool->width = p->unk18;
        pool->widthEnd = p->unk1C;
        pool->widthSpread = lbl_8029D270 * (pool->widthEnd - pool->width);
        pool->t = p->unk20;
        pool->tSpread = p->unk24;
        packed0 = p->colors[0];
        UnpackColor4f(pool->color[0], (u8 *) &packed0, lbl_8029BFFC);
        packed1 = p->colors[1];
        UnpackColor4f(pool->color[2], (u8 *) &packed1, lbl_8029BFFC);
        packed2 = p->colors[2];
        UnpackColor4f(pool->color[4], (u8 *) &packed2, lbl_8029BFFC);
        packed3 = p->colors[3];
        UnpackColor4f(pool->color[1], (u8 *) &packed3, lbl_8029BFFC);
        packed4 = p->colors[4];
        UnpackColor4f(pool->color[3], (u8 *) &packed4, lbl_8029BFFC);
        packed5 = p->colors[5];
        UnpackColor4f(pool->color[5], (u8 *) &packed5, lbl_8029BFFC);
        pool->color[2][0] = lbl_8029D210;
        pool->color[2][1] = lbl_8029D210;
        pool->color[2][2] = lbl_8029D210;
        pool->color[2][3] = lbl_8029D210;
        pool->color[3][0] = lbl_8029D210;
        pool->color[3][1] = lbl_8029D210;
        pool->color[3][2] = lbl_8029D210;
        pool->color[3][3] = lbl_8029D210;
        pool->vertexArray = p->unk40;
        pool->state = 5;
        particle = pool->particles;
        for (i = 0; i < pool->count; i++, particle++) {
            particle->age = lbl_8029D218;
        }
    }
}
