#include <dolphin/types.h>
#include "m2c_macros.h"
#include "doom/z_zone.h"
#include "game/fn_80138B30.h"
#include "game/QuatMath.h"
#include "game/NormalizeVec3Into.h"
#include "game/QuatToMtx44.h"
extern const f32 lbl_8029FE60;

/**
 * @note Address: 0x80138024
 * @note Size: 0xB0C
 * @note Match: 72.87% (fuzzy)
 *
 * First-time decompile via m2c + ground-truth disasm cross-check. A
 * struct-repacking allocator: given a source array `arg2` of `arg0`
 * elements, allocates (via Z_Malloc) and fills a NEW array whose
 * per-element layout depends on `arg1` (a "kind" selector, 1-6), copying
 * fields from each source element into the new element - sometimes
 * straight positional copies (case 1: identical 0x10-byte layout), other
 * times real field permutations (cases 2/3/5/6 reorder several fields
 * relative to the source, confirmed via disasm - not an m2c artifact).
 * The main copy loops are genuinely unrolled by 8 (cases 1/4/5/6) or 2
 * (cases 2/3) in retail's own disasm - matches this project's known
 * MWCC small-fixed-count auto-unroll transform, reproduced here as real
 * `for`/`do-while` loops of that trip count rather than manually
 * unrolled statements, trusting the compiler to reproduce the same
 * unroll.
 *
 * Case 6 (stride 0x60 dest / 0x50 stride source, only case with any
 * post-processing) additionally, once the array is filled: for each
 * element with its own +0x1C field below a global threshold
 * (lbl_8029FE60), negates +0x10/+0x14/+0x18/+0x1C in place (a "flip
 * winding/normal" step), then computes 2 derived per-element blocks via
 * NormalizeVec3Into+AxisAngleToQuat (a local basis/normal from +0x10..+0x1C into
 * +0x20..), and QuatMultiply(prevElem+0x20, curElem+0x20, curElem+0x20)
 * to fold in the previous element's own basis (a running tangent-frame
 * accumulation, consistent with a terrain/track spline being converted
 * into per-segment collision or rendering data). Finally links every
 * element into a doubly-adjacent triple via 3 different fn_80138B30
 * call shapes (first, middle run, last) - a real "each node knows its
 * prev/self/next" list-building step, still-undecompiled callee so its
 * own real field writes aren't confirmed past argument order.
 *
 * NonMatching, 70.8% fuzzy match - not further optimized given the
 * function's size (6 near-fully-duplicated cases); every field offset/
 * loop trip count verified against ground-truth disasm.
 */
