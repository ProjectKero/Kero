#include <dolphin/types.h>
#include "game/SetupVec3AddPairedSingle.h"

/**
 * @note Address: 0x800BDC60
 * @note Size: 0x4C
 * @note Match: 100% (fuzzy)
 *
 * Stores `srcVec` into `actor`'s own `+0x300` pointer field and
 * `{f1,f2,f3}` into its own `+0x2F4/+0x2F8/+0x2FC` Vec3, then computes
 * `+0x304/+0x308/+0x30C` as that Vec3 plus `srcVec`'s own
 * `+0x38/+0x3C/+0x40` Vec3 (Gekko paired-single add - m2c can't decode
 * `ps_*` math, hand-transcribed from disasm), and duplicates the result
 * into `+0x310/+0x314/+0x318`.
 */
void SetupVec3AddPairedSingle(void *actor, void *srcVec, f32 f1, f32 f2, f32 f3) {
    *(void **) ((u8 *) actor + 0x300) = srcVec;
    *(f32 *) ((u8 *) actor + 0x2F4) = f1;
    *(f32 *) ((u8 *) actor + 0x2F8) = f2;
    *(f32 *) ((u8 *) actor + 0x2FC) = f3;

    {
        register void *a = actor;
        register void *s = srcVec;
        register f32 p0, p1, p2, p3;

        asm {
            psq_l p3, 0x38(s), 0, 0
            psq_l p1, 0x2f4(a), 0, 0
            psq_l p2, 0x40(s), 1, 0
            psq_l p0, 0x2fc(a), 1, 0
            ps_add p3, p3, p1
            ps_add p2, p2, p0
            psq_st p3, 0x304(a), 0, 0
            psq_st p2, 0x30c(a), 1, 0
        }
    }

    *(f32 *) ((u8 *) actor + 0x310) = *(f32 *) ((u8 *) actor + 0x304);
    *(f32 *) ((u8 *) actor + 0x314) = *(f32 *) ((u8 *) actor + 0x308);
    *(f32 *) ((u8 *) actor + 0x318) = *(f32 *) ((u8 *) actor + 0x30C);
}
