#include <dolphin/types.h>
#include "game/MaybeExitVsSetupState.h"
#include "game/MaybeReleaseObjectPoolNodes.h"
#include "game/MaybeResetActorManager.h"
#include "game/GameHeap.h"

extern void *g_currentSaveSlot; /* see include/game/SaveSlotState.h */
extern u8 g_levelTransitionParams[0xAC]; /* see include/game/GameState.h's own extensive per-field writeup; own stride-0x24 per-player array starts at +4, confirmed via game/ResultsState.c/game/ScorecardStateUpdate.c/game/CharacterSelectState.c */
extern void *lbl_8029C100; /* the VS-Setup state's own private blob pointer, size 0x8 per symbols.txt (only the pointer word confirmed used here) - sibling of game/MaybeExitGashaponState.c's own lbl_8029C0E0 */
extern void *g_actorManager;

/* Real 1-arg signature confirmed via this call site (called with a
 * literal slot index of 1); not yet independently landed. */
extern void ClearPadSlotFlags(s32 slot);

/**
 * @note Address: 0x8008150C
 * @note Size: 0xE8
 *
 * GAME_STATE_VS_SETUP (13)'s real exit handler - see game/GameStates.c's
 * own dispatch table.
 *
 * For each of g_levelTransitionParams' own 4 stride-0x24 per-player
 * records (real absolute offsets 6/0x2a/0x4e/0x72, i.e. base+6+i*0x24),
 * unconditionally copies that player's own +1..+5 sub-fields into
 * g_currentSaveSlot's own real "recently used key cache" (+6/+7/+8, see
 * include/game/SaveSlotState.h) and the first 5 bytes of its real
 * "per-category Shop item-collection counters" (+0x19..+0x1d of the
 * +0x19..+0x22 block) - since these destination fields are never
 * re-based per iteration, only the LAST (4th) player's copy actually
 * survives in the save slot; real intent (why iterate all 4 just to
 * keep the last) not independently confirmed from this function alone.
 *
 * NonMatching, 12/59 real word diffs remaining (down from an original
 * 60/88 - see git history for the full investigation). An earlier pass's
 * doc comment here had the primary residual completely backwards: retail
 * does NOT fully unroll this function - ground-truth disasm shows a real
 * `li r0,0x2; mtctr r0; ...; bdnz` 2-iteration counted loop, with each
 * iteration body covering 2 of the 4 player copies (a `player` pointer
 * that starts at `g_levelTransitionParams+4` and advances by 0x48 =
 * 2*0x24 per iteration). Rewriting the source as a genuine `for (i=0;
 * i<2; i++)` loop with 2 unrolled per-iteration copies (matching that
 * exact shape) closed the loop-vs-unroll structural mismatch outright
 * (61/88 -> 12/59) - this project's usual "MWCC auto-unrolls a real
 * source loop" class, not the opposite direction as previously claimed.
 *
 * The remaining 12/59 gap is a genuine register-tiebreak, permuter-
 * confirmed: retail keeps the per-iteration "+1" field value in r4 and
 * the hoisted `zero` constant in r3, this compile has them swapped
 * (r3/r4 reversed) despite identical instruction order/count/values,
 * plus a 1-instruction `mtctr` scheduling-position difference. Tried by
 * hand: declaration-order permutations of `player`/`slot`/`zero`/`i`
 * (one ordering closed a separate `g_currentSaveSlot`-load-position gap,
 * 14->12 diffs; found via permuter, re-verified TRUE against the real
 * project build - see git history), a named `zero` local (no effect
 * either way vs the bare literal), and a named temp for the "+1" value
 * (no effect). Then ran decomp-permuter for real: ~77,000 iterations
 * total across 2 rounds (43,116 from the original 61/88 base, reseeded
 * from the 12/59 improvement it found, then 33,686 more) with
 * `-j 18 --best-only --stop-on-zero` - plateaued firmly at the same
 * score with zero further improvement in the 2nd round. Genuinely
 * appears unreachable from this exact C shape without a more invasive
 * structural lever (e.g. the shared-pointer-helper-function trick that
 * has closed wholesale register swaps elsewhere in this project).
 *
 * Then: ClearPadSlotFlags(1), MaybeReleaseObjectPoolNodes(g_actorManager,
 * state+0x1ce4), MaybeResetActorManager(g_actorManager), GameHeapFree(state),
 * state = NULL - the identical teardown sequence game/MaybeExitGashaponState.c
 * already established (this state's own object-pool-chain offset is
 * +0x1ce4 here vs Gashapon's +0x400 - a real, much larger state blob).
 */
void MaybeExitVsSetupState(void) {
    u8 *slot;
    u8 *player = g_levelTransitionParams + 4;
    u8 zero;
    s32 i;

    zero = 0;
    for (i = 0; i < 2; i++) {
        slot = (u8 *) g_currentSaveSlot;
        slot[0x19] = player[0x3];
        slot[0x1a] = player[0x4];
        slot[0x1b] = player[0x5];
        slot[0x1c] = player[0x6];
        slot[0x1d] = player[0x7];
        slot[6] = player[0x2] + 1;
        slot[7] = zero;
        slot[8] = zero;

        slot[0x19] = player[0x27];
        slot[0x1a] = player[0x28];
        slot[0x1b] = player[0x29];
        slot[0x1c] = player[0x2a];
        slot[0x1d] = player[0x2b];
        slot[6] = player[0x26] + 1;
        slot[7] = zero;
        slot[8] = zero;

        player += 0x48;
    }

    ClearPadSlotFlags(1);
    MaybeReleaseObjectPoolNodes((s32) g_actorManager, (u8 *) lbl_8029C100 + 0x1ce4);
    MaybeResetActorManager(g_actorManager);
    GameHeapFree(lbl_8029C100);
    lbl_8029C100 = NULL;
}
