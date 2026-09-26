#ifndef _GAME_CONFIGURESOUNDSOURCE
#define _GAME_CONFIGURESOUNDSOURCE

#include <dolphin/types.h>

void ConfigureSoundSource(u32 enable);

/* The results-screen context blob: a 0x14D8-byte GameHeapAlloc'd blob
 * allocated by MaybeInitResultsState, freed and NULLed when the results
 * state exits. Only the money-counter fields are confirmed. */
typedef struct ResultsScreenContext {
    u8 pad_00[0x13D8]; /* 0x00: unconfirmed */
    u32 moneyCounter;  /* 0x13D8: spendable amount - OpTrySpendClampedCounterField0x13D8 spends SaveSlotData's money against it */
    u8 pad_13DC[4];    /* 0x13DC: unconfirmed */
    s32 moneyClamped;  /* 0x13E0: moneyCounter minus the spent amount, clamped at 999999 */
    u8 pad_13E4[0x14D8 - 0x13E4]; /* 0x13E4: unconfirmed */
} ResultsScreenContext;

extern ResultsScreenContext *lbl_8029C0D8;

#endif
