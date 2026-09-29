#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/AlignedQuaternion.h"
#include "game/CurveKey.h"
#include "game/QuatMath.h"
#include "game/QuatSlerp.h"
#include "game/QuatToMtx44.h"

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
