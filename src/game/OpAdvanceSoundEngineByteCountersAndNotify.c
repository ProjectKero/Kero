#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/SaveSlotState.h"
#include "game/UnlockBottleCap.h"


/**
 * @note Address: 0x8002A850
 * @note Size: 0x134
 * @note Match: 71.99% (fuzzy)
 *
 * Entry 457 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `record`/`stack` are dead. Counts how many of
 * `g_currentSaveSlot`'s `unk6`/`unk7`/`unk8` bytes are non-zero, then
 * for each of `unk9`..`unk23` (15 bytes): if the byte is 2 it becomes
 * 3, if it's 1 it becomes 2 (else unchanged), and each byte that ends
 * up > 2 also increments the count. If the final count reaches 12,
 * calls `UnlockBottleCap(0x2D)`.
 *
 * Retail writes the three byte updates of each group out by hand (a
 * `switch` on the byte, as an int) inside a loop of 5 groups.
 *
 * NonMatching: retail keeps the constants 2 and 3 in registers, addresses
 * the bytes by index register (lbzx/stbx) where this compile uses
 * displacements, and numbers the count and state registers differently.
 */
void OpAdvanceSoundEngineByteCountersAndNotify(ActorEventRecord *record, void *stack) {
    u8 *state = (u8 *) g_currentSaveSlot;
    s32 count = 0;
    s32 i;
    s32 base;

    if (state[6] != 0) {
        count++;
    }
    if (state[7] != 0) {
        count++;
    }
    if (state[8] != 0) {
        count++;
    }

    for (i = 0, base = 0; i < 5; i++, base += 3) {
        s32 idx;
        s32 val;

        idx = base + 9;
        val = state[idx];
        switch (val) {
        case 2:
            state[idx] = 3;
            break;
        case 1:
            state[idx] = 2;
            break;
        }
        if (state[idx] > 2) {
            count++;
        }

        idx = base + 10;
        val = state[idx];
        switch (val) {
        case 2:
            state[idx] = 3;
            break;
        case 1:
            state[idx] = 2;
            break;
        }
        if (state[idx] > 2) {
            count++;
        }

        idx = base + 11;
        val = state[idx];
        switch (val) {
        case 2:
            state[idx] = 3;
            break;
        case 1:
            state[idx] = 2;
            break;
        }
        if (state[idx] > 2) {
            count++;
        }
    }

    if (count >= 12) {
        UnlockBottleCap(0x2d);
    }
}
