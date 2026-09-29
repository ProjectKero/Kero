#ifndef GAME_RESULTSSCREENCONTEXT_H
#define GAME_RESULTSSCREENCONTEXT_H

#include <dolphin/types.h>
#include "game/GameSystem.h"
#include "game/ScaleRecord.h"
#include "game/TextureCacheEntry.h"
#include "game/TypewriterText.h"
#include "game/WidgetRecord.h"

/* The results screen's state, allocated (and zeroed) by
 * InitResultsState and freed when the results state exits. */
typedef struct ResultsScreenContext {
    u8 phase;                        /* 0x00: index into the results substate table */
    u8 prevPhase;                    /* 0x01 */
    u8 phaseEntered;                 /* 0x02: cleared on every phase change */
    u8 unk03;                        /* 0x03: g_levelTransitionParams.field3 */
    u32 flags;                       /* 0x04: bit 2 set while messageText shows a line */
    u8 pad08[4];                     /* 0x08 */
    WidgetRecord *widget;            /* 0x0C: from AllocWidgetRecord */
    u8 pad10[4];                     /* 0x10 */
    void *popupWidget;               /* 0x14: from SetupHelpPopupWidget */
    s32 characterCount;              /* 0x18: characters spawned by SpawnCharacterActor */
    void *characterParts[7][3];      /* 0x1C: each character's model actors */
    PadSlot *pads[4];                /* 0x70 */
    TextureCacheEntry texCache[2];   /* 0x80 */
    void *awardTexBuffer;            /* 0x98: the loaded award texture archive */
    u8 pad9C[0x13BC - 0x9C];         /* 0x9C */
    ScaleRecord *scaleRecords[4];    /* 0x13BC */
    TypewriterText *messageText;     /* 0x13CC */
    u8 pad13D0[4];                   /* 0x13D0 */
    union {
        s32 unk13D4;                 /* 0x13D4: set to -1 by init */
        struct {
            s16 unk13D4Hi;           /* 0x13D4 */
            s16 winner;              /* 0x13D6: the player with the best time, set by fn_8006FA00 */
        };
    };
    u32 moneyCounter;                /* 0x13D8: spendable amount */
    u8 pad13DC[4];                   /* 0x13DC */
    s32 moneyClamped;                /* 0x13E0: moneyCounter minus the spent amount, at most 999999 */
    u8 popupActive;                  /* 0x13E4: pad input goes to the popup while set */
    u8 pad13E5;                      /* 0x13E5 */
    u8 bonusDigits[4][6];            /* 0x13E6: each player's score-bonus total as reversed decimal digits, 0xFF-terminated */
    u8 pad13FE[0x14D8 - 0x13FE];     /* 0x13FE */
} ResultsScreenContext;

extern ResultsScreenContext *g_resultsScreenContext;

#endif
