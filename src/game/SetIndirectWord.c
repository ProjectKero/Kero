#include <dolphin/types.h>
#include "game/SetIndirectWord.h"

/**
 * @note Address: 0x8013FC14
 * @note Size: 0x8
 * @note Match: 100% (fuzzy)
 *
 * Stores `arg1` into `*arg0`. Confirmed caller is
 * game/PicwickState.c's ExitPicwickState, which passes
 * g_padRumbleChannels's own value as `arg0` (that global is declared `s32`
 * elsewhere in the project but is evidently used as a pointer-valued
 * handle here) and a 1-bit sound-mode flag as `arg1`.
 */
void SetIndirectWord(s32 *arg0, s32 arg1) {
    *arg0 = arg1;
}
