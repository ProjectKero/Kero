#ifndef GAME_LEVELPICWICKMENUSTATE_H
#define GAME_LEVELPICWICKMENUSTATE_H

#include <dolphin/types.h>
#include "game/ApproachValue.h"
#include "game/LayoutGlyphCells.h"

/* The in-level Picwick menu at LevelData+0x808, opened with X while aiming (InitLevelPicwickMenu,
 * StartLevelPicwickMenu, DrawLevelPicwickMenu): the hub companion's ITEMS and FROGS
 * screens in the level, where the player uses a stocked item or swaps the frog in play. The seven
 * action prompts are laid out as glyph cells, and the tweens its widgets ease
 * along (TickLevelPicwickMenuApproachValues ticks them all). */
typedef struct LevelPicwickMenuState {
    s32 stickAccumX;           /* 0x000: the stick x tilt, accumulated; cleared by InitLevelPicwickMenu */
    s32 stickAccumY;           /* 0x004: and y */
    u8 started;                /* 0x008 */
    u8 phase;                  /* 0x009: the sub-state UpdateLevelPicwickMenu switches on */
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
} LevelPicwickMenuState; /* 0x95C */

#endif
