#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/BlizzardMonster.h"
#include "doom/z_zone.h"
#include "game/CurveKey.h"
#include "game/CurveChannel.h"
#include "game/CurveTracks.h"
#include "game/EvaluatePackedCurve.h"
#include "game/GetVecTrackLastFrame.h"
#include "game/QuatSplineKey.h"
#include "game/QuatMath.h"
#include "game/NormalizeQuat.h"
#include "game/Vec3Math.h"
#include "game/QuatToMtx44.h"
#include <dolphin/mtx.h>
#include "game/AlignedQuaternion.h"
#include "game/PsVec.h"
#include "game/QuatExpLog.h"
#include "game/QuatInvert.h"
#include "game/fabsf.h"
#include "game/QuatSlerp.h"
#include <string.h>
#include "game/CatmullRomSpline.h"
#include "game/NormalizeVec2InPlace.h"

/* Finds the keys either side of `frame` (the first and last hold outside
 * their range) and how far `frame` is between them; both keys are
 * NULL for an empty track. Each key type has its own copy, inlined. */
static inline f32 FindVecKey1Pair(VecKey1 *keys, s32 count, s32 frame, VecKey1 **from, VecKey1 **to) {
    VecKey1 *key = keys;
    VecKey1 *prev;
    VecKey1 *next;
    s32 i;
    f32 t = 0.0f;

    prev = NULL;
    next = NULL;
    for (i = 0; i < count; key++, i++) {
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
        *to = NULL;
        *from = NULL;
    } else {
        if (prev == next) {
            t = 1.0f;
        } else {
            s32 prevFrame = prev->frame;
            s32 nextFrame = next->frame;

            if (prevFrame == (u32) nextFrame) {
                t = 1.0f;
            } else {
                t = (u32) (frame - prevFrame) / (f32) (u32) (nextFrame - prevFrame);
            }
        }
        *from = prev;
        *to = next;
    }
    return t;
}

/* FindVecKey1Pair for VecKey2 keys. */
static inline f32 FindVecKey2Pair(VecKey2 *keys, s32 count, s32 frame, VecKey2 **from, VecKey2 **to) {
    VecKey2 *key = keys;
    VecKey2 *prev;
    VecKey2 *next;
    s32 i;
    f32 t = 0.0f;

    prev = NULL;
    next = NULL;
    for (i = 0; i < count; key++, i++) {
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
        prev = next = NULL;
    } else {
        if (prev == next) {
            t = 1.0f;
        } else {
            s32 prevFrame = prev->frame;
            s32 nextFrame = next->frame;

            if (prevFrame == (u32) nextFrame) {
                t = 1.0f;
            } else {
                t = (u32) (frame - prevFrame) / (f32) (u32) (nextFrame - prevFrame);
            }
        }
    }
    *from = prev;
    *to = next;
    return t;
}

/* FindVecKey1Pair for VecKey3 keys. */
static inline f32 FindVecKey3Pair(VecKey3 *keys, s32 count, s32 frame, VecKey3 **from, VecKey3 **to) {
    VecKey3 *key = keys;
    VecKey3 *prev;
    VecKey3 *next;
    s32 i;
    f32 t = 0.0f;

    prev = NULL;
    next = NULL;
    for (i = 0; i < count; key++, i++) {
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
        prev = next = NULL;
    } else {
        if (prev == next) {
            t = 1.0f;
        } else {
            s32 prevFrame = prev->frame;
            s32 nextFrame = next->frame;

            if (prevFrame == (u32) nextFrame) {
                t = 1.0f;
            } else {
                t = (u32) (frame - prevFrame) / (f32) (u32) (nextFrame - prevFrame);
            }
        }
    }
    *from = prev;
    *to = next;
    return t;
}

/* FindVecKey1Pair for QuatKey4 keys. */
static inline f32 FindQuatKey4Pair(QuatKey4 *keys, s32 count, s32 frame, QuatKey4 **from, QuatKey4 **to) {
    QuatKey4 *key = keys;
    QuatKey4 *prev;
    QuatKey4 *next;
    s32 i;
    f32 t = 0.0f;

    prev = NULL;
    next = NULL;
    for (i = 0; i < count; key++, i++) {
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
        *to = NULL;
        *from = NULL;
    } else {
        if (prev == next) {
            t = 1.0f;
        } else {
            s32 prevFrame = prev->frame;
            s32 nextFrame = next->frame;

            if (prevFrame == (u32) nextFrame) {
                t = 1.0f;
            } else {
                t = (u32) (frame - prevFrame) / (f32) (u32) (nextFrame - prevFrame);
            }
        }
        *from = prev;
        *to = next;
    }
    return t;
}

