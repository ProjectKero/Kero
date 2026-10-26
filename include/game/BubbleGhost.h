#ifndef GAME_BUBBLEGHOST_H
#define GAME_BUBBLEGHOST_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/AnimationNodeState.h"
#include "game/UpdateCallbackAnimation.h"
#include "game/Animation.h"
#include "game/AnimationNodeOps.h"
#include "game/SpinAnimation.h"
#include "game/UpdateFollowAnimation.h"
#include "game/Scene.h"
#include "game/BubbleGhostExtraData.h"

void TickBubbleGhost(Scene *scene, Actor *actor);

s32 OnBubbleGhostBubbleEffectFaded(AnimationFade *fade);

s32 OnBubbleGhostEffectFaded(AnimationFade *fade);

void TriggerBubbleGhostEffect(struct Actor *actor);

s32 UpdateBubbleGhostSpin(Scene *scene, Actor *actor, BubbleGhostExtraData *extra);

s32 TickBubbleGhostPairState(Scene *scene, Actor *actor, BubbleGhostExtraData *extra);

void SetBubbleGhostLaunch(void *actor, s32 launchYaw, s32 yawSpread, f32 x, f32 y);

void SetBubbleGhostTimes(f32 x, f32 y, f32 z);

/* `index` is s32-wide although only its low byte is stored (extraData+0x28):
 * the caller forwards a raw argSlot word. */
void SetBubbleGhostPointTier(void *actor, s32 index);

Actor *InitBubbleGhost(Actor *actor, Actor *bubble);

/* Two rows of 4 s16 values: {150, 100, 70, 50}, {200, 150, 100, 70}
 * (game/BubbleGhost.c). */
extern s16 kBubbleGhostPointTable[2][4];

#endif
