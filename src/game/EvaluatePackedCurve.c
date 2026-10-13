#include <dolphin/types.h>
#include "game/CurveKey.h"
#include "game/CurveChannel.h"
#include "game/CurveTracks.h"
#include "game/EvaluatePackedCurve.h"
#include "game/GetVecTrackLastFrame.h"

/**
 * @note Address: 0x800A4B30
 * @note Size: 0x17C
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 1 (rawdiff)
 *
 * Evaluates a single-value curve given as up to 16 packed keys `seconds`
 * into its animation, expanding the keys into a CurveChannel on the stack
 * and sampling it at 30 frames per second.
 */
f32 EvaluatePackedCurve(PackedCurveKey *keys, s32 keyCount, f32 seconds) {
    f32 value;
    CurveChannel channel;
    CurveKey expanded[16];
    CurveKey *key;
    s32 i;

    channel.keyCount = keyCount;
    channel.lastFrame = keys[keyCount - 1].frame;
    key = expanded;
    channel.keys = key;
    for (i = keyCount; i > 0; i--) {
        key->values[0] = keys->value;
        key->frame = keys->frame;
        key->flags = keys->flags;
        key->tension = keys->tension;
        key->continuity = keys->continuity;
        key->bias = keys->bias;
        keys++;
        key++;
    }
    EvaluateCurveChannel(&channel, 1, &value, 30.0f * seconds);
    return value;
}
