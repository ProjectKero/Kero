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
 * NonMatching, improved to 11/0x50 bytes (was 13/0x50) - logic/
 * instruction sequence matches exactly, a register-rotation residual
 * versus retail (retail: r4=result, r5=i, r6=held, r7=table pointer;
 * this compile lands `i` correctly in r5 with locals declared in
 * `result, i, held` order, but result/held/table still land one
 * register off). Ran an exhaustive decomp-permuter search over all 36
 * combinations of {declaration order} x {loop-body statement order}
 * (PERM_LINESWAP, --stop-on-zero) - best score matched this same
 * source, no exact zero found. The remaining rotation isn't reachable
 * from either axis alone; not chased further.
 */
void fn_80029EC4(ActorEventRecord *record, void *list) {
    s32 result = 0;
    s32 i = 0;
    s32 held = (s32) g_padStatus->held;

    while (held != 0 && i < 12) {
        if (held & 1) {
            result |= lbl_80167C78[i];
        }
        held >>= 1;
        i++;
    }

    record->result = result;
}
