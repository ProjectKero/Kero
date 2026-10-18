#ifndef GAME_INVOKEOPTIONALFIELDCALLBACK_H
#define GAME_INVOKEOPTIONALFIELDCALLBACK_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/CurveKey.h"
#include "game/CurveChannel.h"
#include "game/CurveTracks.h"
#include "game/EvaluatePackedCurve.h"
#include "game/GetVecTrackLastFrame.h"
#include "game/DrawItemList.h"
#include "game/AppendTextureCacheEntryIndex.h"
#include "game/InitDrawItemRecord.h"
#include "game/RenderPipeline.h"
#include "game/TexBindingCacheAlloc.h"
#include "game/ShapeRecord.h"
#include "game/MotionNodeState.h"
#include "game/Motion.h"
#include "game/UpdateFollowMotion.h"

void UpdateCallbackMotion(Actor *actor, MotionNodeState *motion, f32 dt);

#endif
