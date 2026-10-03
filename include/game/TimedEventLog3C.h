#ifndef _GAME_TIMEDEVENTLOG3C
#define _GAME_TIMEDEVENTLOG3C

#include <dolphin/types.h>
#include "game/StepTracker.h"

/* Real 0x3C-byte timed-event log shape, confirmed via game/AppendTimedEventToLog.c's
 * own disasm - 3 parallel arrays (u16/f32/s32) sharing one counter, reset
 * by game/ClearStepTracker.c (zeroes the counter, sets 2 still-unconfirmed
 * sentinel bytes to -1). 2 real instances exist project-wide (g_timedEventPhaseLog,
 * g_timedEventLog - see their own extern comments), each with its own thin
 * AppendTimedEventToLog forwarder (game/AppendTimedEventLogEntry.c for g_timedEventLog,
 * game/AppendTimedEventPhaseLogEntry.c for g_timedEventPhaseLog - both TRUE 100%) plus its own reset
 * call (game/ResetTimedEventPhaseLogs.c for g_timedEventPhaseLog). Per-array element counts
 * (6/5/6) are inferred from the confirmed field offsets/total size, not
 * independently confirmed. */
typedef StepTracker TimedEventLog3C;

/* The log the gadget actors replay and track (game/DolphinRuntimeState.c);
 * address-contiguous immediately before g_timedEventLogSet. */
extern TimedEventLog3C g_timedEventLog;

/* The log TickActorCode1E tracks (game/DolphinRuntimeState.c). */
extern TimedEventLog3C g_timedEventPhaseLog;

#endif
