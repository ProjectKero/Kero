#ifndef GAME_CURVEKEY_H
#define GAME_CURVEKEY_H

#include <dolphin/types.h>

/* One keyframe of an animation curve. fn_801397D0 interpolates up to six
 * values between the keys around the current frame. */
typedef struct CurveKey {
    f32 values[6]; /* 0x00 */
    s32 frame;     /* 0x18 */
    u32 flags;     /* 0x1C */
    u8 unk20[0xC]; /* 0x20 */
} CurveKey;

/* One animated channel: its keys, sorted by frame. */
typedef struct CurveChannel {
    s16 keyCount;  /* 0x0 */
    s16 lastFrame; /* 0x2: frame of keys[keyCount - 1] */
    CurveKey *keys; /* 0x4 */
} CurveChannel;

#endif
