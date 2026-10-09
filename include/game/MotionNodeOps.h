#ifndef GAME_MOTIONNODEOPS_H
#define GAME_MOTIONNODEOPS_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/MotionNodeState.h"
#include "game/InvokeOptionalFieldCallback.h"
#include "game/Motion.h"
#include "game/UpdateFollowMotion.h"
#include <dolphin/mtx.h>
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

/* The draw callback a fade installs on its target node: calls the
 * callback it replaced, then draws with the fade's alpha. Always returns 1. */
BOOL FadeTargetDrawCallback(Actor *node, void *item);

void UpdateFadeMotion(Actor *node, MotionNodeState *state, f32 dt);

/* Starts the fade motion on `node` (the fade node of a target): mode 1
 * fades out, mode 2 fades in and shows the target when it is done. The
 * completion callback `onDone` is stored for later. Always returns 1. */
s32 StartFadeMotion(Actor *node, u8 mode, FadeDoneFn onDone);

s32 ConfigureActorSubStateEffect(void *actor, void *ctx, s8 kind, f32 duration);
void SetActorFlag0x20000000AndClearExtraDataByte0x12(void *actor);
void UpdateYawSpinMotion(Actor *node, MotionNodeState *state, f32 dt);
void SetYawSpinRate(Actor *actor, f32 degrees);

/* Adds a key to the texture keyframes (kind 17) of the motion node `node`:
 * the texture of primitive `primitiveIndex` of shape `shapeIndex`, held for
 * `duration` seconds. Returns that primitive's texture id. */
u16 AppendTextureKeyframe(Actor *node, s32 shapeIndex, f32 duration, s32 primitiveIndex);

void AddTextureKeyframe(Actor *arg0);
void SetTextureKeyframeFlags(Actor *actor, s32 flags);
void StepTextureKeyframeMotion(Actor *node, MotionNodeState *state, f32 dt);

/* Appends one keyframe to the node's color track: `color` is held for
 * `duration` seconds after the previous ones. */
void AppendColorKeyframe(Actor *node, u32 color, f32 duration);

void ResetActorSubStateAt0x10(Actor *ctx);
void SetActorModelFlags(Actor *ctx, s32 flag);
void StepKeyframeTimerMotion(Actor *node, MotionNodeState *state, f32 dt);

/* A draw-item list copied so a fade can change its colour. */
extern DrawItemList g_drawItemListCopy;

#endif
