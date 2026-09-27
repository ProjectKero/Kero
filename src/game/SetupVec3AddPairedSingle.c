#include <dolphin/types.h>
#include "game/SetupVec3AddPairedSingle.h"
#include "game/PsVec.h"

/**
 * @note Address: 0x800BDC60
 * @note Size: 0x4C
 * @note Match: 100% (fuzzy)
 *
 * Stores `srcVec` into `actor`'s own `+0x300` pointer field and
 * `{f1,f2,f3}` into its own `+0x2F4/+0x2F8/+0x2FC` Vec3, then computes
 * `+0x304/+0x308/+0x30C` as that Vec3 plus `srcVec`'s own
 * `+0x38/+0x3C/+0x40` Vec3, and duplicates the result into
 * `+0x310/+0x314/+0x318`.
 */
void SetupVec3AddPairedSingle(void *actor, void *srcVec, f32 f1, f32 f2, f32 f3) {
    *(void **) ((u8 *) actor + 0x300) = srcVec;
    *(f32 *) ((u8 *) actor + 0x2F4) = f1;
    *(f32 *) ((u8 *) actor + 0x2F8) = f2;
    *(f32 *) ((u8 *) actor + 0x2FC) = f3;

    AddVec((Vec *) ((u8 *) actor + 0x304), (Vec *) ((u8 *) srcVec + 0x38), (Vec *) ((u8 *) actor + 0x2F4));

    *(f32 *) ((u8 *) actor + 0x310) = *(f32 *) ((u8 *) actor + 0x304);
    *(f32 *) ((u8 *) actor + 0x314) = *(f32 *) ((u8 *) actor + 0x308);
    *(f32 *) ((u8 *) actor + 0x318) = *(f32 *) ((u8 *) actor + 0x30C);
}
