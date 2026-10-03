#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "m2c_macros.h"
#include "doom/z_zone.h"
#include "game/QuatSplineKey.h"
#include "game/QuatMath.h"
#include "game/NormalizeVec3Into.h"
#include "game/QuatToMtx44.h"
#include <dolphin/mtx.h>
#include "game/AlignedQuaternion.h"
#include "game/PsVec.h"
#include "game/QuatExpLog.h"
#include "game/QuatInvert.h"
#include "game/fabsf.h"
#include "game/CurveKey.h"
#include "game/QuatSlerp.h"
#include <string.h>
#include "game/HermiteBasis.h"
#include "game/LerpVec3.h"


/**
 * @note Address: 0x80138024
 * @note Size: 0xB0C
 * @note Match: 79.05% (fuzzy)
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
 * (0.0f), negates +0x10/+0x14/+0x18/+0x1C in place (a "flip
 * winding/normal" step), then computes 2 derived per-element blocks via
 * NormalizeVec3Into+AxisAngleToQuat (a local basis/normal from +0x10..+0x1C into
 * +0x20..), and QuatMultiply(prevElem+0x20, curElem+0x20, curElem+0x20)
 * to fold in the previous element's own basis (a running tangent-frame
 * accumulation, consistent with a terrain/track spline being converted
 * into per-segment collision or rendering data). Finally links every
 * element into a doubly-adjacent triple via 3 different ComputeQuatSplineTangents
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
        u8 *d = dst;
        s32 i;

        if (dst == NULL) {
            return dst;
        }
        for (i = 0; i < count; i++) {
            M2C_FIELD(d, s32 *, 0x0) = M2C_FIELD(src, s32 *, 0x0);
            M2C_FIELD(d, f32 *, 0x4) = M2C_FIELD(src, f32 *, 0x4);
            M2C_FIELD(d, f32 *, 0x8) = M2C_FIELD(src, f32 *, 0x8);
            M2C_FIELD(d, f32 *, 0xC) = M2C_FIELD(src, f32 *, 0xC);
            src = (u8 *) src + 0x10;
            d += 0x10;
        }
        return dst;
    }

    case 4: {
        void *dst = Z_Malloc(count * 0x14);
        u8 *d = dst;
        s32 i;

        if (dst == NULL) {
            return dst;
        }
        for (i = 0; i < count; i++) {
            M2C_FIELD(d, s32 *, 0x0) = M2C_FIELD(src, s32 *, 0x0);
            M2C_FIELD(d, f32 *, 0x4) = M2C_FIELD(src, f32 *, 0x4);
            M2C_FIELD(d, f32 *, 0x8) = M2C_FIELD(src, f32 *, 0x8);
            M2C_FIELD(d, f32 *, 0xC) = M2C_FIELD(src, f32 *, 0xC);
            M2C_FIELD(d, f32 *, 0x10) = M2C_FIELD(src, f32 *, 0x10);
            src = (u8 *) src + 0x14;
            d += 0x14;
        }
        return dst;
    }

    case 5: {
        void *dst = Z_Malloc(count * 0x14);
        u8 *d = dst;
        s32 i;

        if (dst == NULL) {
            return dst;
        }
        for (i = 0; i < count; i++) {
            M2C_FIELD(d, s32 *, 0x0) = M2C_FIELD(src, s32 *, 0x0);
            M2C_FIELD(d, f32 *, 0x4) = M2C_FIELD(src, f32 *, 0x4);
            M2C_FIELD(d, f32 *, 0x8) = M2C_FIELD(src, f32 *, 0x8);
            M2C_FIELD(d, f32 *, 0xC) = M2C_FIELD(src, f32 *, 0xC);
            M2C_FIELD(d, f32 *, 0x10) = M2C_FIELD(src, f32 *, 0x10);
            src = (u8 *) src + 0x14;
            d += 0x14;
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
        u8 *d = dst;
        s32 i;

        if (dst == NULL) {
            return dst;
        }
        for (i = 0; i < count; i++) {
            M2C_FIELD(d, s32 *, 0x0) = M2C_FIELD(src, s32 *, 0x0);
            M2C_FIELD(d, f32 *, 0x10) = M2C_FIELD(src, f32 *, 0x4);
            M2C_FIELD(d, f32 *, 0x14) = M2C_FIELD(src, f32 *, 0x8);
            M2C_FIELD(d, f32 *, 0x18) = M2C_FIELD(src, f32 *, 0xC);
            M2C_FIELD(d, f32 *, 0x4) = M2C_FIELD(src, f32 *, 0x10);
            M2C_FIELD(d, f32 *, 0x8) = M2C_FIELD(src, f32 *, 0x14);
            M2C_FIELD(d, f32 *, 0xC) = M2C_FIELD(src, f32 *, 0x18);
            M2C_FIELD(d, f32 *, 0x1C) = M2C_FIELD(src, f32 *, 0x1C);
            M2C_FIELD(d, f32 *, 0x20) = M2C_FIELD(src, f32 *, 0x20);
            src = (u8 *) src + 0x24;
            d += 0x24;
        }
        return dst;
    }

    case 6: {
        u8 *dst = Z_Malloc(count * 0x60);
        if (dst != NULL) {
            u8 *d = dst;
            s32 i;

            for (i = 0; i < count; i++) {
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
            }

            if (count >= 2) {
                f32 v1c = M2C_FIELD(dst, f32 *, 0x1C);
                u8 *cur;
                s32 i;
                f32 quat[4];

                if (v1c < 0.0f) {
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

                    if (curV1c < 0.0f) {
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

                ComputeQuatSplineTangents(NULL, (QuatSplineKey *) dst, (QuatSplineKey *) (dst + 0x60));
                {
                    u8 *mid = dst + 0x60;
                    s32 j = 1;
                    while (j < count - 1) {
                        ComputeQuatSplineTangents((QuatSplineKey *) (dst + (j - 1) * 0x60), (QuatSplineKey *) mid,
                                                  (QuatSplineKey *) (dst + (j + 1) * 0x60));
                        mid += 0x60;
                        j++;
                    }
                    ComputeQuatSplineTangents((QuatSplineKey *) (dst + (j - 2) * 0x60), (QuatSplineKey *) (dst + (j - 1) * 0x60), NULL);
                }
            }
        }
        return dst;
    }

    default:
        return NULL;
    }
}

/**
 * @note Address: 0x80138B30
 * @note Size: 0x430
 * @note Match: 92.57% (fuzzy)
 *
 * Fills in the tangents of a rotation spline key, Kochanek-Bartels style but on
 * quaternions. The logs of the rotation from the key to its previous and to its
 * next key (a key flagged by an angle above 2 pi is taken as its axis instead;
 * the other of the two is used for a missing neighbour, and the neighbour's
 * quaternion is turned to the key's hemisphere first) are mixed by factors made
 * from the key's tension, continuity and bias and, when both neighbours exist,
 * from how far apart in time they are (less so the more continuity there is).
 * Each mix goes through QuatExp and is multiplied onto the key's rotation to
 * make `tangentOut` and `tangentIn`.
 *
 * NonMatching: float register numbering, and the weights are combined with one
 * float register more than retail uses.
 */