/* FindVecKey1Pair for the QuatKey4 keys of a type 5 track. */
static inline f32 FindQuatKey5Pair(QuatKey4 *keys, s32 count, s32 frame, QuatKey4 **from, QuatKey4 **to) {
    QuatKey4 *key = keys;
    QuatKey4 *prev;
    QuatKey4 *next;
    s32 i;
    f32 t = 0.0f;

    prev = NULL;
    next = NULL;
    for (i = 0; i < count; key++, i++) {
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
        prev = next = NULL;
    } else {
        if (prev == next) {
            t = 1.0f;
        } else {
            s32 prevFrame = prev->frame;
            s32 nextFrame = next->frame;

            if (prevFrame == (u32) nextFrame) {
                t = 1.0f;
            } else {
                t = (u32) (frame - prevFrame) / (f32) (u32) (nextFrame - prevFrame);
            }
        }
    }
    *from = prev;
    *to = next;
    return t;
}

/* FindVecKey1Pair for QuatSplineKey keys. */
static inline f32 FindQuatSplineKeyPair(QuatSplineKey *keys, s32 count, s32 frame, QuatSplineKey **from, QuatSplineKey **to) {
    QuatSplineKey *key = keys;
    QuatSplineKey *prev;
    QuatSplineKey *next;
    s32 i;
    f32 t = 0.0f;

    prev = NULL;
    next = NULL;
    for (i = 0; i < count; key++, i++) {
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
        prev = next = NULL;
    } else {
        if (prev == next) {
            t = 1.0f;
        } else {
            s32 prevFrame = prev->frame;
            s32 nextFrame = next->frame;

            if (prevFrame == (u32) nextFrame) {
                t = 1.0f;
            } else {
                t = (u32) (frame - prevFrame) / (f32) (u32) (nextFrame - prevFrame);
            }
        }
    }
    *from = prev;
    *to = next;
    return t;
}

/**
 * @note Address: 0x8013935C
 * @note Size: 0x364
 * @note Match: 100%
 *
 * Writes `track`'s value at `frame` to `out`: a lerp between the keys
 * either side of `frame`, holding the first and last keys outside their
 * range, or zero for an empty track. The key search is an inline helper
 * per key type (see EvaluateQuatTrack).
 */
