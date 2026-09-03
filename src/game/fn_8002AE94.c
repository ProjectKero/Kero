#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/SinCosPoly.h"

extern void *g_actorManager;
extern f32 lbl_8029CFD8;
extern void fn_8012D274(f32 *arg0, f32 x, f32 y, f32 z);

/**
 * @note Address: 0x8002AE94
 * @note Size: 0xCC
 *
 * Entry in the g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` unused.
 * list[-4] is a pointer to some struct with a base-position Vec3 at
 * +0x38/+0x3C/+0x40 and a 2D offset (dx,dz) at +0x64/+0x5C. Rotates
 * that offset by `list[-3]` degrees (converted via lbl_8029CFD8, a
 * degrees-to-radians constant) using SinCosPoly, scales the rotated
 * vector by `list[-2]`, adds it to the base position (Y gets
 * `list[-1]` added directly, unrotated), and writes the result via
 * fn_8012D274 (Vec3 setter, see game/SetVec3Fields.c) into the
 * pointer stored at g_actorManager's own +0xC field.
 *
 * NOT byte-matched (8/49 words differ, same instruction count/shape):
 * every real operation and its scheduling matches retail exactly except
 * 4 `fmuls`/`fadds`/`fmsubs`/`fmadds` instructions use a different but
 * functionally-equivalent float register (f1/f2/f3 in retail vs f1/f2/
 * f4/f5 here) - a pure MWCC -O4 register-allocation tie-break for the
 * rotX/rotZ intermediate chain, not a logic difference. Tried several
 * statement-order/variable-reuse variants; this is the closest found.
 */
void fn_8002AE94(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    f32 *dest = *(f32 **) ((u8 *) g_actorManager + 0xC);
    u8 *base = (u8 *) args[-4];
    f32 angle = lbl_8029CFD8 * *(f32 *) &args[-3];
    f32 dx = *(f32 *) (base + 0x64);
    f32 dz = *(f32 *) (base + 0x5C);
    f32 cosVal, sinVal;
    f32 rotX, rotZ, radius, x, y, z;

    SinCosPoly(&sinVal, &cosVal, angle);

    radius = *(f32 *) &args[-2];
    x = *(f32 *) (base + 0x38);
    z = *(f32 *) (base + 0x40);
    rotX = dx * cosVal - dz * sinVal;
    rotZ = dz * cosVal + dx * sinVal;
    y = *(f32 *) (base + 0x3C) + *(f32 *) &args[-1];
    rotX *= radius;
    rotZ *= radius;
    x += rotX;
    z += rotZ;

    fn_8012D274(dest, x, y, z);
}