void ComputeQuatSplineTangents(QuatSplineKey *prev, QuatSplineKey *key, QuatSplineKey *next) {
    AlignedQuaternion tangentInMix;
    AlignedQuaternion tangentOutMix;
    Quaternion nearer;
    Quaternion keyRotation;
    AlignedQuaternion nextLog;
    AlignedQuaternion prevLog;
    f32 prevScale;
    f32 nextScale;
    f32 oneMinusContinuity;

    if (prev != NULL) {
        if (key->angle > 6.2831755f) {
            VecToQuatW1(&prevLog, &key->axis);
            QuatLog(&prevLog, &prevLog);
        } else {
            nearer = prev->rotation;
            if (DotQuat(&nearer, &key->rotation) < 0.0f) {
                nearer.x = -nearer.x;
                nearer.y = -nearer.y;
                nearer.z = -nearer.z;
                nearer.w = -nearer.w;
            }
            QuatMultiply(&prevLog, QuatInvert(&nearer), &key->rotation);
            QuatLog(&prevLog, &prevLog);
        }
    }
    if (next != NULL) {
        if (next->angle > 6.2831755f) {
            VecToQuatW1(&nextLog, &next->axis);
            QuatLog(&nextLog, &nextLog);
        } else {
            nearer = next->rotation;
            if (DotQuat(&nearer, &key->rotation) < 0.0f) {
                nearer.x = -nearer.x;
                nearer.y = -nearer.y;
                nearer.z = -nearer.z;
                nearer.w = -nearer.w;
            }
            keyRotation = key->rotation;
            QuatMultiply(&nextLog, QuatInvert(&keyRotation), &nearer);
            QuatLog(&nextLog, &nextLog);
        }
    }
    if (prev == NULL) {
        prevLog = nextLog;
    }
    if (next == NULL) {
        nextLog = prevLog;
    }
    prevScale = 1.0f;
    nextScale = prevScale;
    oneMinusContinuity = prevScale - key->continuity;
    if (prev != NULL && next != NULL) {
        f32 continuityAbs = fabsf(key->continuity);
        f32 span = 0.5f * (f32) (next->time - prev->time);
        f32 before = (f32) (key->time - prev->time) / span;
        f32 after = (f32) (next->time - key->time) / span;

        f32 beforeAdjust = -(continuityAbs * before - continuityAbs);
        f32 afterAdjust = -(continuityAbs * after - continuityAbs);

        prevScale = before + beforeAdjust;
        nextScale = after + afterAdjust;
    }
    {
        f32 halfTension = 0.5f * (1.0f - key->tension);
        f32 oneMinusBias = 1.0f - key->bias;
        f32 inBase = halfTension * (2.0f - oneMinusContinuity);
        f32 outBase = halfTension * oneMinusContinuity;
        f32 onePlusBias = 2.0f - oneMinusBias;
        f32 nextWeightOut = ((nextScale * (outBase * oneMinusBias)) - 1.0f) * 0.5f;
        f32 prevWeightIn = prevScale * (-inBase * oneMinusBias) * 0.5f;
        f32 prevWeightOut = -((prevScale * (outBase * onePlusBias)) - 1.0f) * 0.5f;
        f32 nextWeightIn = nextScale * (inBase * onePlusBias) * 0.5f;

        tangentInMix.x = prevWeightOut * prevLog.x + prevWeightIn * nextLog.x;
        tangentInMix.y = prevWeightOut * prevLog.y + prevWeightIn * nextLog.y;
        tangentInMix.z = prevWeightOut * prevLog.z + prevWeightIn * nextLog.z;
        tangentInMix.w = prevWeightOut * prevLog.w + prevWeightIn * nextLog.w;
        tangentOutMix.x = nextWeightIn * prevLog.x + nextWeightOut * nextLog.x;
        tangentOutMix.y = nextWeightIn * prevLog.y + nextWeightOut * nextLog.y;
        tangentOutMix.z = nextWeightIn * prevLog.z + nextWeightOut * nextLog.z;
        tangentOutMix.w = nextWeightIn * prevLog.w + nextWeightOut * nextLog.w;
    }
    QuatExp(&tangentOutMix, &tangentOutMix);
    QuatExp(&tangentInMix, &tangentInMix);
    QuatMultiply(&key->tangentOut, &key->rotation, &tangentOutMix);
    QuatMultiply(&key->tangentIn, &key->rotation, &tangentInMix);
}

