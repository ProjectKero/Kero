#include <dolphin/types.h>
#include "game/MaybeExitVsArenaState.h"
#include "game/MaybeResetActorManager.h"
#include "game/GameHeap.h"
#include "game/UpdateVsArenaSetupState.h"

extern VsArenaSetupState *lbl_8029C198; /* VsArenaSetupState's own real backing storage global, see game/MaybeInitVsArenaState.c's own extern comment. Retyped from void* to VsArenaSetupState* 2026-09-11 once game/MaybeUpdateVsArenaState.c confirmed the real struct type (include/game/UpdateVsArenaSetupState.h) - most of the fields THIS function reads (+0x65..0x80) still aren't individually named there yet, kept as raw offset casts below. */
extern void *g_currentSaveSlot; /* see include/game/SaveSlotState.h */
extern u8 g_levelTransitionParams[0xAC]; /* see include/game/GameState.h's own extensive per-field writeup; own stride-0x24 per-player array starts at +4, confirmed via game/ResultsState.c/game/ScorecardStateUpdate.c/game/CharacterSelectState.c - this function WRITES into it (the inverse direction of game/MaybeExitVsSetupState.c, which reads it) */
extern void *g_actorManager;

/**
 * @note Address: 0x800C4CA4
 * @note Size: 0x1A4
 *
 * GAME_STATE_VS_ARENA (20)'s real exit handler - see game/GameStates.c's
 * own dispatch table. If the VsArenaSetupState's own +0x42 byte is
 * zero, skips straight to the teardown below. Otherwise, for each of 4
 * holes (i = 0..3), copies real per-hole VS-Arena play-state fields
 * into g_levelTransitionParams' own stride-0x24 per-player record array
 * (base +4+i*0x24) - the results/podium screen's own input data - AND,
 * duplicating the SAME "only the last iteration survives" overwrite
 * pattern game/MaybeExitVsSetupState.c already established, into
 * g_currentSaveSlot's own real "recently used key cache" (+6/+7/+8) and
 * the first 5 bytes of its "Shop item-collection counters" (+0x19-0x1d,
 * see include/game/SaveSlotState.h). None of the source-side
 * VsArenaSetupState field offsets used here (+0x65..0x80) have been
 * independently confirmed/named by the sibling VS-Arena functions yet -
 * kept as raw offset casts rather than guessed field names. Also writes
 * g_levelTransitionParams[0] (2 or 4, keyed by state's own +0x65 byte)
 * and g_levelTransitionParams[2] (state's own +0x66 byte, +1) once,
 * before the per-hole loop.
 *
 * Finishes with ClearPadSlotFlags(0x1f), MaybeResetActorManager,
 * GameHeapFree(state), state = NULL - the same teardown shape as the 5
 * sibling state-exit handlers landed earlier this session, though this
 * one clears ALL pad slots (mask 0x1f) rather than just slot 1.
 *
 * NonMatching, honest first-cut only - 94/116 real word diffs (elfutil.py
 * diff_symbol), NOT close to matching yet. Every real value/field-offset
 * read and every destination write is confirmed present and correctly
 * sourced via direct disasm cross-check (no logic/field-offset bugs
 * found), but retail's real per-hole write-interleaving order and
 * register reuse pattern differ substantially from this straightforward
 * transcription - retail appears to read each hole's own "outcome" byte
 * (+0x78) ONCE and reuse it across all 5 threshold comparisons via a
 * widening cmplwi chain on one register, and interleaves the
 * g_levelTransitionParams vs g_currentSaveSlot writes in a different
 * relative order than this file's own per-threshold pairing. Not
 * restructured further this pass - a genuine future target, likely
 * needing either m2c assistance or a scoped permuter run once the
 * simpler write-ordering hypothesis is worked out by hand.
 */
void MaybeExitVsArenaState(void) {
    void *state = lbl_8029C198;
    u8 *slot = (u8 *) g_currentSaveSlot;

    if (*(u8 *) ((u8 *) state + 0x42) != 0) {
        s32 i;

        g_levelTransitionParams[0] = (*(u8 *) ((u8 *) state + 0x65) != 0) ? 4 : 2;
        g_levelTransitionParams[2] = *(u8 *) ((u8 *) state + 0x66) + 1;

        for (i = 0; i < 4; i++) {
            u8 *dest = &g_levelTransitionParams[4 + i * 0x24];
            u8 *holeInfo = (u8 *) state + i;
            u8 *perHoleExtra = (u8 *) state + i * 5;
            u8 outcome = holeInfo[0x78];
            u8 v;

            v = (outcome < 1) ? 0 : perHoleExtra[0x7c] + 1;
            dest[3] = v;
            slot[0x19] = v;

            v = (outcome < 2) ? 0 : perHoleExtra[0x7d] + 1;
            dest[4] = v;
            slot[0x1a] = v;

            v = (outcome < 3) ? 0 : perHoleExtra[0x7e] + 1;
            dest[5] = v;
            slot[0x1b] = v;

            v = (outcome < 4) ? 0 : perHoleExtra[0x7f] + 1;
            dest[6] = v;
            slot[0x1c] = v;

            v = (outcome < 5) ? 0 : perHoleExtra[0x80] + 1;
            dest[7] = v;
            slot[0x1d] = v;

            dest[0] = holeInfo[0x6c];
            dest[2] = holeInfo[0x70];

            v = holeInfo[0x67];
            dest[8] = (v > 4) ? 0 : v;

            slot[6] = dest[2] + 1;
            slot[7] = 0;
            slot[8] = 0;

            dest[0xa] = holeInfo[0x74];
        }
    }

    ClearPadSlotFlags(0x1f);
    MaybeResetActorManager(g_actorManager);
    GameHeapFree(state);
    lbl_8029C198 = NULL;
}
