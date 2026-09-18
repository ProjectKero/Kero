#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/NewGameSetup.h"

extern s16 lbl_8029C070; /* see game/LogoState.c's own declaration - "pending state param" */

/**
 * @note Address: 0x80095B94
 * @note Size: 0x68
 * @note Match: 84.42% (fuzzy)
 *
 * `lbl_8016E77C[4]` - Attract Mode's own dispatch-table slot 4, called as
 * `(ctx, pad, dt)` like every sibling entry (see game/LevelStateUpdateAttractMode.c's
 * own typedef comment) though only `ctx` is actually read here.
 *
 * Real behavior: re-invokes `StartNewGameSetup` (the SAME "auto-start a
 * random attract-mode session" entry point `game/TitleScreenState.c`'s own
 * 30-second idle timeout and `game/NewGameSetup.c`'s own top comment
 * document) from INSIDE this already-running state. If it fails (returns
 * 0 - all 4 of its own per-tick stages already ran, nothing left to do),
 * bails all the way back to `GAME_STATE_LOADING` by directly setting the
 * real global transition bits (`g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING`,
 * `g_nextGameStateIndex = GAME_STATE_LOADING`, `lbl_8029C070 = 0`) - this
 * is the mechanism that lets the attract-mode demo auto-cycle to another
 * random course preview (or give up and return to the loading/hub screen)
 * entirely on its own, with no player input, confirmed in
 * include/game/GameState.h's own `GAME_STATE_ATTRACT_MODE` enum comment.
 * On success, just sets a flag bit (`ctx->4 |= 0x10000000`) - real meaning
 * of that specific bit not independently confirmed.
 *
 * Always returns 0 (both paths converge on the same `li r3, 0`) -
 * confirmed via ground-truth disasm, not an m2c guess.
 *
 * NonMatching, 10 real word diffs (our compile 96 bytes vs retail's real
 * 104 bytes) - the first 3 stores (`lbl_8029C070`/`g_gameStateFlags`/
 * `g_nextGameStateIndex`, reordered to match retail exactly - RESOLVED
 * a 12-diff relocation-order mismatch this way) now match byte-for-byte;
 * the remaining gap starts exactly at the `if` block's own closing branch
 * and covers the `else` branch + epilogue. Retail keeps what looks like a
 * genuinely redundant 3rd `li r3, 0` at the branch join point even though
 * r3 is already 0 from the `if` block's own stores - tried an early-
 * return-per-branch restructure (no shared join at all), which regressed
 * to 18 diffs / 100 bytes, reverted. Small residual on an otherwise
 * logic-confirmed function, not chased further.
 */
s32 UpdateAttractModeRetryPhase(void *ctx_, PadSlot *pad, f32 dt) {
    u8 *ctx = (u8 *) ctx_;

    if (StartNewGameSetup() == 0) {
        lbl_8029C070 = 0;
        g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
        g_nextGameStateIndex = GAME_STATE_LOADING;
    } else {
        *(s32 *) (ctx + 4) |= 0x10000000;
    }

    return 0;
}
