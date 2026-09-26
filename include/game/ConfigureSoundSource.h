#ifndef _GAME_CONFIGURESOUNDSOURCE
#define _GAME_CONFIGURESOUNDSOURCE

#include <dolphin/types.h>

void ConfigureSoundSource(u32 enable);

/* The results-screen context blob: a 0x14D8-byte GameHeapAlloc'd blob
 * allocated by MaybeInitResultsState, freed and NULLed when the results
 * state exits. Holds the spendable-money counter (+0x13D8) and its
 * clamped-at-999999 copy (+0x13E0). */
extern u8 *lbl_8029C0D8;

#endif
