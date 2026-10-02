#ifndef _GAME_TIMEDEVENTLOGSET
#define _GAME_TIMEDEVENTLOGSET

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

/* Four independent "append (id, value), keep a running sum" logs, each with
 * its own counter. Log 0 holds 5 entries, logs 1-3 hold 6. Appended to by
 * the AppendTimedEventCluster_80060DE8 functions, cleared (except unkD8) by
 * ResetTimedEventLogSet. */
typedef struct TimedEventLog6 {
    Actor *ids[6];
    f32 values[6];
} TimedEventLog6;

typedef struct TimedEventLogSet {
    u8 counts[4];          /* 0x00 */
    Actor *ids0[5];         /* 0x04 */
    f32 values0[5];        /* 0x18 */
    TimedEventLog6 logs[3]; /* 0x2C: logs 1-3 */
    f32 sums[4];           /* 0xBC */
    Vec vec;               /* 0xCC: set by SetVec3State0xCC */
    u32 unkD8;             /* 0xD8: not cleared by ResetTimedEventLogSet */
} TimedEventLogSet;

extern TimedEventLogSet g_timedEventLogSet;

#endif
