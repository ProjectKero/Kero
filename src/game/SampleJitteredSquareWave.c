#include <dolphin/types.h>
#include "game/FloatSplitUtil.h"
#include "game/SampleJitteredSquareWave.h"

/* The classic integer noise hash, mapped to [0, 1). */
static inline f32 HashNoise(s32 n) {
    n = (n << 13) ^ n;
    return (f32) ((n * (n * n * 15731 + 789221) + 1376312589) & 0x7FFFFFFF) / 2147483648.0f;
}

/**
 * @note Address: 0x8013A270
 * @note Size: 0x264
 *
 * A square wave alternating between 0 and 1 once per unit of `x`.
 * `edgeJitter` moves each unit's edges by a per-unit random amount,
 * `skew` bends the position within a unit toward one end (shifting where
 * the wave flips), and `levelJitter` randomly lowers the high level and
 * raises the low one per unit.
 */
f32 SampleJitteredSquareWave(f32 x, f32 skew, f32 edgeJitter, f32 levelJitter) {
    s32 cell;
    s32 next;
    f32 phase;
    f32 value;

    phase = MaybeSplitFloatToInt(&cell, x);
    next = cell + 1;
    if (edgeJitter) {
        f32 start = edgeJitter * (HashNoise(cell * 17) - 0.5f);
        f32 end = edgeJitter * (HashNoise(next * 17) - 0.5f) + 1.0f;

        phase = (phase - start) / (end - start);
    }
    if (cell & 1) {
        cell++;
        next--;
        phase = 1.0f - phase;
    }
    if (skew < 0.0f) {
        f32 bend = skew * phase;

        phase = (phase + bend) / (1.0f + bend);
    } else if (skew > 0.0f) {
        phase /= skew * phase + (1.0f - skew);
    }
    if (phase < 0.5f) {
        value = 0.0f;
    } else {
        value = 1.0f;
    }
    if (levelJitter) {
        f32 high = 1.0f - 0.5f * (levelJitter * HashNoise(next * 97));
        f32 low = 0.5f * (levelJitter * HashNoise(cell * 97));

        value = value * (high - low) + low;
    }
    return value;
}
