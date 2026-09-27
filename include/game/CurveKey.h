#ifndef GAME_CURVEKEY_H
#define GAME_CURVEKEY_H

#include <dolphin/types.h>

/* One keyframe of an animation curve. EvaluateCurveChannel interpolates up
 * to six values between the keys around the current frame, along a
 * Kochanek-Bartels spline shaped by tension/continuity/bias (all zero, a
 * Catmull-Rom spline, in the game's data). */
typedef struct CurveKey {
    f32 values[6]; /* 0x00 */
    s32 frame;     /* 0x18 */
    s32 flags;     /* 0x1C: nonzero interpolates linearly from the previous key */
    f32 tension;    /* 0x20 */
    f32 continuity; /* 0x24 */
    f32 bias;       /* 0x28 */
} CurveKey;

/* One animated channel: its keys, sorted by frame. */
typedef struct CurveChannel {
    s16 keyCount;  /* 0x0 */
    s16 lastFrame; /* 0x2: frame of keys[keyCount - 1] */
    CurveKey *keys; /* 0x4 */
} CurveChannel;

/* A channel as stored in resource data: its key count, then the keys. */
typedef struct CurveResource {
    s32 keyCount;
    CurveKey keys[];
} CurveResource;

/* A single-value key in the packed form EvaluatePackedCurve expands. */
typedef struct PackedCurveKey {
    f32 value;      /* 0x00 */
    s16 frame;      /* 0x04 */
    s16 flags;      /* 0x06 */
    f32 tension;    /* 0x08 */
    f32 continuity; /* 0x0C */
    f32 bias;       /* 0x10 */
} PackedCurveKey;

void LoadCurveChannel(CurveChannel *channel, CurveResource *resource);
void EvaluateCurveChannel(CurveChannel *channel, s32 valueCount, f32 *out, f32 frame);
f32 EvaluatePackedCurve(PackedCurveKey *keys, s32 keyCount, f32 seconds);

#endif