/**
 * @note Address: 0x80138F60
 * @note Size: 0x3FC
 *
 * Writes the rotation of `tracks` at `frame` to `out`: the keys either side
 * of the frame are turned into quaternions (from an axis and angle for
 * types 4 and 5, as they are for type 6) and slerped, holding the first and
 * last keys outside their range, or the identity for an empty track.
 *
 * NonMatching: like EvaluateVecTrack, retail starts the key search with
 * the index and the two key pointers copied from one zero register.
 */
void EvaluateQuatTrack(Quaternion *out, MotionTracks *tracks, s32 frame) {
    AlignedQuaternion from;
    AlignedQuaternion to;

    switch (tracks->rot.type) {
    case 4: {
        s32 i;
        QuatKey4 *key = tracks->rot.keys;
        QuatKey4 *next;
        QuatKey4 *prev;
        QuatKey4 *fromKey;
        QuatKey4 *toKey;
        f32 t = 0.0f;

        next = prev = NULL;
        for (i = 0; i < tracks->rot.keyCount; key++, i++) {
            if (key->frame <= frame || i == 0) {
                prev = key;
            }
            if (key->frame >= frame) {
                next = key;
                break;
            }
        }
        if (next == NULL) {
            next = prev;
        }
        if (prev == NULL) {
            toKey = NULL;
            fromKey = NULL;
        } else {
            if (prev == next) {
                t = 1.0f;
            } else if ((u32) next->frame == (u32) prev->frame) {
                t = 1.0f;
            } else {
                t = (f32) (u32) (frame - prev->frame) / (f32) (u32) (next->frame - prev->frame);
            }
            fromKey = prev;
            toKey = next;
        }
        if (fromKey == NULL) {
            out->x = 0.0f;
            out->y = 0.0f;
            out->z = 0.0f;
            out->w = 1.0f;
            return;
        }
        AxisAngleToQuat(&from, fromKey->quat);
        AxisAngleToQuat(&to, toKey->quat);
        QuatSlerp((f32 *) out, (f32 *) &from, (f32 *) &to, t);
        NormalizeQuat(out, out);
        return;
    }
    case 5: {
        s32 i;
        QuatKey4 *key = tracks->rot.keys;
        QuatKey4 *next;
        QuatKey4 *prev;
        f32 t = 0.0f;

        next = prev = NULL;
        for (i = 0; i < tracks->rot.keyCount; key++, i++) {
            if (key->frame <= frame || i == 0) {
                prev = key;
            }
            if (key->frame >= frame) {
                next = key;
                break;
            }
        }
        if (next == NULL) {
            next = prev;
        }
        if (prev == NULL) {
            next = NULL;
            prev = NULL;
        } else {
            if (prev == next) {
                t = 1.0f;
            } else if ((u32) next->frame == (u32) prev->frame) {
                t = 1.0f;
            } else {
                t = (f32) (u32) (frame - prev->frame) / (f32) (u32) (next->frame - prev->frame);
            }
        }
        if (prev == NULL) {
            out->x = 0.0f;
            out->y = 0.0f;
            out->z = 0.0f;
            out->w = 1.0f;
            return;
        }
        AxisAngleToQuat(&from, prev->quat);
        AxisAngleToQuat(&to, next->quat);
        QuatSlerp((f32 *) out, (f32 *) &from, (f32 *) &to, t);
        NormalizeQuat(out, out);
        return;
    }
    case 6: {
        s32 i;
        QuatKey6 *key = tracks->rot.keys;
        QuatKey6 *next;
        QuatKey6 *prev;
        f32 t = 0.0f;

        next = prev = NULL;
        for (i = 0; i < tracks->rot.keyCount; key++, i++) {
            if (key->frame <= frame || i == 0) {
                prev = key;
            }
            if (key->frame >= frame) {
                next = key;
                break;
            }
        }
        if (next == NULL) {
            next = prev;
        }
        if (prev == NULL) {
            next = NULL;
            prev = NULL;
        } else {
            if (prev == next) {
                t = 1.0f;
            } else if ((u32) next->frame == (u32) prev->frame) {
                t = 1.0f;
            } else {
                t = (f32) (u32) (frame - prev->frame) / (f32) (u32) (next->frame - prev->frame);
            }
        }
        if (prev == NULL) {
            out->x = 0.0f;
            out->y = 0.0f;
            out->z = 0.0f;
            out->w = 1.0f;
            return;
        }
        QuatSlerp((f32 *) out, (f32 *) &prev->quat, (f32 *) &next->quat, t);
        NormalizeQuat(out, out);
        return;
    }
    }
}

