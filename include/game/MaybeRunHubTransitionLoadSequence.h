#ifndef GAME_MAYBERUNHUBTRANSITIONLOADSEQUENCE
#define GAME_MAYBERUNHUBTRANSITIONLOADSEQUENCE

#include <dolphin/types.h>
#include "game/HubItem.h"
#include "game/GameSystem.h"

/* Real 3-arg signature (HubItem*, PadSlot*, f32 elapsedSeconds), s32
 * return - was void(void), a stale placeholder that dropped all 3 real
 * arguments AND the real return value. See game/MaybeRunHubTransitionLoadSequence.c
 * for the full writeup. */
s32 MaybeRunHubTransitionLoadSequence(HubItem *item, PadSlot *pad, f32 elapsedSeconds);

#endif
