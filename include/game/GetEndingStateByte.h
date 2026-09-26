#ifndef _GAME_GETENDINGSTATEBYTE
#define _GAME_GETENDINGSTATEBYTE

#include <dolphin/types.h>

void MaybeDrawBoundTextureQuad(void *ctx);
s32 GetEndingStateByte(void);

/* The ending-state blob pointer: a 0x70-byte GameHeapAlloc'd blob zeroed
 * by MaybeInitEndingState, freed and NULLed by MaybeExitEndingState. */
extern void *lbl_8029C170;

#endif
