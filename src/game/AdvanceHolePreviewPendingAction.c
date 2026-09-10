#include <dolphin/types.h>
#include "game/HolePreviewState.h"
#include "game/AmbientSoundChannel.h"
#include "game/GetLanguage.h"
#include "game/sweep_800BEC50.h"
#include "game/ActorEventRecord.h"
#include "m2c_macros.h"

extern void *MaybeAllocViewportState(void);
extern void MaybeMarkSlotType2(void *ctx);
extern void fn_800BEC50(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern s32 fn_800BEDD8(void *arg0, void **arg1, s32 arg2, s32 arg3);
extern u32 MaybeCreateTextWindow(s32 msgSet, s32 language, s32 a, s32 b, s32 c, s32 d);
extern void MaybeSetTextWindowBuffer(s32 *arg0, s32 arg1);
extern void fn_800BECD8(s32 *arg0);
extern void MaybeUpdateTextScrollTimer(s32 *textWindow, s32 *frameCopyPendingPtr);
extern void ReleaseGameHeapResourceEntry(void *a);
extern void fn_800BEF70(s32 *arg0);
extern void HeapFreeThunk(void *ptr);
extern void OpStartChampionOrStrokePlayPreset(ActorEventRecord *record, void *list);
extern void memset(void *dst, s32 val, s32 size);

extern void *g_currentSaveSlot; /* see include/game/SaveSlotState.h */
extern u8 g_levelTransitionParams[0xAC]; /* see include/game/GameState.h's own declaration */
extern s16 g_nextGameStateIndex;
extern s32 g_gameStateFlags;

/* Shared 32-entry "one-shot message prompt" message-set table - the SAME
 * real .data symbol (0x80167B98) game/GetGlobalStateField.c's own
 * fn_80043D68 (an already-landed, byte-exact-but-not-yet-narrowed sibling
 * of this exact idiom) indexes directly by a caller-supplied slot id;
 * here the index is computed from state->pendingAction instead (0 for
 * "no course cleared yet", 0x12 for "tutorial not yet done") - see that
 * file's own top-of-file definition (promoted from a block-scope static
 * to file scope so both real callers can share the one true symbol). */
extern void *lbl_80167B98[32];

/* AdvanceHolePreviewPendingAction (was fn_800C5E5C, real address
 * 0x800C5E5C, size 0x224) - the "not ready yet" one-shot deferred-action
 * state machine MaybeUpdateHolePreviewState (game/MaybeUpdateHolePreviewState.c)
 * runs once per catch-up tick while state->pendingAction is nonzero,
 * instead of the normal per-frame draw path.
 *
 * A 4-phase sub-state machine keyed on state->promptPhase:
 *   phase 0: arms itself (promptPhase = 1) and returns - a one-tick delay
 *     before doing any real work.
 *   phase 1: allocates a viewport (state->frameCopyPendingPtr) and, if
 *     that succeeds, starts an ambient-sound mute + a 0x280x0x1E0 frame
 *     copy (fn_800BEC50) and creates a fade-in message from
 *     lbl_80167B98's own message-set 0 (pendingAction==1, "no course
 *     cleared yet") or message-set 0x12/18 (pendingAction==2, "tutorial
 *     not yet done") via fn_800BEDD8 - on success, marks the viewport
 *     slot type-2 (MaybeMarkSlotType2) and creates the actual text
 *     window (MaybeCreateTextWindow) into state->needsInitTextRenderState,
 *     wiring its scroll buffer if created. Advances to phase 2
 *     regardless of whether alloc/create succeeded (a real one-shot
 *     retry is NOT attempted here on failure).
 *   phase 2: ticks fn_800BECD8/MaybeUpdateTextScrollTimer on the pending
 *     viewport/text window, then waits for the viewport's own +0
 *     status word to stop reporting 2 (still-active) before tearing
 *     everything down: releases the viewport's own game-heap resource
 *     entry, frees the text window if one was created, clears both
 *     tracking fields, clears g_currentSaveSlot's own +0x41 byte, and
 *     dispatches the real followup per state->pendingAction -
 *     pendingAction==1 auto-starts a default Stroke Play preset via
 *     OpStartChampionOrStrokePlayPreset (nothing else world-mapped to
 *     try yet); any other value (==2, "tutorial not yet done") instead
 *     sets the save slot's tutorial-completed bit (g_currentSaveSlot's
 *     own +0x42 & 0x40 - see include/game/SaveSlotState.h/
 *     game/MaybeUpdateHolePreviewLogic.c's own comment) and requests
 *     GAME_STATE_COURSE_SELECT (3). Advances to phase 3 (done) only once
 *     this teardown actually runs (still 2 -> stays at phase 2 forever,
 *     i.e. genuinely waits for the viewport to finish).
 *   phase 3+: no-op (falls through as an empty switch case - the state
 *     machine has finished and MaybeUpdateHolePreviewLogic is expected
 *     to clear pendingAction once it detects this).
 *
 * `pad`/`dt` are read by neither confirmed call site (always
 * `g_padStatus`/the fixed 1/30s tick constant) - real per-tick purpose
 * unconfirmed, flagged honestly rather than dropped from the signature.
 * Decompiled via m2c + ground-truth disasm cross-check.
 *
 * A follow-up decomp-permuter pass (base score 445, ~4,800 iterations,
 * -j 20, genetic mode) found ZERO score improvements of any kind over
 * the then-current base - not even an invalid/broken candidate, but
 * this was working against a genuinely buggy base a permuter can't fix
 * (it only rearranges existing statements, it can't add a missing one).
 *
 * 2026-09-10: 97.75% -> 98.92% fuzzy, a real bug fixed - phase 1's
 * `MaybeCreateTextWindow` block ran unconditionally after
 * `MaybeMarkSlotType2`, but retail's real disasm re-loads and re-checks
 * `state->frameCopyPendingPtr` for NULL right after that call and skips
 * the whole text-window block if it's now NULL (a real `lwz`+`cmplwi`+
 * `beq` sequence, not a display artifact - confirmed via rawdiff).
 * Added the matching `if (state->frameCopyPendingPtr != NULL)` guard.
 * Sole remaining residual: retail's `MaybeGetLanguage(unused)` call
 * doesn't materialize an explicit `0` for its documented-unused
 * argument (reuses whatever's already in r3 from the prior call's
 * return value), while this compile's literal `0` argument forces a
 * real `li r3,0` retail doesn't have - a genuine codegen nuance around
 * an intentionally-unused parameter, not a logic gap, not chased
 * further. */
s32 AdvanceHolePreviewPendingAction(HolePreviewState *state, PadSlot *pad, f32 dt) {
    /* permuter-found register-allocator perturbation: an aliasing local
     * (`new_var`, unused otherwise) plus a semantically-empty 64-bit
     * all-ones mask on msgSet's ternary - both no-ops, but they perturb
     * MWCC's addressing-mode/register choice into a closer match to
     * retail's real form (96 -> 86 raw diffs). Landed via the exact
     * permuter diff structure, not a hand paraphrase - see
     * kero_permuter_diff_must_be_exact memory for why that distinction
     * matters here. */
    HolePreviewState *new_var;

    switch (state->promptPhase) {
    case 0:
        state->promptPhase = 1;
        break;
    case 1:
        state->frameCopyPendingPtr = (s32 *) MaybeAllocViewportState();
        if (state->frameCopyPendingPtr != NULL) {
            s32 msgSet;

            MaybeSetAmbientSoundChannel(0, 0);
            fn_800BEC50(state->frameCopyPendingPtr, 0, 0, 0x280, 0x1E0);

            msgSet = ((state->pendingAction == 1) ? 0 : 0x12) & 0xFFFFFFFFFFFFFFFFu;
            if (fn_800BEDD8(state->frameCopyPendingPtr, &lbl_80167B98[msgSet], 0, 0) != 0) {
                MaybeMarkSlotType2(state->frameCopyPendingPtr);
            }

            if (state->frameCopyPendingPtr != NULL) {
                u32 textWindow = MaybeCreateTextWindow(msgSet, MaybeGetLanguage(0), 0x18B, 0x280, 0x1A4, 0x280);
                state->needsInitTextRenderState = textWindow;
                if (textWindow != 0) {
                    MaybeSetTextWindowBuffer((s32 *) state->needsInitTextRenderState, 1);
                }
            }
        }
        state->promptPhase += 1;
        break;
    case 2:
        fn_800BECD8(state->frameCopyPendingPtr);
        if ((new_var = state)->needsInitTextRenderState != 0) {
            MaybeUpdateTextScrollTimer((s32 *) state->needsInitTextRenderState, state->frameCopyPendingPtr);
        }

        if (*state->frameCopyPendingPtr != 2) {
            ReleaseGameHeapResourceEntry(new_var->frameCopyPendingPtr);
            fn_800BEF70(state->frameCopyPendingPtr);
            if (new_var->needsInitTextRenderState != 0) {
                HeapFreeThunk((void *) new_var->needsInitTextRenderState);
                new_var->needsInitTextRenderState = 0;
            }
            new_var->frameCopyPendingPtr = NULL;
            *((u8 *) g_currentSaveSlot + 0x41) = 0;

            if (new_var->pendingAction == 1) {
                s32 argList[2];
                memset(g_levelTransitionParams, 0, 0xAC);
                argList[0] = 1;
                argList[1] = 1;
                OpStartChampionOrStrokePlayPreset(NULL, &argList[1]);
            } else {
                memset(g_levelTransitionParams, 0, 0xAC);
                *((u8 *) g_currentSaveSlot + 0x42) |= 0x40;
                g_nextGameStateIndex = 3;
                g_gameStateFlags |= 0x1000;
            }

            new_var->promptPhase += 1;
        }
        break;
    }

    return -1;
}
