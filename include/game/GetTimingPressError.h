#ifndef GAME_GETTIMINGPRESSERROR_H
#define GAME_GETTIMINGPRESSERROR_H

#include <dolphin/types.h>

/* Level tick bookkeeping: a running tick count, and the tick at which the
 * active player was marked (LatchTimingPress), measured against refTicks by
 * GetTimingPressError. Cleared by ClearTimingCountdown. */
typedef struct TimingCountdown {
    u8 enabled;     /* 0x00: ticks only count while set (StopTimingCountdown clears it) */
    u8 remaining;   /* 0x01: counts down from 4 (SetTimingCountdownStep); DrawTimingCountdown draws 5 - remaining quads */
    u8 marked;      /* 0x02: markTicks is set */
    u8 pad03;
    u32 ticks;      /* 0x04 */
    u32 markTicks;  /* 0x08 */
    s32 refTicks;   /* 0x0C */
} TimingCountdown;


/* Real body (src/game/GetTimingPressError.c) never reads any argument - it's a
 * pure getter of global state (g_timingCountdown). Declared with a real s32
 * parameter anyway, not void(void): its sole real caller (OpGetTimingPressError, which always
 * forwards its argSlot) sets a real r3 argument up before the `bl` - same "dead-but-real parameter" pattern as
 * ResetConfigStateByte/StopTimingCountdown in the same file. */
s32 GetTimingPressError(s32 arg);

/* Real body (src/game/GetTimingPressError.c) never reads its argument, but the
 * real caller (OpStopTimingCountdown, which forwards its
 * argSlot regardless of the target) sets a real r3 argument up before the
 * `bl` - same "dead-but-real parameter" pattern as
 * ResetConfigStateByte (game/SetConfigStateWord.h) just next door. */
void StopTimingCountdown(s32 value);

#endif
