#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/AlignedQuaternion.h"
#include "game/PsVec.h"
#include "game/QuatExpLog.h"
#include "game/QuatInvert.h"
#include "game/QuatMath.h"
#include "game/QuatSplineKey.h"
#include "game/fabsf.h"

extern const f32 lbl_8029FE60;
extern const f32 lbl_8029FE64;
extern const f32 lbl_8029FE68;
extern const f32 lbl_8029FE6C;
extern const f32 lbl_8029FE70;

/**
 * @note Address: 0x80138B30
 * @note Size: 0x430
 * @note Match: 92.31% (fuzzy)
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
        if (key->angle > lbl_8029FE64) {
            VecToQuatW1(&prevLog, &key->axis);
            QuatLog(&prevLog, &prevLog);
        } else {
            nearer = prev->rotation;
            if (DotQuat(&nearer, &key->rotation) < lbl_8029FE60) {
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
        if (next->angle > lbl_8029FE64) {
            VecToQuatW1(&nextLog, &next->axis);
            QuatLog(&nextLog, &nextLog);
        } else {
            nearer = next->rotation;
            if (DotQuat(&nearer, &key->rotation) < lbl_8029FE60) {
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
    prevScale = lbl_8029FE68;
    nextScale = prevScale;
    oneMinusContinuity = prevScale - key->continuity;
    if (prev != NULL && next != NULL) {
        f32 continuityAbs = fabsf(key->continuity);
        f32 span = lbl_8029FE6C * (f32) (next->time - prev->time);
        f32 before = (f32) (key->time - prev->time) / span;
        f32 after = (f32) (next->time - key->time) / span;

        f32 beforeAdjust = -(continuityAbs * before - continuityAbs);
        f32 afterAdjust = -(continuityAbs * after - continuityAbs);

        prevScale = before + beforeAdjust;
        nextScale = after + afterAdjust;
    }
    {
        f32 halfTension = lbl_8029FE6C * (lbl_8029FE68 - key->tension);
        f32 oneMinusBias = lbl_8029FE68 - key->bias;
        f32 inBase = halfTension * (lbl_8029FE70 - oneMinusContinuity);
        f32 outBase = halfTension * oneMinusContinuity;
        f32 onePlusBias = lbl_8029FE70 - oneMinusBias;
        f32 nextWeightOut = ((nextScale * (outBase * oneMinusBias)) - lbl_8029FE68) * lbl_8029FE6C;
        f32 prevWeightIn = prevScale * (-inBase * oneMinusBias) * lbl_8029FE6C;
        f32 prevWeightOut = -((prevScale * (outBase * onePlusBias)) - lbl_8029FE68) * lbl_8029FE6C;
        f32 nextWeightIn = nextScale * (inBase * onePlusBias) * lbl_8029FE6C;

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
