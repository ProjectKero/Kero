#ifndef _GAME_FN_800CD3C8
#define _GAME_FN_800CD3C8

#include <dolphin/types.h>

/* Real 1st-param type confirmed s32, not u16 - game/PlayUISound.c's own
 * verified-matching call site passes a real s32 `soundId` straight
 * through with no clrlwi/extsb truncation instruction, which a genuine
 * u16 parameter would force. Masks arg2/arg3 to u8 and forwards them
 * plus a fixed 0 to fn_8010A154; still auto-blob passthrough, not
 * independently landed itself. */
void fn_800CD3C8(s32 a, u8 b, u8 c);

#endif
