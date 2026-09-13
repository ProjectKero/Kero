#include <dolphin/types.h>
#include "game/fn_80026D7C.h"
#include "game/SaveSlotState.h"
#include "game/MaybeSetUnlockFlag.h"

/**
 * @note Address: 0x80026D7C
 * @note Size: 0xB0
 *
 * First-time decompile of a previously fully-unclaimed gap. Real,
 * near-duplicate sibling of game/ActorEventHandlerCluster_80026A30.c's
 * own OpUnlockBottleCapAndAdvanceMilestone (address-contiguous right
 * before this function) - identical Bottle Cap unlock-bit-set +
 * milestone-counter logic, but taking the Bottle Cap ID directly as a
 * plain argument instead of an ActorEventRecord stack slot, and with
 * NO NULL check on `g_currentSaveSlot` (confirmed via disasm - this
 * function dereferences it unconditionally). See that file's own top
 * comment for the full real behavior writeup (bit `a & 7` of byte
 * g_currentSaveSlot[(a>>3)+0x32]; on a newly-unlocked cap, increments
 * the +0xF8 milestone counter, capped at 30, firing
 * MaybeSetUnlockFlag(1)/(4)/(6) on crossing 10/20/30).
 *
 * TRUE 100% match (report.json), first pass.
 */
void fn_80026D7C(s32 a) {
    s32 mask;
    u8 *snd = (u8 *) g_currentSaveSlot;

    {
        u8 byteVal = snd[(a >> 3) + 0x32];
        mask = 1 << (a & 7);

        if (byteVal & mask) {
            return;
        }
        snd[(a >> 3) + 0x32] |= mask;
    }

    *((u8 *) g_currentSaveSlot + 0x6E) = 1;

    if (((SaveSlotData *) g_currentSaveSlot)->bottleCapMilestoneCount >= 0x1E) {
        return;
    }
    (((SaveSlotData *) g_currentSaveSlot)->bottleCapMilestoneCount)++;

    if (((SaveSlotData *) g_currentSaveSlot)->bottleCapMilestoneCount >= 0xA) {
        MaybeSetUnlockFlag(1);
    }
    if (((SaveSlotData *) g_currentSaveSlot)->bottleCapMilestoneCount >= 0x14) {
        MaybeSetUnlockFlag(4);
    }
    if (((SaveSlotData *) g_currentSaveSlot)->bottleCapMilestoneCount >= 0x1E) {
        MaybeSetUnlockFlag(6);
    }
}
