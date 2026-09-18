#ifndef _GAME_FN_8013F0F0
#define _GAME_FN_8013F0F0

#include <dolphin/types.h>
#include "game/FadeState.h"

/* g_fadeState's own draw function, DrawScreenFadeOverlay's sibling -
 * still not independently decompiled. Real disasm unconditionally reads
 * unk1/elapsed/duration at entry (no branch skips this), so every real
 * caller passes &g_fadeState. */
void fn_8013F0F0(FadeState *fadeState);

#endif
