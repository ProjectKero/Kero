#ifndef _GAME_FLOATSPLITUTIL
#define _GAME_FLOATSPLITUTIL

#include <dolphin/types.h>
#include "game/SharedConstants.h"

f32 SplitFloatToInt(s32 *intPart, f32 x);
f32 SplitFloatToFloat(f32 *intPart, f32 x);
void HsvToRgb(f32 *rgba, f32 *hsva);
void RgbToHsv(f32 *hsva, f32 *rgba);

/* Turns the hue of `hsva` on by `delta` of the color wheel (the hue runs from
 * 0 to 1 and wraps). */
static inline void AdvanceHue(f32 *hsva, f32 delta) {
    hsva[0] = hsva[0] + delta;
    if (hsva[0] >= lbl_8029D228) {
        hsva[0] = hsva[0] - lbl_8029D228;
    }
}

#endif