Vec *EvaluateVecTrack(Vec *out, VecTrack *track, s32 frame) {
    switch (track->type) {
    case 1: {
        VecKey1 *from;
        VecKey1 *to;
        f32 t = FindVecKey1Pair(track->keys, track->keyCount, frame, &from, &to);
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
        VecKey2 *next;
        VecKey2 *prev;
        f32 t = FindVecKey2Pair(track->keys, track->keyCount, frame, &prev, &next);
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
        VecKey3 *next;
        VecKey3 *prev;
        f32 t = FindVecKey3Pair(track->keys, track->keyCount, frame, &prev, &next);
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
 * @note Address: 0x80138F60
 * @note Size: 0x3FC
 * @note Match: 100%
 *
 * Writes the rotation of `tracks` at `frame` to `out`: the keys either side
 * of the frame are turned into quaternions (from an axis and angle for
 * types 4 and 5, as they are for type 6) and slerped, holding the first and
 * last keys outside their range, or the identity for an empty track.
 *
 * The key search is an inline helper per key type: retail's zero copies
 * and register use come from inlining it.
 */
void EvaluateQuatTrack(Quaternion *out, MotionTracks *tracks, s32 frame) {
    AlignedQuaternion from;
    AlignedQuaternion to;

    switch (tracks->rot.type) {
    case 4: {
        QuatKey4 *fromKey;
        QuatKey4 *toKey;
        f32 t = FindQuatKey4Pair(tracks->rot.keys, tracks->rot.keyCount, frame, &fromKey, &toKey);
        if (fromKey == NULL) {
            out->x = out->y = out->z = 0.0f;
            out->w = 1.0f;
            return;
        }
        AxisAngleToQuat(&from, &fromKey->rot);
        AxisAngleToQuat(&to, &toKey->rot);
        QuatSlerp(out, &from, &to, t);
        NormalizeQuat(out, out);
        return;
    }
    case 5: {
        QuatKey4 *next;
        QuatKey4 *prev;
        f32 t = FindQuatKey5Pair(tracks->rot.keys, tracks->rot.keyCount, frame, &prev, &next);
        if (prev == NULL) {
            out->x = out->y = out->z = 0.0f;
            out->w = 1.0f;
            return;
        }
        AxisAngleToQuat(&from, &prev->rot);
        AxisAngleToQuat(&to, &next->rot);
        QuatSlerp(out, &from, &to, t);
        NormalizeQuat(out, out);
        return;
    }
    case 6: {
        QuatSplineKey *next;
        QuatSplineKey *prev;
        f32 t = FindQuatSplineKeyPair(tracks->rot.keys, tracks->rot.keyCount, frame, &prev, &next);
        if (prev == NULL) {
            out->x = out->y = out->z = 0.0f;
            out->w = 1.0f;
            return;
        }
        QuatSlerp(out, &prev->rotation, &next->rotation, t);
        NormalizeQuat(out, out);
        return;
    }
    }
}

/**
 * @note Address: 0x80138B30
 * @note Size: 0x430
 * @note Match: 95.64% (fuzzy) 34 (objcmp) 34 (rawdiff)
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
 * NonMatching: float register numbering in the weights (retail divides
 * straight into prevScale's register), and retail copies `to` from `next` with
 * all four words loaded before any is stored.
 */
void ComputeQuatSplineTangents(QuatSplineKey *prev, QuatSplineKey *key, QuatSplineKey *next) {
    AlignedQuaternion prevLog;
    AlignedQuaternion nextLog;
    Quaternion from;
    Quaternion to;
    AlignedQuaternion tangentOutMix;
    AlignedQuaternion tangentInMix;
    f32 prevScale;
    f32 oneMinusContinuity;
    f32 nextScale;

    if (prev != NULL) {
        if (key->angle > 6.2831755f) {
            VecToQuatW1(&prevLog, &key->axis);
            QuatLog(&prevLog, &prevLog);
        } else {
            from = prev->rotation;
            if (DotQuat(&from, &key->rotation) < 0.0f) {
                from.x = -from.x;
                from.y = -from.y;
                from.z = -from.z;
                from.w = -from.w;
            }
            QuatMultiply(&prevLog, QuatInvert(&from), &key->rotation);
            QuatLog(&prevLog, &prevLog);
        }
    }
    if (next != NULL) {
        if (next->angle > 6.2831755f) {
            VecToQuatW1(&nextLog, &next->axis);
            QuatLog(&nextLog, &nextLog);
        } else {
            to = next->rotation;
            if (DotQuat(&to, &key->rotation) < 0.0f) {
                to.x = -to.x;
                to.y = -to.y;
                to.z = -to.z;
                to.w = -to.w;
            }
            from = key->rotation;
            QuatMultiply(&nextLog, QuatInvert(&from), &to);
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
        f32 span = 0.5f * (next->frame - prev->frame);
        f32 before = (key->frame - prev->frame) / span;
        f32 after = (next->frame - key->frame) / span;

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
        f32 prevWeightOut = -((prevScale * (outBase * onePlusBias)) - 1.0f) / 2.0f;
        f32 nextWeightOut = ((nextScale * (outBase * oneMinusBias)) - 1.0f) / 2.0f;
        f32 nextWeightIn = nextScale * (inBase * onePlusBias) / 2.0f;
        f32 prevWeightIn = prevScale * (-inBase * oneMinusBias) / 2.0f;

        tangentOutMix.x = nextWeightIn * prevLog.x + nextWeightOut * nextLog.x;
        tangentOutMix.y = nextWeightIn * prevLog.y + nextWeightOut * nextLog.y;
        tangentOutMix.z = nextWeightIn * prevLog.z + nextWeightOut * nextLog.z;
        tangentOutMix.w = nextWeightIn * prevLog.w + nextWeightOut * nextLog.w;
        tangentInMix.x = prevWeightOut * prevLog.x + prevWeightIn * nextLog.x;
        tangentInMix.y = prevWeightOut * prevLog.y + prevWeightIn * nextLog.y;
        tangentInMix.z = prevWeightOut * prevLog.z + prevWeightIn * nextLog.z;
        tangentInMix.w = prevWeightOut * prevLog.w + prevWeightIn * nextLog.w;
    }
    QuatExp(&tangentOutMix, &tangentOutMix);
    QuatExp(&tangentInMix, &tangentInMix);
    QuatMultiply(&key->tangentOut, &key->rotation, &tangentOutMix);
    QuatMultiply(&key->tangentIn, &key->rotation, &tangentInMix);
}

/**
 * @note Address: 0x80138024
 * @note Size: 0xB0C
 * @note Match: 100%
 *
 * A struct-repacking allocator: given a source array `arg2` of `arg0`
 * elements, allocates (via Z_Malloc) and fills a NEW array whose
 * per-element layout depends on `arg1` (a "kind" selector, 1-6), copying
 * fields from each source element into the new element - sometimes
 * straight positional copies (case 1: identical 0x10-byte layout), other
 * times real field permutations (cases 2/3/5/6 reorder several fields
 * relative to the source).
 * The main copy loops are genuinely unrolled by 8 (cases 1/4/5/6) or 2
 * (cases 2/3) in retail's own disasm - matches the known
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
 * The cases are in retail's order (1, 4, 2, 5, 3, 6: position and
 * rotation layouts alternating); MWCC lays the switch out in source order.
 *
 * Cases 1, 2, 4, 5 and 6 index the destination and advance `src` itself,
 * as retail does (it keeps the source in its argument register and
 * recomputes the destination from the index after the unrolled part).
 */
void *BuildTrackKeys(s32 count, s32 kind, void *src) {
    switch (kind) {
    case 1: {
        VecKey1 *dst = Z_Malloc(count * sizeof(VecKey1));
        s32 i;

        if (dst != NULL) {
            for (i = 0; i < count; i++) {
                dst[i].frame = ((VecKey1 *) src)->frame;
                dst[i].value.x = ((VecKey1 *) src)->value.x;
                dst[i].value.y = ((VecKey1 *) src)->value.y;
                dst[i].value.z = ((VecKey1 *) src)->value.z;
                src = (VecKey1 *) src + 1;
            }
        }
        return dst;
    }

    case 4: {
        void *dst = Z_Malloc(count * sizeof(QuatKey4));
        QuatKey4 *d;
        s32 i;

        if (dst != NULL) {
            d = dst;
            for (i = 0; i < count; i++) {
                d[i].frame = ((QuatKey4 *) src)->frame;
                d[i].rot.axis.x = ((QuatKey4 *) src)->rot.axis.x;
                d[i].rot.axis.y = ((QuatKey4 *) src)->rot.axis.y;
                d[i].rot.axis.z = ((QuatKey4 *) src)->rot.axis.z;
                d[i].rot.angle = ((QuatKey4 *) src)->rot.angle;
                src = (QuatKey4 *) src + 1;
            }
        }
        return dst;
    }

    case 2: {
        VecKey2 *dst = Z_Malloc(count * sizeof(VecKey2));
        s32 i;

        if (dst != NULL) {
            for (i = 0; i < count; i++) {
                dst[i].frame = ((VecKey2File *) src)->frame;
                dst[i].value.x = ((VecKey2File *) src)->value.x;
                dst[i].value.y = ((VecKey2File *) src)->value.y;
                dst[i].value.z = ((VecKey2File *) src)->value.z;
                dst[i].spline[0] = ((VecKey2File *) src)->spline[0];
                dst[i].spline[1] = ((VecKey2File *) src)->spline[1];
                dst[i].spline[2] = ((VecKey2File *) src)->spline[2];
                dst[i].spline[3] = ((VecKey2File *) src)->spline[3];
                dst[i].spline[4] = ((VecKey2File *) src)->spline[4];
                dst[i].spline[5] = ((VecKey2File *) src)->spline[5];
                dst[i].flags = ((VecKey2File *) src)->flags;
                src = (VecKey2File *) src + 1;
            }
        }
        return dst;
    }

    case 5: {
        void *dst = Z_Malloc(count * sizeof(QuatKey4));
        QuatKey4 *d;
        s32 i;

        if (dst != NULL) {
            d = dst;
            for (i = 0; i < count; i++) {
                d[i].frame = ((QuatKey4 *) src)->frame;
                d[i].rot.axis.x = ((QuatKey4 *) src)->rot.axis.x;
                d[i].rot.axis.y = ((QuatKey4 *) src)->rot.axis.y;
                d[i].rot.axis.z = ((QuatKey4 *) src)->rot.axis.z;
                d[i].rot.angle = ((QuatKey4 *) src)->rot.angle;
                src = (QuatKey4 *) src + 1;
            }
        }
        return dst;
    }

    case 3: {
        void *dst = Z_Malloc(count * sizeof(VecKey3));
        VecKey3 *d;
        s32 i;

        if (dst != NULL) {
            d = dst;
            for (i = 0; i < count; i++) {
                d->frame = ((VecKey3File *) src)->frame;
                d->value.x = ((VecKey3File *) src)->value.x;
                d->value.y = ((VecKey3File *) src)->value.y;
                d->value.z = ((VecKey3File *) src)->value.z;
                d->tangent[0] = ((VecKey3File *) src)->tangent[0];
                d->tangent[1] = ((VecKey3File *) src)->tangent[1];
                d->tangent[2] = ((VecKey3File *) src)->tangent[2];
                d->spline[0] = ((VecKey3File *) src)->spline[0];
                d->spline[1] = ((VecKey3File *) src)->spline[1];
                src = (VecKey3File *) src + 1;
                d++;
            }
        }
        return dst;
    }

    case 6: {
        QuatSplineKey *dst = Z_Malloc(count * sizeof(QuatSplineKey));

        if (dst != NULL) {
            s32 i;

            for (i = 0; i < count; i++) {
                dst[i].frame = ((QuatSplineKeyFile *) src)->frame;
                dst[i].axis.x = ((QuatSplineKeyFile *) src)->axis.x;
                dst[i].axis.y = ((QuatSplineKeyFile *) src)->axis.y;
                dst[i].axis.z = ((QuatSplineKeyFile *) src)->axis.z;
                dst[i].angle = ((QuatSplineKeyFile *) src)->angle;
                dst[i].tension = ((QuatSplineKeyFile *) src)->tension;
                dst[i].continuity = ((QuatSplineKeyFile *) src)->continuity;
                dst[i].bias = ((QuatSplineKeyFile *) src)->bias;
                dst[i].unk50 = ((QuatSplineKeyFile *) src)->unk50;
                dst[i].unk54 = ((QuatSplineKeyFile *) src)->unk54;
                src = (QuatSplineKeyFile *) src + 1;
            }

            if (count >= 2) {
                f32 angle = dst[0].angle;
                s32 i;
                QuatSplineKey *prev;
                QuatSplineKey *cur;
                AxisAngle axisAngle;

                if (angle < 0.0f) {
                    dst[0].angle = -angle;
                    dst[0].axis.x = -dst[0].axis.x;
                    dst[0].axis.y = -dst[0].axis.y;
                    dst[0].axis.z = -dst[0].axis.z;
                }
                NormalizeVec3Into(&axisAngle.axis, &dst[0].axis);
                axisAngle.angle = dst[0].angle;
                AxisAngleToQuat(&dst[0].rotation, &axisAngle);

                cur = &dst[1];
                for (i = 1; i < count; i++) {
                    f32 curAngle = cur->angle;
                    AxisAngle curAxisAngle;

                    prev = &dst[i - 1];

                    if (curAngle < 0.0f) {
                        cur->angle = -curAngle;
                        cur->axis.x = -cur->axis.x;
                        cur->axis.y = -cur->axis.y;
                        cur->axis.z = -cur->axis.z;
                    }
                    NormalizeVec3Into(&curAxisAngle.axis, &cur->axis);
                    curAxisAngle.angle = cur->angle;
                    AxisAngleToQuat(&cur->rotation, &curAxisAngle);
                    if (prev != NULL) {
                        QuatMultiply(&cur->rotation, &prev->rotation, &cur->rotation);
                    }
                    cur++;
                }

                ComputeQuatSplineTangents(NULL, &dst[0], &dst[1]);
                {
                    QuatSplineKey *mid = &dst[1];
                    s32 j = 1;
                    while (j < count - 1) {
                        ComputeQuatSplineTangents(&dst[j - 1], mid, &dst[j + 1]);
                        mid++;
                        j++;
                    }
                    ComputeQuatSplineTangents(&dst[j - 2], &dst[j - 1], NULL);
                }
            }
        }
        return dst;
    }

    default:
        return NULL;
    }
}
