#ifndef GAME_TIMEDEVENTLOG_H
#define GAME_TIMEDEVENTLOG_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/TimedEventLogSet.h"
#include "game/TimedEventLog3C.h"

void AppendTimedEventLog3(Actor *actor, f32 time);
void AppendTimedEventLog2(Actor *actor, f32 time);
void AppendTimedEventLog1(Actor *actor, f32 time);
void AppendTimedEventLog0(Actor *actor, f32 time);

void AppendTimedEventLogEntry(f32 a, s32 b, s32 c);

void ResetTimedEventLogSet(void);

extern TimedEventLogSet g_timedEventLogSet;
/* The log the gadget actors replay and track (game/DolphinRuntimeState.c);
 * address-contiguous immediately before g_timedEventLogSet. */
extern TimedEventLog3C g_timedEventLog;

#endif
