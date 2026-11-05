#ifndef _GAME_TIMEDEVENTPHASELOGS
#define _GAME_TIMEDEVENTPHASELOGS

#include <dolphin/types.h>
#include "game/Actor.h"

/* Four (id, time) logs that TickChomp replays, one per ChompState (GRAB,
 * CHEW, SPIT, then RESET). Logs 0-2 each end once the state's timer reaches
 * that log's duration, the running sum of its appended times; the last log
 * has no duration. Appended to by
 * AppendTimedEventPhase0-3, cleared by ResetTimedEventPhaseLogs. */
typedef struct TimedEventPhaseLogs {
    Actor *ids0[5];         /* 0x00 */
    f32 times0[5];       /* 0x14 */
    Actor *ids1[4];         /* 0x28 */
    f32 times1[4];       /* 0x38 */
    Actor *ids2[11];        /* 0x48 */
    f32 times2[11];      /* 0x74 */
    f32 durations[3];    /* 0xA0 */
    u8 padAC;
    u8 counts[3];        /* 0xAD */
    u16 count3;          /* 0xB0 */
    Actor *ids3[4];         /* 0xB4 */
    f32 times3[4];       /* 0xC4 */
} TimedEventPhaseLogs;


#endif