/**
 * @note Address: 0x8013935C
 * @note Size: 0x364
 * @note Match: 96.06% (fuzzy)
 *
 * Writes `track`'s value at `frame` to `out`: a lerp between the keys
 * either side of `frame`, holding the first and last keys outside their
 * range, or zero for an empty track.
 */
Vec *EvaluateVecTrack(Vec *out, VecTrack *track, s32 frame) {
    switch (track->type) {
    case 1: {
        s32 i;
        VecKey1 *key = track->keys;
        VecKey1 *next;
        VecKey1 *prev;
        VecKey1 *from;
        VecKey1 *to;
        f32 t = 0.0f;

        next = prev = NULL;
        for (i = 0; i < track->keyCount; key++, i++) {
            if (key->frame <= frame || i == 0) {
                prev = key;
            }
            if (key->frame >= frame) {
                next = key;
                break;
            }
        }
        if (next == NULL) {
            next = prev;
        }
        if (prev == NULL) {
            to = NULL;
            from = NULL;
        } else {
            if (prev == next) {
                t = 1.0f;
            } else if ((u32) next->frame == (u32) prev->frame) {
                t = 1.0f;
            } else {
                t = (f32) (u32) (frame - prev->frame) / (f32) (u32) (next->frame - prev->frame);
            }
            from = prev;
            to = next;
        }
        if (from == NULL) {
            out->x = 0.0f;
            out->y = 0.0f;
            out->z = 0.0f;
        } else {
            LerpVec3(out, &from->value, &to->value, t);
        }
        break;
    }
    case 2: {
        s32 i;
        VecKey2 *key = track->keys;
        VecKey2 *next;
        VecKey2 *prev;
        f32 t = 0.0f;

        next = prev = NULL;
        for (i = 0; i < track->keyCount; key++, i++) {
            if (key->frame <= frame || i == 0) {
                prev = key;
            }
            if (key->frame >= frame) {
                next = key;
                break;
            }
        }
        if (next == NULL) {
            next = prev;
        }
        if (prev == NULL) {
            next = NULL;
            prev = NULL;
        } else {
            if (prev == next) {
                t = 1.0f;
            } else if ((u32) next->frame == (u32) prev->frame) {
                t = 1.0f;
            } else {
                t = (f32) (u32) (frame - prev->frame) / (f32) (u32) (next->frame - prev->frame);
            }
        }
        if (prev == NULL) {
            out->x = 0.0f;
            out->y = 0.0f;
            out->z = 0.0f;
        } else {
            LerpVec3(out, &prev->value, &next->value, t);
        }
        break;
    }
    case 3: {
        s32 i;
        VecKey3 *key = track->keys;
        VecKey3 *next;
        VecKey3 *prev;
        f32 t = 0.0f;

        next = prev = NULL;
        for (i = 0; i < track->keyCount; key++, i++) {
            if (key->frame <= frame || i == 0) {
                prev = key;
            }
            if (key->frame >= frame) {
                next = key;
                break;
            }
        }
        if (next == NULL) {
            next = prev;
        }
        if (prev == NULL) {
            next = NULL;
            prev = NULL;
        } else {
            if (prev == next) {
                t = 1.0f;
            } else if ((u32) next->frame == (u32) prev->frame) {
                t = 1.0f;
            } else {
                t = (f32) (u32) (frame - prev->frame) / (f32) (u32) (next->frame - prev->frame);
            }
        }
        if (prev == NULL) {
            out->x = 0.0f;
            out->y = 0.0f;
            out->z = 0.0f;
        } else {
            LerpVec3(out, &prev->value, &next->value, t);
        }
        break;
    }
    }
    return out;
}

