#include <dolphin/types.h>
#include "game/fn_80086648.h"

extern s32 lbl_8029BD60;
extern s32 lbl_8029BD64;
extern s32 lbl_8029C110;
extern s32 lbl_8029C114;
extern s32 lbl_8029C12C;
extern s32 lbl_8029C130;

/**
 * @note Address: 0x80086624
 * @note Size: 0x54
 * @note Match: 100% (fuzzy)
 *
 * Resets 6 s32 globals: lbl_8029BD60/lbl_8029BD64 to -1,
 * lbl_8029C110/lbl_8029C114/lbl_8029C12C/lbl_8029C130 to 0. Confirmed
 * caller is fn_80042700 (game/ResetLevelExitGlobals.c), called
 * unconditionally as the first step of ExitLevelState
 * (game/LevelStateExit.c). Real per-global meaning unconfirmed. True
 * 100%. Graduated out of the sweep pile.
 */
void fn_80086624(void) {
    lbl_8029BD60 = -1;
    lbl_8029BD64 = -1;
    lbl_8029C114 = 0;
    lbl_8029C130 = 0;
    lbl_8029C12C = 0;
    lbl_8029C110 = 0;
}

/**
 * @note Address: 0x80086648
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Retail-contiguous sibling of fn_80086624 above: resets just
 * lbl_8029C110 (one of the 6 globals above) to 0 and returns 1.
 */
s32 fn_80086648(void) {
    lbl_8029C110 = 0;
    return 1;
}
