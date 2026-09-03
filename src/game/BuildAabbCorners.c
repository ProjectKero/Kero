#include <dolphin/types.h>

/**
 * @note Address: 0x8012C780
 * @note Size: 0xF4
 *
 * Confirmed via ground-truth disasm (registers, not just m2c's guess):
 * entry does `mr r7,r3` / `mr r3,r6` - i.e. the real incoming r3 is saved
 * off as the store destination (moved out of the way so r3 is free for
 * the tail call below), r4/r5 are only ever read from (lfs), and the
 * real incoming r6 becomes the tail call's own first argument. So the
 * real parameter order is (dest, minVec, maxVec, mtx), matching m2c's
 * own arg0/arg1/arg2/arg3 exactly - NOT the `(s32, void*, void*, void*)`
 * extern declaration game/RenderSlotItems.c had guessed for this
 * function (harmless there: C passes arguments positionally by
 * register regardless of declared type, so that mismatched prototype
 * never affected codegen, only readability).
 *
 * Writes the 8 corners of the axis-aligned box spanned by minVec/maxVec
 * into dest (24 floats, 0x60 bytes = 8 * vec3), picking minVec or maxVec
 * per axis for each of the 8 combinations:
 *   dest[0] = (minVec.x, maxVec.y, maxVec.z)
 *   dest[1] = (maxVec.x, maxVec.y, maxVec.z)
 *   dest[2] = (maxVec.x, maxVec.y, minVec.z)
 *   dest[3] = (minVec.x, maxVec.y, minVec.z)
 *   dest[4] = (minVec.x, minVec.y, maxVec.z)
 *   dest[5] = (maxVec.x, minVec.y, maxVec.z)
 *   dest[6] = (maxVec.x, minVec.y, minVec.z)
 *   dest[7] = (minVec.x, minVec.y, minVec.z)
 * then tail-calls TransformPoints(mtx, dest, dest, 8) - see game/
 * TransformPoints.c (now landed, TRUE 100%) for its confirmed real 4-arg
 * (mtx, dst, src, count) N-point-by-matrix transform, dst==src here
 * making it in-place. The 5th "extra" arg this file previously declared
 * was never real - TransformPoints only ever reads r3-r6.
 *
 * Sole confirmed caller: game/RenderSlotItems.c's MaybeFlushRenderSlotItems,
 * as `fn_8012C780(arg6, item, item + 0x10, ctx + 0xD0)` - i.e. dest=arg6
 * (MaybeFlushRenderSlotItems' own 7th parameter, currently mistyped
 * `s32`; real type is a pointer to a 0x60-byte scratch buffer), minVec/
 * maxVec = the current item's own stored min/max 3-float points, and
 * mtx = ctx+0xD0 - the SAME buffer SetChannelMtxMirrored fills with the
 * slot's position matrix just before the loop, reused here as the
 * transform for testing/repositioning each item's box. This reconciles
 * configure.py's existing note about ctx+0xD0 being "used once before
 * the loop... and again inside it" - it is deliberately read back as a
 * matrix argument, not a leftover artifact. 20 other bl call sites exist
 * across the project (0x8001211C/0x8003F13C/0x80040A14/0x8005731C/
 * 0x80062174/0x80063760/0x800B5674/0x80128750 and others), all still
 * undecompiled, consistent with this being a small generic "AABB corner
 * generation + transform" utility reused throughout gameplay/collision/
 * culling code, not a one-off. Real name beyond the confirmed math is
 * unconfirmed.
 */
void BuildAabbCorners(void *dest, f32 *minVec, f32 *maxVec, void *mtx) {
    extern void TransformPoints(void *mtx, void *dst, void *src, s32 count); /* was fn_8014038C, now landed - see game/TransformPoints.c */

    ((f32 *) dest)[0] = minVec[0];
    ((f32 *) dest)[1] = maxVec[1];
    ((f32 *) dest)[2] = maxVec[2];
    ((f32 *) dest)[3] = maxVec[0];
    ((f32 *) dest)[4] = maxVec[1];
    ((f32 *) dest)[5] = maxVec[2];
    ((f32 *) dest)[6] = maxVec[0];
    ((f32 *) dest)[7] = maxVec[1];
    ((f32 *) dest)[8] = minVec[2];
    ((f32 *) dest)[9] = minVec[0];
    ((f32 *) dest)[10] = maxVec[1];
    ((f32 *) dest)[11] = minVec[2];
    ((f32 *) dest)[12] = minVec[0];
    ((f32 *) dest)[13] = minVec[1];
    ((f32 *) dest)[14] = maxVec[2];
    ((f32 *) dest)[15] = maxVec[0];
    ((f32 *) dest)[16] = minVec[1];
    ((f32 *) dest)[17] = maxVec[2];
    ((f32 *) dest)[18] = maxVec[0];
    ((f32 *) dest)[19] = minVec[1];
    ((f32 *) dest)[20] = minVec[2];
    ((f32 *) dest)[21] = minVec[0];
    ((f32 *) dest)[22] = minVec[1];
    ((f32 *) dest)[23] = minVec[2];

    TransformPoints(mtx, dest, dest, 8);
}
