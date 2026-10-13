#include <dolphin/types.h>
#include "game/FloatSplitUtil.h"
#include "game/HsvConversion.h"
#include "game/RandomAndFloatSplitUtils.h"

/**
 * @note Address: 0x80141890
 * @note Size: 0x118
 *
 * Converts RGBA to `hsva` (each 0..1); the inverse of HsvToRgb.
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 8 (rawdiff)
 */
void RgbToHsv(f32 *hsva, f32 *rgba) {
    f32 min = rgba[0];
    f32 max = min;

    if (max < rgba[1]) {
        max = rgba[1];
    }
    if (max < rgba[2]) {
        max = rgba[2];
    }
    if (min > rgba[1]) {
        min = rgba[1];
    }
    if (min > rgba[2]) {
        min = rgba[2];
    }
    hsva[2] = max;
    if (0.0f != max) {
        hsva[1] = (max - min) / max;
    } else {
        hsva[1] = 0.0f;
    }
    if (0.0f == hsva[1]) {
        hsva[0] = 0.0f;
    } else {
        f32 scale = 1.0f / (max - min);

        if (rgba[0] == max) {
            hsva[0] = scale * (rgba[1] - rgba[2]);
        } else if (rgba[1] == max) {
            hsva[0] = scale * (rgba[2] - rgba[0]) + 2.0f;
        } else {
            hsva[0] = scale * (rgba[0] - rgba[1]) + 4.0f;
        }
        hsva[0] /= 6.0f;
        if (hsva[0] < 0.0f) {
            hsva[0] += 1.0f;
        }
    }
    hsva[3] = rgba[3];
}

/**
 * @note Address: 0x80141740
 * @note Size: 0x150
 *
 * Converts `hsva` (hue, saturation, value and alpha, each 0..1) to RGBA.
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 3 (rawdiff)
 */
void HsvToRgb(f32 *rgba, f32 *hsva) {
    s32 sector;
    f32 hue;
    f32 f;
    f32 p;
    f32 q;
    f32 t;

    rgba[3] = hsva[3];
    if (0.0f == hsva[1]) {
        rgba[0] = rgba[1] = rgba[2] = hsva[2];
        return;
    }
    hue = 6.0f * hsva[0];
    if (hue >= 6.0f) {
        hue = 0.0f;
    }
    f = SplitFloatToInt(&sector, hue);
    p = hsva[2] * (1.0f - hsva[1]);
    q = hsva[2] * (1.0f - hsva[1] * f);
    t = hsva[2] * (1.0f - hsva[1] * (1.0f - f));
    switch (sector) {
    case 0:
        rgba[0] = hsva[2];
        rgba[1] = t;
        rgba[2] = p;
        break;
    case 1:
        rgba[0] = q;
        rgba[1] = hsva[2];
        rgba[2] = p;
        break;
    case 2:
        rgba[0] = p;
        rgba[1] = hsva[2];
        rgba[2] = t;
        break;
    case 3:
        rgba[0] = p;
        rgba[1] = q;
        rgba[2] = hsva[2];
        break;
    case 4:
        rgba[0] = t;
        rgba[1] = p;
        rgba[2] = hsva[2];
        break;
    case 5:
        rgba[0] = hsva[2];
        rgba[1] = p;
        rgba[2] = q;
        break;
    }
}
