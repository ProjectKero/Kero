#ifndef GAME_QUATSPLINEKEY_H
#define GAME_QUATSPLINEKEY_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* One key of a rotation spline (0x50 bytes): when it is, the Kochanek-Bartels
 * shape parameters, the rotation it is given as and the rotation itself, and
 * the two tangents ComputeQuatSplineTangents fills in. */
typedef struct QuatSplineKey {
    s32 time;             /* 0x00 */
    f32 tension;          /* 0x04 */
    f32 continuity;       /* 0x08 */
    f32 bias;             /* 0x0C */
    Vec axis;             /* 0x10: the rotation as an axis scaled by its angle... */
    f32 angle;            /* 0x1C: ...and a value above 2 pi marks a key given that way */
    Quaternion rotation;  /* 0x20 */
    Quaternion tangentOut; /* 0x30 */
    Quaternion tangentIn;  /* 0x40 */
    u8 pad50[0x10];       /* 0x50 */
} QuatSplineKey;

/* Fills in the key's tangents from its neighbours on the spline (either may be NULL). */
void ComputeQuatSplineTangents(QuatSplineKey *prev, QuatSplineKey *key, QuatSplineKey *next);

#endif
