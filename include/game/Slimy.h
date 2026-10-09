#ifndef GAME_SLIMY_H
#define GAME_SLIMY_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/SlimyExtraData.h"
#include "game/MotionNodeState.h"
#include "game/InvokeOptionalFieldCallback.h"
#include "game/Motion.h"
#include "game/MotionNodeOps.h"
#include "game/SpinMotion.h"
#include "game/UpdateFollowMotion.h"
#include "game/OnSlimyFirstPoseReached.h"
#include "game/OnSlimySecondPoseReached.h"
#include "game/Scene.h"

void DrawParticleTexturedQuads(struct SceneView *view, Actor *node, void *item);
s32 DrawPulledShapePrimitiveFlagged(Actor *node, void *item);

/* DrawDepthSortedDraws' render-kind 1 handler: a code-6 actor's primitive,
 * bent toward the player pulling it. */
void DrawPulledShapePrimitive(Actor *node, void *item);

s32 DrawDentedShapePrimitiveFlagged(Actor *node, void *item);

/* DrawDepthSortedDraws' render-kind 2 handler: a code-6 actor's primitive,
 * dented where the player stands on it. */
void DrawDentedShapePrimitive(Actor *node, void *item);

void SetSlimyBounceSpeed(Actor *actor, f32 value);
void SetSlimyLaunchParams(s32 id, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g);
s32 IsSlimyInSecondPose(void *actor);
void AnimateSlimyToFirstPose(Actor *actor);
void AnimateSlimyToSecondPose(Actor *actor);
s32 TickSlimy(Scene *scene, Actor *actor);
void TickSlimyTryPull(Scene *scene, Actor *actor, SlimyBody *body);
void TickSlimyTryGrabInPose6(Scene *scene, Actor *actor, SlimyBody *body);
void TickSlimyTryGrab(Scene *scene, Actor *actor, SlimyBody *body);
void LiftFrogOntoSlimy(MotionFrames *seq, void *arg);
void OnSlimyFirstPoseReached(struct MotionFrames *seq, void *a);
void OnSlimySecondPoseReached(struct MotionFrames *seq, void *a);
void DecrementActorCounterByte0x1D_1(Actor *actor);
void IncrementActorCounterByte0x1D_1(Actor *actor);
Actor *InitSlimy(Actor *owner, SlimySlots *slots, s32 param);

#endif
