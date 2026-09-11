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
 * NonMatching, 60/88 real word diffs, honest structural residual: retail
 * is a FULLY unrolled straight-line 4x copy with ZERO loop-control
 * instructions at all (confirmed via ground-truth disasm - no
 * `mtctr`/`bdnz` anywhere in this function's real bytes), but MWCC's own
 * -O4 optimizer RE-ROLLS this hand-written straight-line 4x-duplicated C
 * back into a real 2-iteration `mtctr`/`bdnz` counted loop (each loop
 * body covering 2 of the 4 real copies) regardless of how the 4 blocks'
 * addresses are expressed in source - tried both a shared recomputed
 * `player` pointer per block AND fully independent literal absolute
 * array indices per block (this file's current form), zero difference
 * in the compiled output either way. This is the opposite direction of
 * this project's usual "MWCC auto-unrolls a real source loop" class
 * (game/SongBankTable.c/game/MTRandom.c) - here retail's real source was
 * ALREADY fully unrolled and (for whatever compilation-context reason,
 * possibly a real code-size/register-pressure difference from
 * surrounding code not present in this isolated file) our compile
 * re-derives a loop from it. Not chased further by hand; a permuter run
 * or a structural lever (e.g. a real per-iteration side effect that
 * defeats MWCC's own repeated-block detector) is the honest next step.
 *
 * Then: ClearPadSlotFlags(1), MaybeReleaseObjectPoolNodes(g_actorManager,
 * state+0x1ce4), MaybeResetActorManager(g_actorManager), GameHeapFree(state),
 * state = NULL - the identical teardown sequence game/MaybeExitGashaponState.c
 * already established (this state's own object-pool-chain offset is
 * +0x1ce4 here vs Gashapon's +0x400 - a real, much larger state blob).
 */
void MaybeExitVsSetupState(void) {
    void *state = lbl_8029C100;
    u8 *slot = (u8 *) g_currentSaveSlot;

    slot[0x19] = g_levelTransitionParams[0x7];
    slot[0x1a] = g_levelTransitionParams[0x8];
    slot[0x1b] = g_levelTransitionParams[0x9];
    slot[0x1c] = g_levelTransitionParams[0xa];
    slot[0x1d] = g_levelTransitionParams[0xb];
    slot[6] = g_levelTransitionParams[0x6] + 1;
    slot[7] = 0;
    slot[8] = 0;

    slot[0x19] = g_levelTransitionParams[0x2b];
    slot[0x1a] = g_levelTransitionParams[0x2c];
    slot[0x1b] = g_levelTransitionParams[0x2d];
    slot[0x1c] = g_levelTransitionParams[0x2e];
    slot[0x1d] = g_levelTransitionParams[0x2f];
    slot[6] = g_levelTransitionParams[0x2a] + 1;
    slot[7] = 0;
    slot[8] = 0;

    slot[0x19] = g_levelTransitionParams[0x4f];
    slot[0x1a] = g_levelTransitionParams[0x50];
    slot[0x1b] = g_levelTransitionParams[0x51];
    slot[0x1c] = g_levelTransitionParams[0x52];
    slot[0x1d] = g_levelTransitionParams[0x53];
    slot[6] = g_levelTransitionParams[0x4e] + 1;
    slot[7] = 0;
    slot[8] = 0;

    slot[0x19] = g_levelTransitionParams[0x73];
    slot[0x1a] = g_levelTransitionParams[0x74];
    slot[0x1b] = g_levelTransitionParams[0x75];
    slot[0x1c] = g_levelTransitionParams[0x76];
    slot[0x1d] = g_levelTransitionParams[0x77];
    slot[6] = g_levelTransitionParams[0x72] + 1;
    slot[7] = 0;
    slot[8] = 0;

    ClearPadSlotFlags(1);
    MaybeReleaseObjectPoolNodes((s32) g_actorManager, (u8 *) state + 0x1ce4);
    MaybeResetActorManager(g_actorManager);
    GameHeapFree(state);
    lbl_8029C100 = NULL;
}
