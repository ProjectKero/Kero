#include <dolphin/types.h>
#include "game/AllocTask.h"
#include "game/PsVec.h"
#include "game/TrailPool.h"
#include "game/fn_8003B620.h"
#include "game/fn_8003B7EC.h"
#include "game/fn_8003C7E0.h"
#include "game/fn_8003CC90.h"
#include "game/fn_8003D7C4.h"

extern const f32 lbl_8029D214;
extern const f32 lbl_8029D218; /* -1.0f: a particle that is not in use */

/**
 * @note Address: 0x8003B620
 * @note Size: 0x1CC
 * @note Match: 94.03% (fuzzy)
 *
 * Operates on the trail pool `owner`'s table holds at `index` (owner+0x68):
 * mode 0 runs fn_8003D7C4, 2 fn_8003CC90 and 4 fn_8003B7EC on it with
 * `params`; mode 3 builds it. Building allocates a task for the pool
 * (fn_8003C7E0 is its callback), links it to `owner`, copies `params` in
 * (with three packed colors unpacked to floats and the per-step value at
 * +0x6C worked out from +0x68/+0x70) and marks every particle unused. Other
 * modes do nothing.
 *
 * NonMatching: register numbering and instruction scheduling, and retail loads
 * the color scale pair once for all three unpacks where each UnpackColor4f
 * loads it itself.
 */
void fn_8003B620(Actor *owner, s32 index, s32 mode, void *params) {
    TrailPoolParams *p = (TrailPoolParams *) params;
    TrailPool *pool;
    TrailParticle *particle;
    s32 i;
    u32 packedC;
    u32 packedB;
    u32 packedA;

    switch (mode) {
    case 0:
        fn_8003D7C4(owner, index, params);
        break;
    case 4:
        fn_8003B7EC(owner, index, params);
        break;
    case 2:
        fn_8003CC90(owner, index, params);
        break;
    case 3:
        pool = AllocTask(p->taskCount, NULL, fn_8003C7E0, 0, 0x50);
        if (pool != NULL) {
            ((TrailPool **) ((u8 *) owner + 0x68))[index] = pool;
            pool->bounds = (CollisionNode *) owner;
            pool->unk18 = 0;
            pool->unk34 = p->unk4;
            pool->unk54 = p->unk8;
            pool->unk58 = p->unkC;
            pool->unk3C = p->unk10;
            pool->unk40 = p->unk14;
            pool->unk50 = p->unk18;
            pool->unk5C = p->unk1C;
            pool->unk60 = p->unk20;
            pool->unk68 = p->unk24;
            pool->unk70 = p->unk28;
            pool->unk6C = lbl_8029D214 * (pool->unk70 - pool->unk68);
            packedA = p->colorA;
            UnpackColor4f(pool->colorA, (u8 *) &packedA, lbl_8029BFFC);
            packedB = p->colorB;
            UnpackColor4f(pool->colorC, (u8 *) &packedB, lbl_8029BFFC);
            packedC = p->colorC;
            UnpackColor4f(pool->colorB, (u8 *) &packedC, lbl_8029BFFC);
            pool->unkA = p->unk38;
            pool->state = 6;
            particle = pool->particles;
            for (i = 0; i < pool->count; i++, particle++) {
                particle->age = lbl_8029D218;
            }
        }
        break;
    }
}
