#ifndef GAME_CURVETRACKS_H
#define GAME_CURVETRACKS_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/QuatSplineKey.h"
#include "game/CurveKey.h"

void *BuildTrackKeys(s32 count, s32 kind, void *src);

/* Fills in the key's tangents from its neighbours on the spline (either may be NULL). */
void ComputeQuatSplineTangents(QuatSplineKey *prev, QuatSplineKey *key, const QuatSplineKey *next);

void EvaluateQuatTrack(Quaternion *out, AnimationTracks *tracks, s32 frame);
Vec *EvaluateVecTrack(Vec *out, VecTrack *track, s32 frame);

u32 GetVecTrackLastFrame(VecTrack *track);
u32 GetQuatTrackLastFrame(AnimationTracks *tracks);
void SetAnimationPosTrack(AnimationTracks *tracks, TrackFile *src);
void SetAnimationRotTrack(AnimationTracks *tracks, TrackFile *src);

#endif
