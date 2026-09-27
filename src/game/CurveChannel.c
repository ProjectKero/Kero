#include <dolphin/types.h>
#include <string.h>
#include "game/CurveKey.h"
#include "game/HermiteBasis.h"
#include "game/GameHeap.h"
#include "game/fn_80140B1C.h"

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
            fn_80140B1C(out, &from->value, &to->value, t);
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
            fn_80140B1C(out, &prev->value, &next->value, t);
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
            fn_80140B1C(out, &prev->value, &next->value, t);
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
        GameHeapFree(channel->keys);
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
    dst = GameHeapAlloc(channel->keyCount * sizeof(CurveKey));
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
