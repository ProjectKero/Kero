#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/PlayUISound.h"
#include "game/ScaleRecord.h"
#include "game/fn_800A2114.h"
#include "game/IsScaleRecordFinished.h"

extern const f32 lbl_8029C8C8; /* confirmed 0.5f constant, .sdata2:0x8029C8C8 */
extern const f32 lbl_8029C8D8; /* confirmed 0.0f constant, .sdata2:0x8029C8D8 - same
                             reset value SetLevelSubState.c's own +0x70C write uses */

/**
 * @note Address: 0x800085E0
 * @note Size: 0x104
 * @note Match: 100% (fuzzy)
 *
 * `LevelSubStateFn table[11]` (game/LevelStateUpdate.c's own `table` at
 * `lbl_80164760+0x14`, indexed directly by `g_levelData[0]`) - reached
 * purely through that data table's indirect `bctrl` dispatch, no direct
 * `bl` caller. Real signature is `LevelSubStateFn`
 * (`s32 (*)(void*, PadSlot*, void*, f32)`, see game/LevelStateUpdate.c);
 * only `ctx` (arg0) and `dt` (arg3, float) are read - `pad`/`table` are
 * dead.
 *
 * Two-phase per-frame body, gated by `ctx+2` (the "phase" scratch byte
 * `SetLevelSubState` zeroes on every sub-state transition):
 *
 * Phase 0 (first frame in this sub-state): records the currently active
 * player (`g_levelData[0xE]`) as the next entry in `g_levelData`'s
 * finisher-order list at `g_levelData+0x10+g_levelData[0xD]`, increments
 * that finisher count (`+0xD`), and marks that player's own
 * `PlayerRecord.field0x16` (the "draw other players" visibility flag -
 * see game/GameState.h) so the per-frame draw loop stops rendering them -
 * a player just finished, taken off the course and logged into finish
 * order. Also writes the literal 4 to `ctx+0x778` (a scratch field
 * game/LevelStateUpdate.c separately reads back against the literal 6
 * while sub-state 6 is active). Rebuilds record-type 4's ~0x88-byte
 * curve/range descriptor into this level's already-allocated "resolved
 * course handle" (`*(ScaleRecord**)(ctx+0x85F4)`, see game/ScaleRecord.h)
 * via `fn_800A2114`, resets the sub-state's own `+0x70C` float timer to
 * 0.0f, then advances the phase to 1.
 *
 * Phase 1 (every subsequent frame): accumulates the per-frame delta time
 * (`dt`) into `+0x70C` until it reaches >= 0.5s, then plays UI sound
 * 0x174 and advances the phase again (past 1, so this branch never
 * re-fires).
 *
 * Every frame regardless of phase: calls `IsScaleRecordFinished` on that
 * same resolved-course handle, and once it reports true, ORs
 * `0x10000000` into `ctx+4` and returns 0; otherwise returns -1. The
 * completion signal lives in the `ctx+4` flag bit rather than the return
 * value, which never itself drives a sub-state transition (per
 * `UpdateLevelState`'s own dispatch rules).
 */
s32 UpdateChampionCompletionPhase(void *arg0, PadSlot *pad, void *table, f32 dt) {
    u8 *ctx = (u8 *) arg0;

    if (ctx[2] == 0) {
        u8 *ld = (u8 *) g_levelData;

        ld[ld[0xD] + 0x10] = ld[0xE];
        (ld + ld[0xE] * sizeof(PlayerRecord))[0x16] = 1;
        ld[0xD] = ld[0xD] + 1;
        ctx[0x778] = 4;
        fn_800A2114(*(ScaleRecord **) (ctx + 0x85F4), 4, 0);
        *(f32 *) (ctx + 0x70C) = lbl_8029C8D8;
        ctx[2] = ctx[2] + 1;
    } else if (ctx[2] == 1) {
        *(f32 *) (ctx + 0x70C) = *(f32 *) (ctx + 0x70C) + dt;
        if (*(f32 *) (ctx + 0x70C) >= lbl_8029C8C8) {
            MaybePlayUISound(0x174);
            ctx[2] = ctx[2] + 1;
        }
    }

    if (IsScaleRecordFinished(*(ScaleRecord **) (ctx + 0x85F4)) != 0) {
        *(u32 *) (ctx + 4) |= 0x10000000;
        return 0;
    }
    return -1;
}
