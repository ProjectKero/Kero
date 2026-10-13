#include <dolphin/types.h>
#include "game/FloatSplitUtil.h"
#include "game/HsvConversion.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/JitteredWaves.h"

/* Periodic waves over x, one half-period per unit, with the same set of
 * per-unit random perturbations: `edgeJitter` moves each unit's edges,
 * `skew` bends the position within a unit toward one end, and
 * `levelJitter` randomly lowers the high level and raises the low one. */

/* The classic integer noise hash, mapped to [0, 1). */
static inline f32 HashNoise(s32 n) {
    n = (n << 13) ^ n;
    return (f32) ((n * (n * n * 15731 + 789221) + 1376312589) & 0x7FFFFFFF) / 2147483648.0f;
}

/**
 * @note Address: 0x8013A270
 * @note Size: 0x264
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 17 (rawdiff)
 *
 * A square wave alternating between 0 and 1 each unit.
 */
f32 SampleJitteredSquareWave(f32 x, f32 skew, f32 edgeJitter, f32 levelJitter) {
    s32 cell;
    s32 next;
    f32 phase;
    f32 value;

    phase = SplitFloatToInt(&cell, x);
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
        f32 drop = 0.5f * (levelJitter * HashNoise(next * 97));

        /* levelJitter now holds the amount the low level is raised. */
        levelJitter = 0.5f * (levelJitter * HashNoise(cell * 97));
        value = value * ((1.0f - levelJitter) - drop) + levelJitter;
    }
    return value;
}

/**
 * @note Address: 0x80139F54
 * @note Size: 0x31C
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 14 (rawdiff)
 *
 * A triangle wave rising from 0 to 1 and back each two units.
 */
f32 SampleJitteredTriangleWave(f32 x, f32 skew, f32 edgeJitter, f32 levelJitter) {
    s32 cell;
    s32 next;
    f32 phase;

    phase = SplitFloatToInt(&cell, x);
    next = cell + 1;
    if (edgeJitter) {
        f32 start = edgeJitter * (HashNoise(cell * 17) - 0.5f);
        f32 end = edgeJitter * (HashNoise(next * 17) - 0.5f) + 1.0f;

        if (phase < start) {
            cell--;
            phase += 1.0f;
            end = 1.0f + start;
            next--;
            start = edgeJitter * (HashNoise(cell * 17) - 0.5f);
        } else if (phase > end) {
            cell = next;
            next++;
            phase -= 1.0f;
            start = end - 1.0f;
            end = edgeJitter * (HashNoise(next * 17) - 0.5f) + 1.0f;
        }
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
    if (levelJitter) {
        f32 drop = 0.5f * (levelJitter * HashNoise(next * 97));

        /* levelJitter now holds the amount the low level is raised. */
        levelJitter = 0.5f * (levelJitter * HashNoise(cell * 97));
        phase = phase * ((1.0f - levelJitter) - drop) + levelJitter;
    }
    return phase;
}

/**
 * @note Address: 0x80139C24
 * @note Size: 0x330
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 15 (rawdiff)
 *
 * A wave easing between 0 and 1 each unit along a smoothstep.
 */
f32 SampleJitteredSmoothWave(f32 x, f32 skew, f32 edgeJitter, f32 levelJitter) {
    s32 cell;
    s32 next;
    f32 phase;
    f32 value;

    phase = SplitFloatToInt(&cell, x);
    next = cell + 1;
    if (edgeJitter) {
        f32 start = edgeJitter * (HashNoise(cell * 17) - 0.5f);
        f32 end = edgeJitter * (HashNoise(next * 17) - 0.5f) + 1.0f;

        if (phase < start) {
            cell--;
            phase += 1.0f;
            end = 1.0f + start;
            next--;
            start = edgeJitter * (HashNoise(cell * 17) - 0.5f);
        } else if (phase > end) {
            cell = next;
            next++;
            phase -= 1.0f;
            start = end - 1.0f;
            end = edgeJitter * (HashNoise(next * 17) - 0.5f) + 1.0f;
        }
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
    value = phase * (phase * ((3.0f - phase) - phase));
    if (levelJitter) {
        f32 drop = 0.5f * (levelJitter * HashNoise(next * 97));

        /* levelJitter now holds the amount the low level is raised. */
        levelJitter = 0.5f * (levelJitter * HashNoise(cell * 97));
        value = value * ((1.0f - levelJitter) - drop) + levelJitter;
    }
    return value;
}
