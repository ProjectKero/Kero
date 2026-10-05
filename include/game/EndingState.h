#ifndef GAME_ENDINGSTATE_H
#define GAME_ENDINGSTATE_H

#include <dolphin/types.h>
#include "game/DrawQuad.h"

/* The ending (credits) screen's state, g_endingState: the name banners scroll up
 * the screen as the time passes, and two overlays fade in and out. */
typedef struct EndingState {
    u8 variant;        /* 0x00: which of the two banner sets is on show (0: 14 banners, else 17) */
    u8 finished;       /* 0x01: set once the last banner has gone by */
    u8 pad02[2];
    f32 time;          /* 0x04: seconds into the sequence */
    f32 bannerAlpha;   /* 0x08 */
    f32 overlayAlpha;  /* 0x0C */
    f32 itemY[17];     /* 0x10: the current screen Y of each banner */
    f32 unk54[7];      /* 0x54: set to 480.0f with itemY at init */
} EndingState; /* 0x70 */

/* The variant the next ending shows (OpRequestEndingTransition sets it,
 * InitEndingState copies it into EndingState.variant). */
extern u8 g_endingVariant;



/* Steps the sequence `frames` frames of 1/30 s each. */
void AdvanceEnding(EndingState *state, s32 frames);

#endif
