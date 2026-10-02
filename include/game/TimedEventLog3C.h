#ifndef _GAME_TIMEDEVENTLOG3C
#define _GAME_TIMEDEVENTLOG3C

#include <dolphin/types.h>

/* Real 0x3C-byte timed-event log shape, confirmed via game/AppendTimedEventToLog.c's
 * own disasm - 3 parallel arrays (u16/f32/s32) sharing one counter, reset
 * by game/fn_8006DE64.c (zeroes the counter, sets 2 still-unconfirmed
 * sentinel bytes to -1). 2 real instances exist project-wide (lbl_80263B28,
 * g_timedEventLog - see their own extern comments), each with its own thin
 * AppendTimedEventToLog forwarder (game/AppendTimedEventLogEntry.c for g_timedEventLog,
 * game/AppendTimedEventPhaseLogEntry.c for lbl_80263B28 - both TRUE 100%) plus its own reset
 * call (game/ResetTimedEventPhaseLogs.c for lbl_80263B28). Per-array element counts
 * (6/5/6) are inferred from the confirmed field offsets/total size, not
 * independently confirmed. */
typedef struct TimedEventLog3C {
    s8 counter;
    s8 sentinel1; /* set to -1 by fn_8006DE64; real purpose unconfirmed */
    s8 sentinel2; /* set to -1 by fn_8006DE64; real purpose unconfirmed */
    u8 pad3;      /* unconfirmed */
    u16 shorts[6];
    f32 floats[5];
    s32 longs[6];
} TimedEventLog3C;

#endif
