#include <dolphin/types.h>
#include "game/DolphinRuntimeState.h"


/**
 * @note Address: 0x80066E18
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * If lbl_80263D90's own offset-0 flag is set, copies its +0x8 s32 field
 * into its +0x4 field - the same +0x4 field game/GetConfigStateWord0x4.c's
 * GetConfigStateWord0x4 reads and game/SetConfigStateWord.c's sibling
 * setter writes. No confirmed caller found yet.
 */
void fn_80066E18(void) {
    if (lbl_80263D90.active != 0) {
        lbl_80263D90.threshold = lbl_80263D90.baseline;
    }
}
