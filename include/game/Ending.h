#ifndef GAME_ENDING_H
#define GAME_ENDING_H

#include <dolphin/types.h>
#include "game/DrawQuad.h"
#include "game/EndingState.h"

/* Real 1-arg signature (s32 elapsedFrames) - was void(void), a stale
 * placeholder (dropped a real argument). Matches this project's own
 * established `UpdateXState(s32 elapsedFrames)` convention. */
void UpdateEndingState(s32 elapsedFrames);

/* Steps the sequence `frames` frames of 1/30 s each. */
void AdvanceEnding(EndingState *state, s32 frames);

void ExitEndingState(void);

void InitEndingState(void);

/* The variant the next ending shows (OpRequestEndingTransition sets it,
 * InitEndingState copies it into EndingState.variant). */
extern u8 g_endingVariant;

/* The ending-state blob pointer: a 0x70-byte Z_Malloc'd blob zeroed
 * by InitEndingState, freed and NULLed by ExitEndingState. */
extern void *g_endingState;

#endif
