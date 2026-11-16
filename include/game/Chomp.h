#ifndef GAME_CHOMP_H
#define GAME_CHOMP_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/Scene.h"
#include "game/AnimationNodeState.h"
#include "game/TimedEventPhaseLogs.h"
#include "game/StepTracker.h"

Actor *AttachCallbackAnimation(Actor *actor, AnimationCallbackFn callback);

void TickChomp(Scene *scene, Actor *actor);

/* launchYaw/yawSpread are stored into 16-bit fields. The only caller is
 * OpSetChompLaunch, which forwards script argument words. */
void SetChompLaunch(Actor *actor, s32 launchYaw, s32 yawSpread, f32 maxSpeed);

Actor *InitChomp(Actor *ctx);

void AppendTimedEventPhase2(Actor *actor, f32 time);
void AppendTimedEventPhase1(Actor *actor, f32 time);
void AppendTimedEventPhase0(Actor *actor, f32 time);
void AppendTimedEventPhase3(Actor *actor, f32 time);

void ResetTimedEventPhaseLogs(void);

void AppendTimedEventPhaseLogEntry(f32 time, s32 threshold, s32 id);

extern TimedEventPhaseLogs g_timedEventPhaseLogs;
/* The log TickChomp tracks (game/DolphinRuntimeState.c). */
extern StepTracker g_timedEventPhaseLog;

#endif
