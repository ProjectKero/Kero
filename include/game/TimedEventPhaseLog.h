#ifndef GAME_TIMEDEVENTPHASELOG_H
#define GAME_TIMEDEVENTPHASELOG_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/TimedEventPhaseLogs.h"
#include "game/StepTracker.h"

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
