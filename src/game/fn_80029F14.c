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
 * NonMatching, close (13/0x50 bytes) - same register-permutation
 * tie-break as fn_80029EC4.c.
 */
void fn_80029F14(ActorEventRecord *record, void *list) {
    s32 result = 0;
    s32 trg = (s32) g_padStatus->trg;
    s32 i = 0;

    while (trg != 0 && i < 12) {
        if (trg & 1) {
            result |= lbl_80167C78[i];
        }
        trg >>= 1;
        i++;
    }

    record->result = result;
}
