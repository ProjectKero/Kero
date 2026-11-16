#ifndef GAME_BUBBLEGHOST_H
#define GAME_BUBBLEGHOST_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/AnimationNodeState.h"
#include "game/Scene.h"
#include "game/BubbleGhostExtraData.h"
#include "game/TimedEventLogSet.h"
#include "game/StepTracker.h"

void TickBubbleGhost(Scene *scene, Actor *actor);

s32 OnBubbleGhostBubbleEffectFaded(AnimationFade *fade);

s32 OnBubbleGhostEffectFaded(AnimationFade *fade);

void TriggerBubbleGhostEffect(struct Actor *actor);

s32 UpdateBubbleGhostSpin(Scene *scene, Actor *actor, BubbleGhostExtraData *extra);

s32 TickBubbleGhostPairState(Scene *scene, Actor *actor, BubbleGhostExtraData *extra);

void SetBubbleGhostLaunch(Actor *actor, s32 launchYaw, s32 yawSpread, f32 x, f32 y);

void SetBubbleGhostTimes(f32 x, f32 y, f32 z);

/* `index` is s32-wide although only its low byte is stored (extraData+0x28):
 * the caller forwards a raw argSlot word. */
void SetBubbleGhostPointTier(Actor *actor, s32 index);

Actor *InitBubbleGhost(Actor *actor, Actor *bubble);

/* Two rows of 4 s16 values: {150, 100, 70, 50}, {200, 150, 100, 70}
 * (game/BubbleGhost.c). */
extern s16 kBubbleGhostPointTable[2][4];

void DrawBubbleGhost(Actor *node, void *item, void *vertices);

void AppendTimedEventLog3(Actor *actor, f32 time);
void AppendTimedEventLog2(Actor *actor, f32 time);
void AppendTimedEventLog1(Actor *actor, f32 time);
void AppendTimedEventLog0(Actor *actor, f32 time);

void AppendTimedEventLogEntry(f32 time, s32 threshold, s32 id);

void ResetTimedEventLogSet(void);

extern TimedEventLogSet g_timedEventLogSet;
/* The log the gadget actors replay and track (game/DolphinRuntimeState.c);
 * address-contiguous immediately before g_timedEventLogSet. */
extern StepTracker g_timedEventLog;

#endif
