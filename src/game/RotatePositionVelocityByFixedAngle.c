#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/RotatePositionVelocityByFixedAngle.h"

extern const f32 lbl_8029DA7C; /* cos of some shared rotation angle - real owner/updater not found yet */
extern const f32 lbl_8029DA80; /* sin of the same angle */

/**
 * @note Address: 0x800583DC
 * @note Size: 0x64
 * @note Match: 93.72% (fuzzy)
 *
 * First-time decompile of a previously fully-unclaimed gap. Registered
 * as a callback-pointer via game/SetPositionVelocityRotateCallbackField.c (that file's own +0x14
 * table-entry field) - real caller/args not confirmed beyond this
 * function's own leaf-function register usage (`a`=r3, `b`=r4, no
 * prologue). Struct shapes of both `a` and `b` otherwise unconfirmed.
 * Always returns 1 (a real `li r3,0x1`/live-to-`blr` return, not a
 * void function - confirmed via disasm; m2c-style reading of the raw
 * disasm alone had first mistaken this for a dead/unused register).
 *
 * Rotates `b`'s own position (+0x1c/+0x24) around `a`'s own pivot point
 * (+0x88/+0x90) by a shared, fixed angle (cos `lbl_8029DA7C`, sin
 * `lbl_8029DA80` - real owner/updater of these 2 globals not found
 * yet), then separately rotates `b`'s own +0x28/+0x30 vector pair
 * (e.g. a velocity) by the same angle with no translation:
 *   dx = b.x - a.pivotX;  dy = b.y - a.pivotY;
 *   b.x = dx*cos + dy*sin + a.pivotX;
 *   b.y = dy*cos - dx*sin + a.pivotY;  (a.pivotY re-read fresh here,
 *                                       not reused from the dy calc -
 *                                       matches retail's own 2nd real
 *                                       `lfs` of the same field)
 *   b.vx = b.vx*cos + b.vy*sin;
 *   b.vy = b.vy*cos - b.vx*sin;   (using the ORIGINAL b.vx, per retail's
 *                                  own real evaluation order - both new
 *                                  values are computed before either is
 *                                  stored)
 *
 * Residual (16/25 instructions): a pure whole-function
 * register-preference tie - every instruction/operand/constant
 * matches, only which register holds which live value differs.
 */
s32 RotatePositionVelocityByFixedAngle(void *a, void *b) {
    f32 pivotX = M2C_FIELD(a, f32 *, 0x88);
    f32 pivotY = M2C_FIELD(a, f32 *, 0x90);
    f32 dx = M2C_FIELD(b, f32 *, 0x1C) - pivotX;
    f32 dy = M2C_FIELD(b, f32 *, 0x24) - pivotY;
    f32 c = lbl_8029DA7C;
    f32 s = lbl_8029DA80;
    f32 tmp = dx * c + pivotX;

    tmp = dy * s + tmp;
    M2C_FIELD(b, f32 *, 0x1C) = tmp;

    tmp = dy * c + M2C_FIELD(a, f32 *, 0x90);
    tmp = tmp - dx * s;
    M2C_FIELD(b, f32 *, 0x24) = tmp;

    {
        f32 vy = M2C_FIELD(b, f32 *, 0x30);
        f32 vx = M2C_FIELD(b, f32 *, 0x28);
        f32 newVx = vy * s;
        f32 newVy = vx * s;

        newVx = vx * c + newVx;
        newVy = vy * c - newVy;
        M2C_FIELD(b, f32 *, 0x28) = newVx;
        M2C_FIELD(b, f32 *, 0x30) = newVy;
    }
    return 1;
}
