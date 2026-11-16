#ifndef GAME_SLIMY_H
#define GAME_SLIMY_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/SlimyExtraData.h"
#include "game/AnimationNodeState.h"
#include "game/Scene.h"

void DrawParticleTexturedQuads(struct SceneView *view, Actor *node, void *item);
s32 DrawPulledShapePrimitiveFlagged(Actor *node, void *item);

/* DrawDepthSortedDraws' render-kind 1 handler: a code-6 actor's primitive,
 * bent toward the player pulling it. */
s32 DrawPulledShapePrimitive(Actor *node, ShapePrimitive *item);

s32 DrawDentedShapePrimitiveFlagged(Actor *node, void *item);

/* DrawDepthSortedDraws' render-kind 2 handler: a code-6 actor's primitive,
 * dented where the player stands on it. */
s32 DrawDentedShapePrimitive(Actor *node, ShapePrimitive *item);

void SetSlimyBounceSpeed(Actor *actor, f32 value);
void SetSlimyLaunchParams(Actor *outer, f32 targetX, f32 targetZ, f32 speed, f32 angle, f32 directionSpread, f32 speedSpread, f32 angleSpread);
s32 IsSlimyInSecondPose(Actor *actor);
void AnimateSlimyToFirstPose(Actor *actor);
void AnimateSlimyToSecondPose(Actor *actor);
s32 TickSlimy(Scene *scene, Actor *actor);
void TickSlimyTryPull(Scene *scene, Actor *actor, SlimyBody *body);
void TickSlimyTryGrabResting(Scene *scene, Actor *actor, SlimyBody *body);
void TickSlimyTryGrab(Scene *scene, Actor *actor, SlimyBody *body);
void LiftFrogOntoSlimy(AnimationFrames *seq, void *arg);
void OnSlimyFirstPoseReached(struct AnimationFrames *seq, void *data);
void OnSlimySecondPoseReached(struct AnimationFrames *seq, void *data);
void ResumeSlimy(Actor *actor);
void PauseSlimy(Actor *actor);
Actor *InitSlimy(Actor *owner, SlimySlots *slots, s32 eventIndex);

#endif
