#ifndef GAME_ENDINGSTATE_H
#define GAME_ENDINGSTATE_H

#include <dolphin/types.h>

/* The ending (credits) screen's state, lbl_8029C170: the name banners scroll up
 * the screen as the time passes, and two overlays fade in and out. */
typedef struct EndingState {
    u8 variant;        /* 0x00: which of the two banner sets is on show (0: 14 banners, else 17) */
    u8 finished;       /* 0x01: set once the last banner has gone by */
    u8 pad02[2];
    f32 time;          /* 0x04: seconds into the sequence */
    f32 bannerAlpha;   /* 0x08 */
    f32 overlayAlpha;  /* 0x0C */
    f32 itemY[17];     /* 0x10: the current screen Y of each banner */
} EndingState;

/* The variant the next ending shows (OpRequestEndingTransition sets it,
 * InitEndingState copies it into EndingState.variant). */
extern u8 g_endingVariant;

/* When each banner of the first variant starts to scroll (seconds). */
extern f32 lbl_80172D20[14];
/* The second variant's 17 banner start times, then the ending screen's banner uv
 * rects, banner sizes and the two overlay rects. */
extern u8 lbl_80172D58[0x2E8];

/* Steps the sequence `frames` frames of 1/30 s each. */
void AdvanceEnding(EndingState *state, s32 frames);

#endif
