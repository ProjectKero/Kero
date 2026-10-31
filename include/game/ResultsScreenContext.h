#ifndef GAME_RESULTSSCREENCONTEXT_H
#define GAME_RESULTSSCREENCONTEXT_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/Character.h"
#include "game/DrawFloatUvRectQuad.h"
#include "game/DrawQuad.h"
#include "game/GameSystem.h"
#include "game/PadTriggerPopup.h"
#include "game/TextBanner.h"
#include "game/TextureCacheEntry.h"
#include "game/TexObjCache.h"
#include "game/TypewriterText.h"
#include "game/WidgetRecord.h"
#include "game/WidgetRecords.h"

/* ResultsScreenContext.phase: an index into g_resultsPhaseHandlers (the script moves between phases with SetResultsPhase). */
typedef enum ResultsPhase {
    RESULTS_PHASE_LEAVE = 0,
    RESULTS_PHASE_IDLE = 1,
    RESULTS_PHASE_FADE_OUT = 2,
    RESULTS_PHASE_DIGIT_REVEAL = 3,
    RESULTS_PHASE_DIGIT_ROLL = 4,
    RESULTS_PHASE_TALLY = 5,
    RESULTS_PHASE_POPUP = 6,
    RESULTS_PHASE_MONEY_COUNT = 7
} ResultsPhase;

/* One digit of a rolling score counter (8 bytes): the digit shows `cur` sliding
 * into `next` by `roll` (0..1), and rolls from `from` to `to`; 0xFF is a blank. */
typedef struct ScoreDigit {
    f32 roll;  /* 0x00 */
    u8 cur;    /* 0x04 */
    u8 next;   /* 0x05 */
    u8 from;   /* 0x06 */
    u8 to;     /* 0x07 */
} ScoreDigit;

/* ResultsScreenContext.flags */
#define RESULTS_FLAG_ROLL_DONE 1     /* every player's result has rolled in */
#define RESULTS_FLAG_ROLLING 2       /* the result roll has started */
#define RESULTS_FLAG_MESSAGE_SHOWN 4 /* messageText shows a line */
#define RESULTS_FLAG_BEST_TIME 8     /* a best time is being shown */
#define RESULTS_FLAG_SKIP_WAIT 0x10 /* the leave phase goes on without waiting for the widget; set at init, cleared once used */

/* The results screen's state, allocated (and zeroed) by
 * InitResultsState and freed when the results state exits. */
typedef struct ResultsScreenContext {
    u8 phase;                        /* 0x00: a ResultsPhase */
    u8 prevPhase;                    /* 0x01 */
    u8 phaseStep;                    /* 0x02: the step within the phase; cleared on every phase change */
    u8 demoIndex;                    /* 0x03: g_levelTransitionParams.demoIndex; picks the g_demoCatPaths archive */
    u32 flags;                       /* 0x04: bit 2 set while messageText shows a line */
    f32 timer;                       /* 0x08: seconds in the current phase */
    WidgetRecord *widget;            /* 0x0C: from AllocWidgetRecord */
    PadTriggerPopupRecord *popup;    /* 0x10: the phase's prompt popup */
    void *popupWidget;               /* 0x14: from SetupHelpPopupWidget */
    s32 characterCount;              /* 0x18: characters spawned by SpawnCharacterActor */
    Actor *characterParts[7][3];     /* 0x1C: each character's model actors; [5][0] and [6][0] are the "item" and "box" props */
    PadSlot *pads[4];                /* 0x70 */
    TextureCacheEntry texCache[2];   /* 0x80 */
    void *awardTexBuffer;            /* 0x98: the loaded award texture archive */
    u8 pad9C[0x13B8 - 0x9C];         /* 0x9C */
    u8 demoLoadState;                /* 0x13B8: set to 2 once LoadResultsDemoArchive has run; nothing reads it */
    TextBanner *banners[4];    /* 0x13BC */
    TypewriterText *messageText;     /* 0x13CC */
    Actor *sfxEmitter;               /* 0x13D0: the looping tally sound */
    s16 bestTimePlayer;              /* 0x13D4: FindBestTimePlayer's pick; -1 from init, shown when set */
    s16 winner;                      /* 0x13D6: the popup phase's pick (-2 for none), GetResultsValue's answer */
    u32 moneyCounter;                /* 0x13D8: spendable amount */
    s32 moneyStart;                  /* 0x13DC: what the tally counts up from */
    s32 moneyClamped;                /* 0x13E0: moneyCounter minus the spent amount, at most 999999 */
    u8 popupActive;                  /* 0x13E4: pad input goes to the popup while set */
    u8 rollColumn;                   /* 0x13E5: how many digit columns have settled */
    u8 bonusDigits[4][6];            /* 0x13E6: each player's score-bonus total as reversed decimal digits, 0xFF-terminated */
    u8 prevBonusDigits[4][6];        /* 0x13FE: the digits the roll starts from */
    ScoreDigit tally[4][6];          /* 0x1418: each player's six rolling digits */
} ResultsScreenContext;

extern ResultsScreenContext *g_resultsScreenContext;

/* Where a place's banner is anchored on screen. */
typedef struct ResultsPlacePosition {
    f32 x;
    f32 y;
} ResultsPlacePosition;

/* Where a results character stands on the floor of the results scene. */
typedef struct ResultsLayoutPoint {
    f32 x;
    f32 z;
} ResultsLayoutPoint;

/* The characters' floor spots, a run of 1-4 per player count (InitResultsState). */
extern ResultsLayoutPoint g_resultsLayoutPoints[10];

extern ResultsPlacePosition g_resultsPlacePositions[9];

/* The row of g_resultsPlacePositions a player count starts at (after the non-level exit reasons). */
extern u8 kResultsPlaceBase[8];

#endif
