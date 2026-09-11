#ifndef _GAME_RESETFONTATLAS
#define _GAME_RESETFONTATLAS

#include <dolphin/types.h>

/* Real return type is BOOL, not void - the previously-existing local
 * extern dropped it entirely (a real bug, found and fixed while landing
 * this function: real disasm computes and returns `(s32) atlas->fontTexHandle
 * >= 0` right before blr). Every existing call site (game/Message.c's
 * own ResetFontAtlases) already discards the result, so this doesn't
 * change any caller's own behavior/codegen - just corrects the
 * signature. */
BOOL ResetFontAtlas(void *atlas);

#endif
