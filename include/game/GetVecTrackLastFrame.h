#ifndef GAME_GETVECTRACKLASTFRAME_H
#define GAME_GETVECTRACKLASTFRAME_H

#include "game/CurveKey.h"
#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/QuatToMtx44.h"
#include "game/QuatSplineKey.h"

u32 GetVecTrackLastFrame(VecTrack *track);
u32 GetQuatTrackLastFrame(AnimationTracks *tracks);
void SetAnimationPosTrack(AnimationTracks *tracks, TrackFile *src);
void SetAnimationRotTrack(AnimationTracks *tracks, TrackFile *src);

#endif
