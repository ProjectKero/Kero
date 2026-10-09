#ifndef GAME_CURVECHANNEL_H
#define GAME_CURVECHANNEL_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/QuatToMtx44.h"
#include "game/QuatSplineKey.h"
#include "game/CurveKey.h"
#include "game/GetVecTrackLastFrame.h"

void LoadCurveChannel(CurveChannel *channel, CurveResource *resource);
void EvaluateCurveChannel(CurveChannel *channel, s32 valueCount, f32 *out, f32 frame);

#endif
