#ifndef GAME_SCORECARDCONTEXT_H
#define GAME_SCORECARDCONTEXT_H

#include <dolphin/types.h>
#include "game/ApproachValue.h"

struct PadSlot;

/* One animated value of the scorecard screen: where it is now and where it is going. */
typedef ApproachValue ScorecardTween;

/* ScorecardContext.state: the scorecard builds up step by step. */
typedef enum ScorecardStep {
    SCORECARD_STEP_IDLE = 0,       /* nothing runs (also after the A press that leaves) */
    SCORECARD_STEP_INTRO = 1,      /* after a short delay the title sprites slide to their places */
    SCORECARD_STEP_SETTLE = 2,     /* a few frames, then the sprites ease to full size */
    SCORECARD_STEP_ROWS = 3,       /* the player rows fly in one by one (view mode 0) */
    SCORECARD_STEP_BANNER_WAIT = 4,/* a delay before the banner (the other view modes) */
    SCORECARD_STEP_BANNER = 5,     /* the banner and last sprite pop in */
    SCORECARD_STEP_WAIT_INPUT = 6  /* A moves on to the next hole or the outcome */
} ScorecardStep;

/* A sprite of the scorecard screen: its position and size. */
typedef struct ScorecardSprite {
    ScorecardTween x;       /* 0x00 */
    ScorecardTween y;       /* 0x10 */
    ScorecardTween size;    /* 0x20 */
} ScorecardSprite;

/* The context of game state 9 (GAME_STATE_SCORECARD), 0x204 bytes, made by
 * InitScorecardState. Only the fields the scorecard code reads are named. */
typedef struct ScorecardContext {
    struct PadSlot *pads[4]; /* 0x00: the four ports' pads */
    u8 pad10[4];
    f32 timer;              /* 0x14: seconds until the screen moves on by itself */
    u8 viewMode;            /* 0x18: 0 = ranking, 1 and 2 = head to head (2 = the Match Play card) */
    u8 state;               /* 0x19: a ScorecardStep */
    u8 delay;               /* 0x1A: ticks to wait in the current step */
    u8 rowsShown;           /* 0x1B: player rows popped in so far */
    u8 playerCount;         /* 0x1C */
    u8 digitTotal;          /* 0x1D */
    u8 scroll;              /* 0x1E: the tile grid's scroll, low bits */
    u8 holeCount;           /* 0x1F: holes played so far */
    u8 holeIcons[2][4];     /* 0x20: per player, per hole: 0 lost, 1 tied, 2 won */
    u32 gradientTop;        /* 0x28 */
    u32 gradientBottom;     /* 0x2C */
    ScorecardSprite sprites[9]; /* 0x30 */
    u8 digits[4][5];        /* 0x1E0 */
    u8 digitCount[4];       /* 0x1F4 */
    u8 rank[4];             /* 0x1F8 */
    u16 playerId[4];        /* 0x1FC */
} ScorecardContext;

extern ScorecardContext *g_scorecardContext;


#endif
