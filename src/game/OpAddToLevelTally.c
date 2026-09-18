#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <game/GameState.h>
#include "game/OpAddToLevelTally.h"

/**
 * @note Address: 0x80027694
 * @note Size: 0x78
 * @note Match: 100% (fuzzy)
 *
 * Entry 174 of the 508-entry g_actorEventOpcodeTable dispatch table.
 * `delta` (`stack[-1]`) is normally added to a per-level-index tally
 * at g_levelData's own +0xE-indexed (stride 0xA0) sub-struct's own
 * +0x7C field, clamped to [0, 999999]. If `delta` is negative: when
 * g_levelData's own +0x4 bit 0x08000000 is set, `delta` is left as-is
 * (decrement allowed). When that bit is clear, `delta` is zeroed
 * (blocking the decrement) unless g_levelData's own +0x29C field
 * equals 0xF, in which case `delta` is also left as-is. Every
 * `g_levelData + offset` computation is routed through the shared
 * `LevelDataPlus` helper rather than inlined at each site - required
 * to reproduce retail's real register allocation, not just style.
 */
static inline u8 *LevelDataPlus(s32 offset) {
    return (u8 *) g_levelData + offset;
}

void OpAddToLevelTally(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    s32 val = stack[-1];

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
