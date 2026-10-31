#ifndef GAME_THROWRESULTSCREEN_H
#define GAME_THROWRESULTSCREEN_H

#include <dolphin/types.h>
#include "game/ApproachValue.h"
#include "game/LayoutGlyphCells.h"

/* The throw-result board at LevelData+0x808 (InitThrowResultScreen,
 * StartThrowResultScreen, DrawAttractModeThrowMarkerBoard): the seven
 * action prompts laid out as glyph cells and the tweens its widgets ease
 * along (TickThrowResultApproachValues ticks them all). */
typedef struct ThrowResultScreen {
    s32 stickAccumX;           /* 0x000: the stick x tilt, accumulated; cleared by InitThrowResultScreen */
    s32 stickAccumY;           /* 0x004: and y */
    u8 started;                /* 0x008 */
    u8 phase;                  /* 0x009: the sub-state UpdateSuddenDeathThrowResult switches on */
    u8 layoutKind;             /* 0x00A: 1 when the active player's record is in use or the
                                * level was left for reason 2, 4 or 5 */
    u8 confirmChoice;          /* 0x00B: which of the two buttons the cursor is on */
    u8 itemCursor;             /* 0x00C: the highlighted item prompt */
    u8 frogCursor;             /* 0x00D: the highlighted frog prompt */
    u8 promptCellCounts[7];    /* 0x00E */
    GlyphCell prompts[7][16];  /* 0x018: the five item and two frog action prompts */
    ApproachValue slots[9][5]; /* 0x558 */
    ApproachValue pairs[8][2]; /* 0x828 */
    u8 fadeAlpha[3];           /* 0x928: 255 * fades[i].current */
    ApproachValue fades[3];    /* 0x92C */
} ThrowResultScreen; /* 0x95C */

#endif
