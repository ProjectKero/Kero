#ifndef GAME_TIMINGCOUNTDOWN_H
#define GAME_TIMINGCOUNTDOWN_H

#include <dolphin/types.h>
#include "game/GameState.h"

/* Level tick bookkeeping: a running tick count, and the tick at which the
 * active player was marked (LatchTimingPress), measured against refTicks by
 * GetTimingPressError. Cleared by ClearTimingCountdown. */
typedef struct TimingCountdown {
    u8 enabled;     /* 0x00: ticks only count while set (StopTimingCountdown clears it) */
    u8 remaining;   /* 0x01: counts down from 4 (SetTimingCountdownStep); DrawTimingCountdown draws 5 - remaining quads */
    u8 marked;      /* 0x02: markTicks is set */
    u32 ticks;      /* 0x04 */
    u32 markTicks;  /* 0x08 */
    s32 refTicks;   /* 0x0C */
} TimingCountdown;


/* Reads g_timingCountdown only; the argument is unused. Its caller
 * (OpGetTimingPressError) passes its argSlot. */
s32 GetTimingPressError(s32 unused);

/* The argument is unused. Its caller (OpStopTimingCountdown) passes its
 * argSlot regardless of the target. */
void StopTimingCountdown(s32 value);

void ClearTimingCountdown(void);

void DrawTimingCountdown(void);

extern TimingCountdown g_timingCountdown;

struct LevelData;

void LatchTimingPress(s32 unused, s32 ticks, struct LevelData *level);

void SetTimingCountdownStep(s32 unused, s32 remaining);

void StartTimingCountdown(s32 value);

#endif
