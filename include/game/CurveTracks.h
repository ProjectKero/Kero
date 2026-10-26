#ifndef GAME_CURVETRACKS_H
#define GAME_CURVETRACKS_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/QuatToMtx44.h"
#include "game/QuatSplineKey.h"
#include "game/CurveKey.h"
#include "game/CurveChannel.h"
#include "game/GetVecTrackLastFrame.h"

void *BuildTrackKeys(s32 count, s32 kind, void *src);

/* Fills in the key's tangents from its neighbours on the spline (either may be NULL). */
void ComputeQuatSplineTangents(QuatSplineKey *prev, QuatSplineKey *key, const QuatSplineKey *next);

void EvaluateQuatTrack(Quaternion *out, AnimationTracks *tracks, s32 frame);
Vec *EvaluateVecTrack(Vec *out, VecTrack *track, s32 frame);

#endif
