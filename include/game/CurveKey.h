#ifndef GAME_CURVEKEY_H
#define GAME_CURVEKEY_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/QuatToMtx44.h"
#include "game/QuatSplineKey.h"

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

/* A track of Vec keys. `type` selects the key layout (1-3 below); each
 * key starts with its frame. */
typedef struct VecTrack {
    u16 keyCount;
    u16 type;
    void *keys;
} VecTrack;

typedef struct VecKey1 {
    s32 frame;
    Vec value;
} VecKey1; /* size 0x10 */

typedef struct VecKey2 {
    s32 frame;
    s32 flags;      /* 0x04 */
    Vec value;      /* 0x08 */
    f32 spline[6];  /* 0x14 */
} VecKey2; /* size 0x2C */

/* VecKey2 as a curve file stores it (BuildTrackKeys expands it): the flags
 * come last. */
typedef struct VecKey2File {
    s32 frame;
    Vec value;      /* 0x04 */
    f32 spline[6];  /* 0x10 */
    s32 flags;      /* 0x28 */
} VecKey2File; /* size 0x2C */

typedef struct VecKey3 {
    s32 frame;
    f32 tangent[3]; /* 0x04 */
    Vec value;      /* 0x10 */
    f32 spline[2];  /* 0x1C */
} VecKey3; /* size 0x24 */

/* VecKey3 as a curve file stores it (BuildTrackKeys expands it): the value
 * comes first. */
typedef struct VecKey3File {
    s32 frame;
    Vec value;      /* 0x04 */
    f32 tangent[3]; /* 0x10 */
    f32 spline[2];  /* 0x1C */
} VecKey3File; /* size 0x24 */

/* QuatSplineKey as a curve file stores it (BuildTrackKeys expands it): the
 * rotation comes before the spline shape. */
typedef struct QuatSplineKeyFile {
    s32 frame;
    Vec axis;       /* 0x04 */
    f32 angle;      /* 0x10 */
    f32 tension;    /* 0x14 */
    f32 continuity; /* 0x18 */
    f32 bias;       /* 0x1C */
    f32 unk50;      /* 0x20 */
    f32 unk54;      /* 0x24 */
} QuatSplineKeyFile; /* size 0x28 */

/* A track of rotation keys. `type` selects the key layout (4-6 below); each
 * key starts with its frame. */
typedef struct QuatTrack {
    u16 keyCount;
    u16 type;
    void *keys;
} QuatTrack;

typedef struct QuatKey4 { /* types 4 and 5 */
    s32 frame;
    AxisAngle rot; /* 0x04 */
} QuatKey4; /* size 0x14 */

/* Type 6 keys are QuatSplineKeys. */

/* A track as a script stores it: the key layout, the key count, then that
 * many keys in their file layout, which BuildTrackKeys converts. */
typedef struct TrackFile {
    s32 type;     /* 0x0 */
    s32 keyCount; /* 0x4 */
} TrackFile;

/* A node's scripted motion: a position track and a rotation track. */
typedef struct MotionTracks {
    VecTrack pos;  /* 0x0 */
    QuatTrack rot; /* 0x8 */
} MotionTracks;

Vec *EvaluateVecTrack(Vec *out, VecTrack *track, s32 frame);
u32 GetVecTrackLastFrame(VecTrack *track);
u32 GetQuatTrackLastFrame(MotionTracks *tracks);
void EvaluateQuatTrack(Quaternion *out, MotionTracks *tracks, s32 frame);
void *BuildTrackKeys(s32 count, s32 type, void *src);
void SetMotionPosTrack(MotionTracks *tracks, TrackFile *src);
void SetMotionRotTrack(MotionTracks *tracks, TrackFile *src);
void LoadCurveChannel(CurveChannel *channel, CurveResource *resource);
void EvaluateCurveChannel(CurveChannel *channel, s32 valueCount, f32 *out, f32 frame);
f32 EvaluatePackedCurve(PackedCurveKey *keys, s32 keyCount, f32 seconds);

#endif