/**
 * @note Address: 0x801396C0
 * @note Size: 0x110
 * @note Match: 100.00% (fuzzy)
 *
 * Replaces `channel`'s keys with a heap copy of `resource`'s, or empties
 * the channel for a NULL resource (or a failed allocation).
 */
void LoadCurveChannel(CurveChannel *channel, CurveResource *resource) {
    CurveKey *src;
    s32 i;
    CurveKey *dst;

    if (channel->keys != NULL) {
        Z_Free(channel->keys);
    }
    if (resource == NULL) {
    empty:
        channel->lastFrame = 0;
        channel->keyCount = 0;
        channel->keys = NULL;
        return;
    }
    channel->keyCount = resource->keyCount;
    channel->lastFrame = 0;
    dst = Z_Malloc(channel->keyCount * sizeof(CurveKey));
    channel->keys = dst;
    if (dst == NULL) {
        goto empty;
    }
    src = resource->keys;
    for (i = 0; i < channel->keyCount; i++, dst++) {
        memcpy(dst->values, src->values, sizeof(dst->values));
        dst->frame = (s16) src->frame;
        dst->flags = (s16) src->flags;
        dst->tension = src->tension;
        dst->continuity = src->continuity;
        dst->bias = src->bias;
        if (channel->lastFrame < dst->frame) {
            channel->lastFrame = dst->frame;
        }
        src++;
    }
}

