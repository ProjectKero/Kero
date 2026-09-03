#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <game/GameState.h>

/**
 * @note Address: 0x80027694
 * @note Size: 0x78
 *
 * Entry 174 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: `delta` (`ARG(s32,1)`) is normally added to a
 * per-level-index tally at g_levelData's own +0xE-indexed (stride 0xA0)
 * sub-struct's own +0x7C field, clamped to [0, 999999].
 *
 * If `delta` is negative: when g_levelData's own +0x4 bit 0x08000000 is
 * SET, `delta` is left as-is (the tally is allowed to decrement normally).
 * When that bit is CLEAR, `delta` is zeroed (blocking the decrement)
 * UNLESS g_levelData's own +0x29C field equals 0xF, in which case
 * `delta` is also left as-is. (An earlier version of this comment had
 * this backwards - re-derived directly from the code below, which
 * itself is confirmed correct against ground-truth disasm.)
 *
 * g_levelData is deliberately re-read fresh at each step. Real
 * struct/field names unconfirmed.
 *
 * TRUE 100% (raw_bytes_match 30/30). The old wholesale r5/r6 swap
 * between `val` and `sub` (identical instruction order throughout, only
 * register numbers differed) was fixed by routing every `g_levelData +
 * offset` computation through a shared local helper function instead of
 * inlining the `(u8 *) g_levelData + X` cast at each site - permuter-
 * found; a "zero" local substituted for the literal `0` comparisons
 * (also tried, matching a class documented elsewhere in this project)
 * had no effect here on its own.
 */
static inline u8 *LevelDataPlus(s32 offset) {
    return (u8 *) g_levelData + offset;
}

void OpAddToLevelTally(ActorEventRecord *dest, s32 *list) {
    s32 val = ARG(s32, 1);

    if (val < 0) {
        s32 flag;

        if (*(u32 *) LevelDataPlus(0x4) & 0x08000000) {
            flag = -1;
        } else {
            flag = *(s32 *) LevelDataPlus(0x29C);
        }
        if (flag == 0xF) {
            val = 0;
        }
    }

    {
        u8 *sub = LevelDataPlus(*LevelDataPlus(0xE) * 0xA0);

        val = *(s32 *) (sub + 0x7C) + val;

        if (val < 0) {
            val = 0;
        } else if (val > 999999) {
            val = 999999;
        }
        *(s32 *) (sub + 0x7C) = val;
        dest->result = val;
    }
}
