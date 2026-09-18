#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/SaveSlotState.h"
#include "game/fn_80026D7C.h"


/**
 * @note Address: 0x8002A850
 * @note Size: 0x134
 * @note Match: 58.58% (fuzzy)
 *
 * Entry 457 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `record`/`stack` are dead. Counts how many of
 * `g_currentSaveSlot`'s `unk6`/`unk7`/`unk8` bytes are non-zero, then
 * for each of `unk9`..`unk23` (15 bytes): if the byte is 2 it becomes
 * 3, if it's 1 it becomes 2 (else unchanged), and each byte that ends
 * up > 2 also increments the count. If the final count reaches 12,
 * calls `fn_80026D7C(0x2D)`.
 *
 * CORRECTED 2026-09-10 (was 376 bytes vs retail's real 308, not just a
 * register tie-break as the old comment claimed): the old comment
 * mischaracterized the gap as "indexed vs pointer-walk" codegen, but
 * retail's real disasm shows a genuine SOURCE-LEVEL unroll - a `for`
 * loop over 5 groups of 3 (matching this range's real 15 = 3*5 byte
 * count), with the group-relative offsets 9/10/11 hand-repeated 3 times
 * per group body rather than a single inner loop over 15 elements. This
 * is the same "retail duplicates a branch/case's logic per-case instead
 * of sharing one block" pattern documented elsewhere in this project
 * (see [[kero_branch_duplication_pattern]]). Improved from 376 to 300
 * bytes (retail 308) by materializing each group's 3 byte offsets into
 * named locals (nudges MWCC toward the `lbzx`/`stbx` indexed form retail
 * uses for 2 of the 3 per-group accesses) and caching each loaded byte
 * into `val` before comparing. The remaining gap is retail reusing ONE
 * `cmpwi val,2`'s condition flags for both the `==2` and the implicit
 * `>2`/no-op branch (`beq`+`bge` off a single compare), which this
 * function's own `if/else if` shape doesn't reproduce (tried an
 * equivalent `switch` - regressed to 324 bytes, reverted) - a real
 * codegen tie-break, not chased further.
 */
void OpAdvanceSoundEngineByteCountersAndNotify(ActorEventRecord *record, void *stack) {
    u8 *state = (u8 *) g_currentSaveSlot;
    s32 count = 0;
    s32 i;

    if (state[6] != 0) {
        count++;
    }
    if (state[7] != 0) {
        count++;
    }
    if (state[8] != 0) {
        count++;
    }

    for (i = 0; i < 5; i++) {
        s32 base = i * 3;
        s32 idx0 = base + 9;
        s32 idx1 = base + 10;
        s32 idx2 = base + 11;
        u8 val;

        val = state[idx0];
        if (val == 2) {
            state[idx0] = 3;
        } else if (val == 1) {
            state[idx0] = 2;
        }
        if (state[idx0] > 2) {
            count++;
        }

        val = state[idx1];
        if (val == 2) {
            state[idx1] = 3;
        } else if (val == 1) {
            state[idx1] = 2;
        }
        if (state[idx1] > 2) {
            count++;
        }

        val = state[idx2];
        if (val == 2) {
            state[idx2] = 3;
        } else if (val == 1) {
            state[idx2] = 2;
        }
        if (state[idx2] > 2) {
            count++;
        }
    }

    if (count >= 12) {
        fn_80026D7C(0x2d);
    }
}
