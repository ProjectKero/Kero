#ifndef GAME_EVALUATEPACKEDCURVE_H
#define GAME_EVALUATEPACKEDCURVE_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/CurveKey.h"

f32 EvaluatePackedCurve(PackedCurveKey *keys, s32 keyCount, f32 seconds);

#endif
