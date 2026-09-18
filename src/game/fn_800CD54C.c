#include <dolphin/types.h>

/* fn_801195C8 (0x801195C8, size 0x130) is still fully unclaimed - real
 * signature unconfirmed beyond what this call site's own disasm shows
 * (arg0 forwarded unchanged, 2 local Vec3 pointers, a masked byte, and
 * a trailing literal 0). */
extern s32 fn_801195C8(void *arg0, f32 *vecA, f32 *vecB, u8 arg3, s32 arg4);

/**
 * @note Address: 0x800CD54C
 * @note Size: 0x68
 * @note Match: 100%
 *
 * First-time decompile of a previously fully-unclaimed gap. Copies 2
 * Vec3s into local stack buffers with their own Y component negated,
 * then forwards `arg0` unchanged (never touched anywhere in this
 * function's own body - a live-through passthrough) plus those 2
 * locals, `arg3` masked to a byte, and a literal 0 into the still-
 * unclaimed fn_801195C8. No caller found yet; real struct/field/
 * function names and the Y-negation's real meaning (a coordinate-
 * system flip of some kind) are unconfirmed.
 */
void fn_800CD54C(void *arg0, f32 *vecA, f32 *vecB, u32 arg3) {
    f32 localA[3];
    f32 localB[3];
    u8 clean = (u8) arg3;

    localA[0] = vecA[0];
    localA[1] = -vecA[1];
    localA[2] = vecA[2];

    localB[0] = vecB[0];
    localB[1] = -vecB[1];
    localB[2] = vecB[2];

    fn_801195C8(arg0, localA, localB, clean, 0);
}
