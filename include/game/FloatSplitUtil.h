#ifndef _GAME_FLOATSPLITUTIL
#define _GAME_FLOATSPLITUTIL

#include <dolphin/types.h>

f32 SplitFloatToInt(s32 *intPart, f32 x);
f32 SplitFloatToFloat(f32 *intPart, f32 x);
void HsvToRgb(f32 *rgba, f32 *hsva);
void RgbToHsv(f32 *hsva, f32 *rgba);

#endif
