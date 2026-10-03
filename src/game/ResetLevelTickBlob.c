#include <dolphin/types.h>
#include "game/ResetLevelTickBlob.h"

extern u8 g_levelTickState[0x10]; /* same shared blob as game/fn_8006DEA4.c/fn_8006E1CC.c/GetLevelTickDelta.c/SetLevelTickState.c's own externs */

/**
 * @note Address: 0x8006E37C
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Argument (`value`) is dead. Resets the shared `g_levelTickState` blob to
 * `{ active=1, state=4, latched=0, accum=0, snapshot=0, field0xC=0 }`.
 */
void ResetLevelTickBlob(s32 value) {
    g_levelTickState[0] = 1;
    g_levelTickState[1] = 4;
    g_levelTickState[2] = 0;
    *(s32 *) (g_levelTickState + 4) = 0;
    *(s32 *) (g_levelTickState + 8) = 0;
    *(s32 *) (g_levelTickState + 0xC) = 0;
}