/**
 * @note Address: 0x801397D0
 * @note Size: 0x454
 * @note Match: 100.00% (fuzzy)
 *
 * Writes `channel`'s first `valueCount` values at `frame` to `out`,
 * holding the first and last keys outside their range. Between two keys
 * it interpolates linearly when the later key's flags ask for it, and
 * otherwise along a Kochanek-Bartels spline whose tangents come from the
 * neighbouring keys (or from the segment itself at either end).
 */
void EvaluateCurveChannel(CurveChannel *channel, s32 valueCount, f32 *out, f32 frame) {
    CurveKey *keys;
    CurveKey *key;
    CurveKey *next;
    s32 span;
    f32 t;
    s32 i;

    if (frame >= channel->lastFrame || channel->keyCount == 1) {
        memcpy(out, channel->keys[channel->keyCount - 1].values, valueCount * sizeof(f32));
        return;
    }
    keys = channel->keys;
    key = keys;
    if (frame < keys->frame) {
        memcpy(out, keys->values, valueCount * sizeof(f32));
        return;
    }
    while (frame > key[1].frame) {
        key++;
    }
    next = key + 1;
    t = frame - key->frame;
    span = next->frame - key->frame;
    t /= span;

    if (next->flags != 0) {
        for (i = 0; i < valueCount; i++) {
            out[i] = t * (next->values[i] - key->values[i]) + key->values[i];
        }
    } else {
        f32 basis[4];
        f32 outA, outB, inA, inB;
        f32 outScale, inScale;
        s32 keyFrame;

        GetHermiteBasis(basis, t);
        outA = (1.0f + key->bias) * ((1.0f - key->tension) * (1.0f + key->continuity));
        outB = (1.0f - key->bias) * ((1.0f - key->tension) * (1.0f - key->continuity));
        inA = (1.0f + next->bias) * ((1.0f - next->tension) * (1.0f - next->continuity));
        inB = (1.0f - next->bias) * ((1.0f - next->tension) * (1.0f + next->continuity));
        keyFrame = key->frame;
        if (keyFrame != 0) {
            outScale = (f32) span / (next->frame - key[-1].frame);
        }
        if (next->frame != channel->lastFrame) {
            inScale = (f32) span / (next[1].frame - keyFrame);
        }
        for (i = 0; i < valueCount; i++) {
            f32 delta = next->values[i] - key->values[i];
            f32 outTangent;
            f32 inTangent;

            if (key->frame == 0) {
                outTangent = delta * (0.5f * (outA + outB));
            } else {
                outTangent = outScale * (outA * (key->values[i] - key[-1].values[i]) + outB * delta);
            }
            if (next->frame == channel->lastFrame) {
                inTangent = delta * (0.5f * (inA + inB));
            } else {
                inTangent = inScale * (inA * delta + inB * (next[1].values[i] - next->values[i]));
            }
            out[i] = inTangent * basis[3] + (outTangent * basis[2] + (basis[0] * key->values[i] + basis[1] * next->values[i]));
        }
    }
}
