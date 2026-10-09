#ifndef GAME_UPDATEFOLLOWMOTION_H
#define GAME_UPDATEFOLLOWMOTION_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/CurveKey.h"
#include "game/CurveChannel.h"
#include "game/CurveTracks.h"
#include "game/EvaluatePackedCurve.h"
#include "game/GetVecTrackLastFrame.h"
#include "game/DrawItemListSetup.h"
#include "game/AppendTextureCacheEntryIndex.h"
#include "game/InitDrawItemRecord.h"
#include "game/RenderPipeline.h"
#include "game/TexBindingCacheAlloc.h"
#include "game/ShapeRecord.h"
#include "game/MotionNodeState.h"
#include "game/Motion.h"

void UpdateFollowMotion(Actor *node, MotionNodeState *state, f32 dt);

#endif
