#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/GameSystem.h"

extern PadSlot *g_padStatus;
extern u16 lbl_80167C78[12];

/**
 * @note Address: 0x80029F14
 * @note Size: 0x50
 *
 * Entry 13 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. Identical to fn_80029EC4.c but walks
 * `g_padStatus->trg` (newly-pressed bits) instead of `->held`.
 *
 * NonMatching, improved to 11/0x50 (was 13/0x50) via the same
 * `result, i, held`-style declaration-order fix as fn_80029EC4.c
 * (there confirmed exhaustively via decomp-permuter that no further
 * reordering closes the remaining register-rotation residual).
 */
void fn_80029F14(ActorEventRecord *record, void *list) {
    s32 result = 0;
    s32 i = 0;
    s32 trg = (s32) g_padStatus->trg;

    while (trg != 0 && i < 12) {
        if (trg & 1) {
            result |= lbl_80167C78[i];
        }
        trg >>= 1;
        i++;
    }

    record->result = result;
}
