#include <dolphin/types.h>
#include "game/GameState.h"

extern f32 lbl_8029C8D8; /* confirmed 0.0f constant, .sdata2:0x8029C8D8 */

/**
 * @note Address: 0x800085AC
 * @note Size: 0x34
 * @note Match: 69.23%
 *
 * Transitions g_levelData's own leading state byte (+0x0) to `newState`:
 * no-op if `newState` is negative, and no-op if it already equals the
 * current value. On a real change, saves the old value to +0x1 (a
 * "previous sub-state" byte), zeroes +0x2, and resets a per-sub-state
 * float timer at +0x70C to 0.0f, before storing `newState` itself at
 * +0x0. This is a DIFFERENT field than the main game state machine's own
 * g_gameStateIndex/g_nextGameStateIndex/g_prevGameStateIndex (see
 * game/GameState.h) - it lives inside the level-session blob
 * (g_levelData) that game/LevelState.c's InitLevelState allocates
 * and directly seeds with the literal values 8/9 (bypassing this setter
 * for that initial entry, consistent with there being no "previous
 * sub-state"/timer to reset yet). Confirmed via ground-truth disasm
 * (reads/writes match retail exactly by relocation and immediate value).
 * Called (at least) with the literal states 4 and 6 - see
 * game/EnterLevelSubStateThunks.c's Thunk_8002764C/Thunk_80027670, both
 * still lacking any confirmed `bl` caller of their own (reached only
 * through data/indirect dispatch, same as several sibling level-state
 * thunks in this region).
 *
 * VERIFIED 2026-09-10 via elfutil.py diff --full: 3/15 raw diffs, real
 * logic 100% (every load/store offset, relocation, and immediate matches).
 * Sole residual is the `lbl_8029C8D8` (0.0f) constant load's own
 * instruction-scheduling position - retail hoists the `lfs` in between the
 * `ctx[1]=ctx[0]` and `ctx[0]=newState` stores, ours schedules it right
 * before the final `stfs`. Tried caching it in a named local both right
 * before use and at function-top (forcing early materialization) - both
 * regressed to 7-8/15 diffs (wrong register choice for `ctx`, or the load
 * hoisted above the early-return checks entirely) - reverted. Accepted
 * residual, not chased further.
 */
void SetLevelSubState(s32 newState) {
    u8 *ctx = (u8 *) g_levelData;

    if (newState < 0) {
        return;
    }
    if (newState == ctx[0]) {
        return;
    }

    ctx[1] = ctx[0];
    ctx[0] = (u8) newState;
    ctx[2] = 0;
    *(f32 *) (ctx + 0x70C) = lbl_8029C8D8;
}
