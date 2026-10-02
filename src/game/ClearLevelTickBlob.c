#include <dolphin/types.h>
#include <string.h>
#include "game/ClearLevelTickBlob.h"

extern u8 lbl_80263DA8[0x10]; /* real backing storage: game/DolphinRuntimeState.c's own `u8 lbl_80263DA8[0x10]` - see game/GetLevelTickDelta.c/fn_8006E1CC.c/fn_8006DEA4.c for the confirmed per-field usage. */

/**
 * @note Address: 0x8006E3AC
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Zeroes all 0x10 real bytes of lbl_80263DA8.
 */
void ClearLevelTickBlob(void) {
    memset(lbl_80263DA8, 0, 0x10);
}
