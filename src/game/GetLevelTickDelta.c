#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/ResetConfigStateByte2.h"
#include "game/GetLevelTickDelta.h"

extern u8 lbl_80263DA8[0x10];

/**
 * @note Address: 0x8006E288
 * @note Size: 0x5C
 * @note Match: 100% (fuzzy)
 *
 * Returns 0 while g_gameStateIndex == GAME_STATE_ATTRACT_MODE, else 0x7fff if
 * lbl_80263DA8's own +0x2 byte is 0, else the clamped (to +/-0x7fff) absolute
 * difference between lbl_80263DA8's own +0xc and +0x8 s32 fields. Same
 * lbl_80263DA8 global as ResetConfigStateByte2 below. Real signature has an
 * s32 argument (see game/GetLevelTickDelta.h) even though this body never reads it.
 */
s32 GetLevelTickDelta(s32 arg) {
    u8 *ptr = lbl_80263DA8;
    s32 a;
    s32 result;
    s32 diff;

    if (g_gameStateIndex == GAME_STATE_ATTRACT_MODE) {
        return 0;
    }
    if (ptr[2] == 0) {
        return 0x7fff;
    }
    a = *(s32 *) (ptr + 0x8);
    result = 0x7fff;
    diff = *(s32 *) (ptr + 0xc) - a;
    if (diff < 0) {
        diff = -diff;
    }
    if (diff <= 0x7fff) {
        result = diff;
    }
    return result;
}

/**
 * @note Address: 0x8006E2E4
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Clears lbl_80263DA8[0]. Real signature has an s32 argument (see
 * game/ResetConfigStateByte2.h) even though this body never reads it.
 */
void ResetConfigStateByte2(s32 value) {
    lbl_80263DA8[0] = 0;
}
