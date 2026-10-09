#ifndef GAME_EVALUATEPACKEDCURVE_H
#define GAME_EVALUATEPACKEDCURVE_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/QuatToMtx44.h"
#include "game/QuatSplineKey.h"
#include "game/CurveTracks.h"
#include "game/CurveKey.h"
#include "game/CurveChannel.h"
#include "game/GetVecTrackLastFrame.h"

f32 EvaluatePackedCurve(PackedCurveKey *keys, s32 keyCount, f32 seconds);

#endif
