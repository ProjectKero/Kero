#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/GameSystem.h"

extern PadSlot *g_padStatus;
extern u16 lbl_80167C78[12];

/**
 * @note Address: 0x80029EC4
 * @note Size: 0x50
 *
 * Entry 14 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `list` is unused. Walks the bits of
 * `g_padStatus->held` (up to 12), OR-ing in `lbl_80167C78[i]` for every
 * set bit, and stores the combined result into `record->result`.
 *
 * NonMatching, close (13/0x50 bytes) - logic/instruction sequence
 * matches exactly, just a 3-way register permutation (r4/r6/r7) versus
 * retail; not resolved by declaration-order or pointer-walk variants
 * tried, not chased further.
 */
void fn_80029EC4(ActorEventRecord *record, void *list) {
    s32 result = 0;
    s32 held = (s32) g_padStatus->held;
    s32 i = 0;

    while (held != 0 && i < 12) {
        if (held & 1) {
            result |= lbl_80167C78[i];
        }
        held >>= 1;
        i++;
    }

    record->result = result;
}
