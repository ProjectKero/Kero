#ifndef GAME_SLIMY_H
#define GAME_SLIMY_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/SlimyExtraData.h"
#include "game/AnimationNodeState.h"
#include "game/UpdateCallbackAnimation.h"
#include "game/Animation.h"
#include "game/AnimationNodeOps.h"
#include "game/SpinAnimation.h"
#include "game/UpdateFollowAnimation.h"
#include "game/Scene.h"

void DrawParticleTexturedQuads(struct SceneView *view, Actor *node, void *item);
s32 DrawPulledShapePrimitiveFlagged(Actor *node, void *item);

/* DrawDepthSortedDraws' render-kind 1 handler: a code-6 actor's primitive,
 * bent toward the player pulling it. */
s32 DrawPulledShapePrimitive(Actor *node, void *item);

s32 DrawDentedShapePrimitiveFlagged(Actor *node, void *item);

/* DrawDepthSortedDraws' render-kind 2 handler: a code-6 actor's primitive,
 * dented where the player stands on it. */
s32 DrawDentedShapePrimitive(Actor *node, void *item);

void SetSlimyBounceSpeed(Actor *actor, f32 value);
void SetSlimyLaunchParams(s32 outer, f32 targetX, f32 targetZ, f32 speed, f32 angle, f32 directionSpread, f32 speedSpread, f32 angleSpread);
s32 IsSlimyInSecondPose(void *actor);
void AnimateSlimyToFirstPose(Actor *actor);
void AnimateSlimyToSecondPose(Actor *actor);
s32 TickSlimy(Scene *scene, Actor *actor);
void TickSlimyTryPull(Scene *scene, Actor *actor, SlimyBody *body);
void TickSlimyTryGrabInPose6(Scene *scene, Actor *actor, SlimyBody *body);
void TickSlimyTryGrab(Scene *scene, Actor *actor, SlimyBody *body);
void LiftFrogOntoSlimy(AnimationFrames *seq, void *arg);
void OnSlimyFirstPoseReached(struct AnimationFrames *seq, void *data);
void OnSlimySecondPoseReached(struct AnimationFrames *seq, void *data);
void ResumeSlimy(Actor *actor);
void PauseSlimy(Actor *actor);
Actor *InitSlimy(Actor *owner, SlimySlots *slots, s32 eventIndex);

#endif
