#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <game/ActorEventRecord.h>

extern void AxisAngleToMtx44(Mtx44 dst, f32 *src, f32 angle);
extern void TransformAndNormalizeVectors(Mtx44 a, void *b, void *c, s32 d); /* was fn_801403E8, now landed - see game/TransformAndNormalizeVectors.c */
extern f32 lbl_8029CFAC; /* angle/scale ratio constant, see ForwardLevelDataParams.c */
extern f32 lbl_8029CFB0;

typedef struct {
    f32 x, y, z;
} Vec3Table;
extern Vec3Table lbl_80166450[];

/**
 * @note Address: 0x800295D8
 * @note Size: 0x88
 *
 * Entry 318 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `record` is dead. `base = list[-3]`. Builds a
 * rotation matrix via AxisAngleToMtx44 from `lbl_80166450[list[-2]]`
 * and angle `(lbl_8029CFAC * list[-1]) / lbl_8029CFB0`, forwards it
 * plus `base+0x44` (as both the 2nd and 3rd args) and a constant `3` to
 * TransformAndNormalizeVectors, then sets bit 0x08000000 of `base->unk10`.
 *
 * NonMatching, extremely close (6/0x88 bytes) - same
 * lbl_8029CFAC-vs-lbl_80166450 scheduler tie-break as fn_80028EE0.c,
 * not chased further.
 */
void fn_800295D8(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    f32 angle = (lbl_8029CFAC * *(f32 *) &args[-1]) / lbl_8029CFB0;
    u8 *base = (u8 *) args[-3];
    Mtx44 mtx __attribute__((aligned(16)));

    AxisAngleToMtx44(mtx, (f32 *) &lbl_80166450[args[-2]], angle);

    TransformAndNormalizeVectors(mtx, base + 0x44, base + 0x44, 3);

    *(u32 *) (base + 0x10) |= 0x08000000;
}