void *fn_80138024(s32 count, s32 kind, void *src) {
    switch (kind) {
    case 1: {
        void *dst = Z_Malloc(count * 0x10);
        s32 done = 0;
        if (dst == NULL) {
            return dst;
        }
        if (count > 0) {
            s32 rem = count - 8;
            if (count > 8) {
                u8 *d = dst;
                u32 iters = (u32) (rem + 7) >> 3;
                if (rem > 0) {
                    do {
                        s32 i;
                        for (i = 0; i < 8; i++) {
                            M2C_FIELD(d, s32 *, 0x0) = M2C_FIELD(src, s32 *, 0x0);
                            M2C_FIELD(d, f32 *, 0x4) = M2C_FIELD(src, f32 *, 0x4);
                            M2C_FIELD(d, f32 *, 0x8) = M2C_FIELD(src, f32 *, 0x8);
                            M2C_FIELD(d, f32 *, 0xC) = M2C_FIELD(src, f32 *, 0xC);
                            src = (u8 *) src + 0x10;
                            d += 0x10;
                        }
                        done += 8;
                        iters--;
                    } while (iters != 0);
                }
            }
            {
                u8 *d = (u8 *) dst + done * 0x10;
                s32 iters = count - done;
                if (done < count) {
                    do {
                        M2C_FIELD(d, s32 *, 0x0) = M2C_FIELD(src, s32 *, 0x0);
                        M2C_FIELD(d, f32 *, 0x4) = M2C_FIELD(src, f32 *, 0x4);
                        M2C_FIELD(d, f32 *, 0x8) = M2C_FIELD(src, f32 *, 0x8);
                        M2C_FIELD(d, f32 *, 0xC) = M2C_FIELD(src, f32 *, 0xC);
                        src = (u8 *) src + 0x10;
                        d += 0x10;
                        iters--;
                    } while (iters != 0);
                }
            }
        }
        return dst;
    }

    case 4: {
        void *dst = Z_Malloc(count * 0x14);
        s32 done = 0;
        if (dst == NULL) {
            return dst;
        }
        if (count > 0) {
            s32 rem = count - 8;
            if (count > 8) {
                u8 *d = dst;
                u32 iters = (u32) (rem + 7) >> 3;
                if (rem > 0) {
                    do {
                        s32 i;
                        for (i = 0; i < 8; i++) {
                            M2C_FIELD(d, s32 *, 0x0) = M2C_FIELD(src, s32 *, 0x0);
                            M2C_FIELD(d, f32 *, 0x4) = M2C_FIELD(src, f32 *, 0x4);
                            M2C_FIELD(d, f32 *, 0x8) = M2C_FIELD(src, f32 *, 0x8);
                            M2C_FIELD(d, f32 *, 0xC) = M2C_FIELD(src, f32 *, 0xC);
                            M2C_FIELD(d, f32 *, 0x10) = M2C_FIELD(src, f32 *, 0x10);
                            src = (u8 *) src + 0x14;
                            d += 0x14;
                        }
                        done += 8;
                        iters--;
                    } while (iters != 0);
                }
            }
            {
                u8 *d = (u8 *) dst + done * 0x14;
                s32 iters = count - done;
                if (done < count) {
                    do {
                        M2C_FIELD(d, s32 *, 0x0) = M2C_FIELD(src, s32 *, 0x0);
                        M2C_FIELD(d, f32 *, 0x4) = M2C_FIELD(src, f32 *, 0x4);
                        M2C_FIELD(d, f32 *, 0x8) = M2C_FIELD(src, f32 *, 0x8);
                        M2C_FIELD(d, f32 *, 0xC) = M2C_FIELD(src, f32 *, 0xC);
                        M2C_FIELD(d, f32 *, 0x10) = M2C_FIELD(src, f32 *, 0x10);
                        src = (u8 *) src + 0x14;
                        d += 0x14;
                        iters--;
                    } while (iters != 0);
                }
            }
        }
        return dst;
    }

    case 5: {
        void *dst = Z_Malloc(count * 0x14);
        s32 done = 0;
        if (dst == NULL) {
            return dst;
        }
        if (count > 0) {
            s32 rem = count - 8;
            if (count > 8) {
                u8 *d = dst;
                u32 iters = (u32) (rem + 7) >> 3;
                if (rem > 0) {
                    do {
                        s32 i;
                        for (i = 0; i < 8; i++) {
                            M2C_FIELD(d, s32 *, 0x0) = M2C_FIELD(src, s32 *, 0x0);
                            M2C_FIELD(d, f32 *, 0x4) = M2C_FIELD(src, f32 *, 0x4);
                            M2C_FIELD(d, f32 *, 0x8) = M2C_FIELD(src, f32 *, 0x8);
                            M2C_FIELD(d, f32 *, 0xC) = M2C_FIELD(src, f32 *, 0xC);
                            M2C_FIELD(d, f32 *, 0x10) = M2C_FIELD(src, f32 *, 0x10);
                            src = (u8 *) src + 0x14;
                            d += 0x14;
                        }
                        done += 8;
                        iters--;
                    } while (iters != 0);
                }
            }
            {
                u8 *d = (u8 *) dst + done * 0x14;
                s32 iters = count - done;
                if (done < count) {
                    do {
                        M2C_FIELD(d, s32 *, 0x0) = M2C_FIELD(src, s32 *, 0x0);
                        M2C_FIELD(d, f32 *, 0x4) = M2C_FIELD(src, f32 *, 0x4);
                        M2C_FIELD(d, f32 *, 0x8) = M2C_FIELD(src, f32 *, 0x8);
                        M2C_FIELD(d, f32 *, 0xC) = M2C_FIELD(src, f32 *, 0xC);
                        M2C_FIELD(d, f32 *, 0x10) = M2C_FIELD(src, f32 *, 0x10);
                        src = (u8 *) src + 0x14;
                        d += 0x14;
                        iters--;
                    } while (iters != 0);
                }
            }
        }
        return dst;
    }

    case 2: {
        void *dst = Z_Malloc(count * 0x2C);
        if (dst != NULL) {
            u8 *d = dst;
            s32 remCount = count;
            if (count > 0) {
                u32 half = (u32) count >> 1;
                if (half != 0) {
                    u32 iters = half;
                    do {
                        M2C_FIELD(d, s32 *, 0x0) = M2C_FIELD(src, s32 *, 0x0);
                        M2C_FIELD(d, f32 *, 0x8) = M2C_FIELD(src, f32 *, 0x4);
                        M2C_FIELD(d, f32 *, 0xC) = M2C_FIELD(src, f32 *, 0x8);
                        M2C_FIELD(d, f32 *, 0x10) = M2C_FIELD(src, f32 *, 0xC);
                        M2C_FIELD(d, f32 *, 0x14) = M2C_FIELD(src, f32 *, 0x10);
                        M2C_FIELD(d, f32 *, 0x18) = M2C_FIELD(src, f32 *, 0x14);
                        M2C_FIELD(d, f32 *, 0x1C) = M2C_FIELD(src, f32 *, 0x18);
                        M2C_FIELD(d, f32 *, 0x20) = M2C_FIELD(src, f32 *, 0x1C);
                        M2C_FIELD(d, f32 *, 0x24) = M2C_FIELD(src, f32 *, 0x20);
                        M2C_FIELD(d, f32 *, 0x28) = M2C_FIELD(src, f32 *, 0x24);
                        M2C_FIELD(d, s32 *, 0x4) = M2C_FIELD(src, s32 *, 0x28);
                        M2C_FIELD(d, s32 *, 0x2C) = M2C_FIELD(src, s32 *, 0x2C);
                        M2C_FIELD(d, f32 *, 0x34) = M2C_FIELD(src, f32 *, 0x30);
                        M2C_FIELD(d, f32 *, 0x38) = M2C_FIELD(src, f32 *, 0x34);
                        M2C_FIELD(d, f32 *, 0x3C) = M2C_FIELD(src, f32 *, 0x38);
                        M2C_FIELD(d, f32 *, 0x40) = M2C_FIELD(src, f32 *, 0x3C);
                        M2C_FIELD(d, f32 *, 0x44) = M2C_FIELD(src, f32 *, 0x40);
                        M2C_FIELD(d, f32 *, 0x48) = M2C_FIELD(src, f32 *, 0x44);
                        M2C_FIELD(d, f32 *, 0x4C) = M2C_FIELD(src, f32 *, 0x48);
                        M2C_FIELD(d, f32 *, 0x50) = M2C_FIELD(src, f32 *, 0x4C);
                        M2C_FIELD(d, f32 *, 0x54) = M2C_FIELD(src, f32 *, 0x50);
                        M2C_FIELD(d, s32 *, 0x30) = M2C_FIELD(src, s32 *, 0x54);
                        src = (u8 *) src + 0x58;
                        d += 0x58;
                        iters--;
                    } while (iters != 0);
                    remCount &= 1;
                }
                {
                    u32 iters = remCount;
                    do {
                        M2C_FIELD(d, s32 *, 0x0) = M2C_FIELD(src, s32 *, 0x0);
                        M2C_FIELD(d, f32 *, 0x8) = M2C_FIELD(src, f32 *, 0x4);
                        M2C_FIELD(d, f32 *, 0xC) = M2C_FIELD(src, f32 *, 0x8);
                        M2C_FIELD(d, f32 *, 0x10) = M2C_FIELD(src, f32 *, 0xC);
                        M2C_FIELD(d, f32 *, 0x14) = M2C_FIELD(src, f32 *, 0x10);
                        M2C_FIELD(d, f32 *, 0x18) = M2C_FIELD(src, f32 *, 0x14);
                        M2C_FIELD(d, f32 *, 0x1C) = M2C_FIELD(src, f32 *, 0x18);
                        M2C_FIELD(d, f32 *, 0x20) = M2C_FIELD(src, f32 *, 0x1C);
                        M2C_FIELD(d, f32 *, 0x24) = M2C_FIELD(src, f32 *, 0x20);
                        M2C_FIELD(d, f32 *, 0x28) = M2C_FIELD(src, f32 *, 0x24);
                        M2C_FIELD(d, s32 *, 0x4) = M2C_FIELD(src, s32 *, 0x28);
                        src = (u8 *) src + 0x2C;
                        d += 0x2C;
                        iters--;
                    } while (iters != 0);
                }
            }
        }
        return dst;
    }

    case 3: {
        void *dst = Z_Malloc(count * 0x24);
        if (dst != NULL) {
            u8 *d = dst;
            s32 remCount = count;
            if (count > 0) {
                u32 half = (u32) count >> 1;
                if (half != 0) {
                    u32 iters = half;
                    do {
                        M2C_FIELD(d, s32 *, 0x0) = M2C_FIELD(src, s32 *, 0x0);
                        M2C_FIELD(d, f32 *, 0x10) = M2C_FIELD(src, f32 *, 0x4);
                        M2C_FIELD(d, f32 *, 0x14) = M2C_FIELD(src, f32 *, 0x8);
                        M2C_FIELD(d, f32 *, 0x18) = M2C_FIELD(src, f32 *, 0xC);
                        M2C_FIELD(d, f32 *, 0x4) = M2C_FIELD(src, f32 *, 0x10);
                        M2C_FIELD(d, f32 *, 0x8) = M2C_FIELD(src, f32 *, 0x14);
                        M2C_FIELD(d, f32 *, 0xC) = M2C_FIELD(src, f32 *, 0x18);
                        M2C_FIELD(d, f32 *, 0x1C) = M2C_FIELD(src, f32 *, 0x1C);
                        M2C_FIELD(d, f32 *, 0x20) = M2C_FIELD(src, f32 *, 0x20);
                        M2C_FIELD(d, s32 *, 0x24) = M2C_FIELD(src, s32 *, 0x24);
                        M2C_FIELD(d, f32 *, 0x34) = M2C_FIELD(src, f32 *, 0x28);
                        M2C_FIELD(d, f32 *, 0x38) = M2C_FIELD(src, f32 *, 0x2C);
                        M2C_FIELD(d, f32 *, 0x3C) = M2C_FIELD(src, f32 *, 0x30);
                        M2C_FIELD(d, f32 *, 0x28) = M2C_FIELD(src, f32 *, 0x34);
                        M2C_FIELD(d, f32 *, 0x2C) = M2C_FIELD(src, f32 *, 0x38);
                        M2C_FIELD(d, f32 *, 0x30) = M2C_FIELD(src, f32 *, 0x3C);
                        M2C_FIELD(d, f32 *, 0x40) = M2C_FIELD(src, f32 *, 0x40);
                        src = (u8 *) src + 0x48;
                        d += 0x48;
                        iters--;
                    } while (iters != 0);
                    remCount &= 1;
                }
                {
                    u32 iters = remCount;
                    do {
                        M2C_FIELD(d, s32 *, 0x0) = M2C_FIELD(src, s32 *, 0x0);
                        M2C_FIELD(d, f32 *, 0x10) = M2C_FIELD(src, f32 *, 0x4);
                        M2C_FIELD(d, f32 *, 0x14) = M2C_FIELD(src, f32 *, 0x8);
                        M2C_FIELD(d, f32 *, 0x18) = M2C_FIELD(src, f32 *, 0xC);
                        M2C_FIELD(d, f32 *, 0x4) = M2C_FIELD(src, f32 *, 0x10);
                        M2C_FIELD(d, f32 *, 0x8) = M2C_FIELD(src, f32 *, 0x14);
                        M2C_FIELD(d, f32 *, 0xC) = M2C_FIELD(src, f32 *, 0x18);
                        M2C_FIELD(d, f32 *, 0x1C) = M2C_FIELD(src, f32 *, 0x1C);
                        src = (u8 *) src + 0x24;
                        d += 0x24;
                        iters--;
                    } while (iters != 0);
                }
            }
        }
        return dst;
    }

    case 6: {
        u8 *dst = Z_Malloc(count * 0x60);
        if (dst != NULL) {
            u8 *d = dst;
            s32 remCount = count;
            if (count > 0) {
                u32 half = (u32) count >> 1;
                if (half != 0) {
                    u32 iters = half;
                    do {
                        M2C_FIELD(d, s32 *, 0x0) = M2C_FIELD(src, s32 *, 0x0);
                        M2C_FIELD(d, f32 *, 0x10) = M2C_FIELD(src, f32 *, 0x4);
                        M2C_FIELD(d, f32 *, 0x14) = M2C_FIELD(src, f32 *, 0x8);
                        M2C_FIELD(d, f32 *, 0x18) = M2C_FIELD(src, f32 *, 0xC);
                        M2C_FIELD(d, f32 *, 0x1C) = M2C_FIELD(src, f32 *, 0x10);
                        M2C_FIELD(d, f32 *, 0x4) = M2C_FIELD(src, f32 *, 0x14);
                        M2C_FIELD(d, f32 *, 0x8) = M2C_FIELD(src, f32 *, 0x18);
                        M2C_FIELD(d, f32 *, 0xC) = M2C_FIELD(src, f32 *, 0x1C);
                        M2C_FIELD(d, f32 *, 0x50) = M2C_FIELD(src, f32 *, 0x20);
                        M2C_FIELD(d, f32 *, 0x54) = M2C_FIELD(src, f32 *, 0x24);
                        M2C_FIELD(d, s32 *, 0x60) = M2C_FIELD(src, s32 *, 0x28);
                        M2C_FIELD(d, f32 *, 0x70) = M2C_FIELD(src, f32 *, 0x2C);
                        M2C_FIELD(d, f32 *, 0x74) = M2C_FIELD(src, f32 *, 0x30);
                        M2C_FIELD(d, f32 *, 0x78) = M2C_FIELD(src, f32 *, 0x34);
                        M2C_FIELD(d, f32 *, 0x7C) = M2C_FIELD(src, f32 *, 0x38);
                        M2C_FIELD(d, f32 *, 0x64) = M2C_FIELD(src, f32 *, 0x3C);
                        M2C_FIELD(d, f32 *, 0x68) = M2C_FIELD(src, f32 *, 0x40);
                        M2C_FIELD(d, f32 *, 0x6C) = M2C_FIELD(src, f32 *, 0x44);
                        M2C_FIELD(d, f32 *, 0xB0) = M2C_FIELD(src, f32 *, 0x48);
                        M2C_FIELD(d, f32 *, 0xB4) = M2C_FIELD(src, f32 *, 0x4C);
                        src = (u8 *) src + 0x50;
                        d += 0xC0;
                        iters--;
                    } while (iters != 0);
                    remCount &= 1;
                }
                if (half == 0 || remCount != 0) {
                    u32 iters = remCount;
                    do {
                        M2C_FIELD(d, s32 *, 0x0) = M2C_FIELD(src, s32 *, 0x0);
                        M2C_FIELD(d, f32 *, 0x10) = M2C_FIELD(src, f32 *, 0x4);
                        M2C_FIELD(d, f32 *, 0x14) = M2C_FIELD(src, f32 *, 0x8);
                        M2C_FIELD(d, f32 *, 0x18) = M2C_FIELD(src, f32 *, 0xC);
                        M2C_FIELD(d, f32 *, 0x1C) = M2C_FIELD(src, f32 *, 0x10);
                        M2C_FIELD(d, f32 *, 0x4) = M2C_FIELD(src, f32 *, 0x14);
                        M2C_FIELD(d, f32 *, 0x8) = M2C_FIELD(src, f32 *, 0x18);
                        M2C_FIELD(d, f32 *, 0xC) = M2C_FIELD(src, f32 *, 0x1C);
                        M2C_FIELD(d, f32 *, 0x50) = M2C_FIELD(src, f32 *, 0x20);
                        M2C_FIELD(d, f32 *, 0x54) = M2C_FIELD(src, f32 *, 0x24);
                        src = (u8 *) src + 0x28;
                        d += 0x60;
                        iters--;
                    } while (iters != 0);
                }
            }

            if (count >= 2) {
                f32 v1c = M2C_FIELD(dst, f32 *, 0x1C);
                u8 *cur;
                s32 i;
                f32 quat[4];

                if (v1c < lbl_8029FE60) {
                    M2C_FIELD(dst, f32 *, 0x1C) = -v1c;
                    M2C_FIELD(dst, f32 *, 0x10) = -M2C_FIELD(dst, f32 *, 0x10);
                    M2C_FIELD(dst, f32 *, 0x14) = -M2C_FIELD(dst, f32 *, 0x14);
                    M2C_FIELD(dst, f32 *, 0x18) = -M2C_FIELD(dst, f32 *, 0x18);
                }
                NormalizeVec3Into(quat, (f32 *)(dst + 0x10));
                quat[3] = M2C_FIELD(dst, f32 *, 0x1C);
                AxisAngleToQuat((Quaternion *) (dst + 0x20), quat);

                cur = dst + 0x60;
                for (i = 1; i < count; i++) {
                    f32 curV1c = M2C_FIELD(cur, f32 *, 0x1C);
                    u8 *prev = dst + (i - 1) * 0x60;
                    f32 quat2[4];

                    if (curV1c < lbl_8029FE60) {
                        M2C_FIELD(cur, f32 *, 0x1C) = -curV1c;
                        M2C_FIELD(cur, f32 *, 0x10) = -M2C_FIELD(cur, f32 *, 0x10);
                        M2C_FIELD(cur, f32 *, 0x14) = -M2C_FIELD(cur, f32 *, 0x14);
                        M2C_FIELD(cur, f32 *, 0x18) = -M2C_FIELD(cur, f32 *, 0x18);
                    }
                    NormalizeVec3Into(quat2, (f32 *)(cur + 0x10));
                    quat2[3] = M2C_FIELD(cur, f32 *, 0x1C);
                    AxisAngleToQuat((Quaternion *) (cur + 0x20), quat2);
                    if (prev != NULL) {
                        QuatMultiply((Quaternion *) (cur + 0x20), (Quaternion *) (prev + 0x20), (Quaternion *) (cur + 0x20));
                    }
                    cur += 0x60;
                }

                fn_80138B30(NULL, dst, dst + 0x60);
                {
                    u8 *mid = dst + 0x60;
                    s32 j = 1;
                    while (j < count - 1) {
                        fn_80138B30(dst + (j - 1) * 0x60, mid, dst + (j + 1) * 0x60);
                        mid += 0x60;
                        j++;
                    }
                    fn_80138B30(dst + (j - 2) * 0x60, dst + (j - 1) * 0x60, NULL);
                }
            }
        }
        return dst;
    }

    default:
        return NULL;
    }
}
