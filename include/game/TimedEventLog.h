#ifndef GAME_TIMEDEVENTLOG_H
#define GAME_TIMEDEVENTLOG_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/TimedEventLogSet.h"
#include "game/StepTracker.h"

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
