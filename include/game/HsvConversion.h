#ifndef GAME_HSVCONVERSION_H
#define GAME_HSVCONVERSION_H

#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/FloatSplitUtil.h"
#include "game/RandomAndFloatSplitUtils.h"

void HsvToRgb(f32 *rgba, f32 *hsva);
void RgbToHsv(f32 *hsva, f32 *rgba);

#endif
