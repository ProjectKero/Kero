#ifndef GAME_SCORECARDCONTEXT_H
#define GAME_SCORECARDCONTEXT_H

#include <dolphin/types.h>

/* One animated value of the scorecard screen: where it is now and where it is going. */
typedef struct ScorecardTween {
    f32 value;              /* 0x00 */
    f32 target;             /* 0x04 */
    f32 unk08;              /* 0x08 */
    f32 unk0C;              /* 0x0C */
} ScorecardTween;

/* A sprite of the scorecard screen: its position and size. */
typedef struct ScorecardSprite {
    ScorecardTween x;       /* 0x00 */
    ScorecardTween y;       /* 0x10 */
    ScorecardTween size;    /* 0x20 */
} ScorecardSprite;

/* The context of game state 9 (GAME_STATE_SCORECARD), 0x204 bytes, made by
 * InitScorecardState. Only the fields the scorecard code reads are named. */
typedef struct ScorecardContext {
    u8 pad00[0x14];
    f32 unk14;              /* 0x14 */
    u8 viewMode;            /* 0x18: 0 = ranking, 1 and 2 = head to head (2 = the Match Play card) */
    u8 unk19;               /* 0x19 */
    u8 unk1A;               /* 0x1A */
    u8 pad1B;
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
    s16 playerId[4];        /* 0x1FC */
} ScorecardContext;

extern ScorecardContext *g_scorecardContext;


#endif
