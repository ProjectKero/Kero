#ifndef GAME_GETVECTRACKLASTFRAME_H
#define GAME_GETVECTRACKLASTFRAME_H

#include "game/CurveKey.h"
#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/QuatToMtx44.h"
#include "game/QuatSplineKey.h"

u32 GetVecTrackLastFrame(VecTrack *track);
u32 GetQuatTrackLastFrame(MotionTracks *tracks);
void SetMotionPosTrack(MotionTracks *tracks, TrackFile *src);
void SetMotionRotTrack(MotionTracks *tracks, TrackFile *src);

#endif
