#ifndef GAME_MOTION_H
#define GAME_MOTION_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/MotionNodeState.h"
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
#include "game/Scene.h"

s32 UpdateMotionNode(Scene *scene, Actor *node);

/* Sets up a texture-matrix rotation (kind 30) on `state`: the texture `node`'s shape
 * uses, its item `entry`, turning at `degreesPerSecond`. */
void InitUvRotateMotion(MotionNodeState *state, Actor *node, s32 entry, f32 degreesPerSecond);

/* How fast the scrolling surface (the model quad `quadIndex` of the render slot
 * `link->slotOffset` past `node`'s) carries a point at `pos` (only its x and
 * z count): the way the surface's world-space tangents run along the texture
 * scroll. Returns 0 when there is no such quad or `pos` is over none of it. */
s32 GetScrollSurfaceVelocity(Actor *node, MotionNodeState *link, Vec *pos, s32 quadIndex, Vec *out);

/* Shifts the texture coordinates of every shape under the target of the
 * scroll motion `motionNode` by a random amount up to `rangeU` and
 * `rangeV` of the texture, the same amount for each primitive. */
void ScatterTreeTextureOffsets(Actor *motionNode, f32 rangeU, f32 rangeV);

void UpdateTreeScrollMotion(Actor *node, MotionNodeState *state, f32 dt);
void UpdateFrameSequenceMotion(Actor *node, MotionNodeState *state, f32 dt);
void UpdateScrollMotion(Actor *node, MotionNodeState *state, f32 dt);
void InitScrollMotion(Actor *node, f32 speedU, f32 speedV);

/* The updaters of the kinds UpdateMotionNode forwards. */
void UpdateTransitionMotion(Actor *node, MotionNodeState *state, f32 dt);

/* The out-of-line copy of the timed motions' shared timer step; see MotionProgress.h. */
f32 AdvanceMotionProgress(MotionNodeState *state, f32 dt);

#endif
