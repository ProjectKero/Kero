#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/ResetConfigStateByte2.h"
#include "game/fn_8006E288.h"

extern u8 lbl_80263DA8[0x10];

/**
 * @note Address: 0x8006E288
 * @note Size: 0x5C
 *
 * Returns 0 while g_gameStateIndex == GAME_STATE_SUDDEN_DEATH, else 0x7fff if
 * lbl_80263DA8's own +0x2 byte is 0, else the clamped (to +/-0x7fff)
 * absolute difference between lbl_80263DA8's own +0xc and +0x8 s32
 * fields. Same lbl_80263DA8 global as MaybeResetConfigStateByte2 below
 * (sits right after lbl_80263D90's own 0x18-byte range). No caller
 * found yet. TRUE 100% via raw_bytes_match - needed the pointer
 * materialized unconditionally up front (before the early returns) and
 * a single-exit-point `result` local (preset to 0x7fff before the
 * subtraction, overwritten only in the in-range case) to match
 * retail's register/instruction scheduling. Real signature has an s32
 * argument (see game/fn_8006E288.h) even though this body never reads
 * it.
 */
s32 fn_8006E288(s32 arg) {
    u8 *ptr = lbl_80263DA8;
    s32 a;
    s32 result;
    s32 diff;

    if (g_gameStateIndex == GAME_STATE_SUDDEN_DEATH) {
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
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Byte-identical shape to MaybeResetConfigStateByte
 * (game/ResetConfigStateByte.c), but targets a different, adjacent
 * global (lbl_80263DA8 sits right after lbl_80263D90's own 0x18-byte
 * range). Sole bl caller at 0x8002ACAC
 * (MaybeForwardActorInitValue8, game/ActorEventHandlerCluster_8002AC68.c).
 * Real signature has an s32 argument (see game/ResetConfigStateByte2.h)
 * even though this body never reads it.
 */
void MaybeResetConfigStateByte2(s32 value) {
    lbl_80263DA8[0] = 0;
}
