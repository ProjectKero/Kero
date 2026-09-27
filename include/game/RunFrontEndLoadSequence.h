#ifndef GAME_RUNFRONTENDLOADSEQUENCE
#define GAME_RUNFRONTENDLOADSEQUENCE

#include <dolphin/types.h>
#include "game/FrontEndState.h"
#include "game/GameSystem.h"

/* Real 3-arg signature (FrontEndState*, PadSlot*, f32 elapsedSeconds), s32
 * return - was void(void), a stale placeholder that dropped all 3 real
 * arguments AND the real return value. See game/RunFrontEndLoadSequence.c
 * for the full writeup. */
s32 RunFrontEndLoadSequence(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds);

#endif
