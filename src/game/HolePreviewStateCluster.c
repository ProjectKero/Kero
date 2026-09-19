#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/HolePreviewState.h"
#include "game/RenderPipelineState.h"
#include "game/DrawGradientQuad.h"
#include "game/DrawQuadAtCorners.h"
#include "game/DrawOffsetQuad.h"
#include "game/SetTevPresetA.h"
#include "game/Message.h"
#include "game/fn_800BEC88.h"
#include "game/MaybeInitTextRenderState.h"
#include "game/sweep_800BEC50.h"
#include "game/ScreenFadeOverlay.h"
#include "game/fn_8013F0F0.h"
#include "m2c_macros.h"
#include "game/ForwardSimpleEvent1.h"
#include "game/LanguageStringTables.h"
#include "game/ActorManager.h"

#include "game/FadeState.h"
#include <string.h>
#include "game/AmbientSoundChannel.h"
#include "game/GetLanguage.h"
#include "game/ActorEventRecord.h"
#include "game/HeapFreeThunk.h"
#include "game/MaybeAllocViewportState.h"
#include "game/MarkSlotType2.h"
#include "game/SetTextWindowBuffer.h"
#include "game/ReleaseGameHeapResourceEntry.h"
#include "game/sweep/fn_800BEC50.h"
#include "game/CreateTextWindow.h"
#include "game/MaybeUpdateTextScrollTimer.h"
#include "game/MaybeAdvanceViewportTextScrollStatus.h"
#include "game/fn_800BEDD8.h"
#include "game/fn_800BEF70.h"
#include "game/OpStartChampionOrStrokePlayPreset.h"
#include <dolphin/pad.h>
#include "game/GameSystem.h"
#include "game/PlayUISound.h"
#include "game/MTRandom.h"
#include "game/TickChampionActorManagerFrame.h"
#include "game/fn_80141044.h"
#include "game/FadeUpPicwickOverlay.h"
#include "game/SaveSlotState.h"
#include "game/DrawQuad.h"
#include "game/GameHeap.h"
#include "game/MaybeResetActorManager.h"
#include "game/SetScreenFadeOverlayThresholds.h"
#include "game/fn_800AD458.h"
#include "game/MaybeSetBgmVolume.h"
#include "game/MaybeSetSeVolume.h"
#include "game/MaybeInitHolePreviewState.h"
#include "game/game.h"
#include "game/ConfigurePadRepeatState.h"
#include "game/LevelTransitionParams.h"



extern void *lbl_8029C1A0; /* the real per-state blob pointer - see game/HolePreviewState.c's own MaybeExitHolePreviewState and game/OSInternalStateGap1a.c's own placeholder reservation */
extern s32 g_renderSlotHandleTable[]; /* the shared 640-entry render-slot-handle array, see game/LevelStateUpdate.c's own extern comment */
extern VsSetupStringTable *g_activeVsSetupStringTable; /* real shape CONFIRMED 2026-09-11 via direct string-content reads, see include/game/LanguageStringTables.h's own top comment */
extern TexturedRect lbl_80250E68[18]; /* the real aerial-map UV-atlas this screen draws its "<World> / Hole N" quads from (0x120 bytes / sizeof(TexturedRect) == 18) */
extern TexturedRect lbl_80250DA8[12]; /* the real "Course Select"/"VS Arena" mode-panel UV atlas this screen draws its scrolling background + 2 selectable panels from - 0xC0 bytes / sizeof(TexturedRect) == 12, see game/sweep_data/sweep_data_8024B138.c's own raw storage definition */
extern s32 g_frameUpdateSuspended;
extern PadSlot *g_padStatus;

/* confirmed real .sdata2 float constants, see build/GKREB2/asm/auto_09_8029C8A0_sdata2.s */
extern f32 lbl_8029EF70; /* 0.033333335, 1/30: fixed per-catch-up-frame delta */
extern f32 lbl_8029EF74; /* 0.16666667, 1/6: fadeA/fadeB "fade in" rate */
extern f32 lbl_8029EF78; /* 0.1: fadeA/fadeB "fade out" rate */
extern f32 lbl_8029EF7C; /* 0.0: timer re-arm threshold */
extern f32 lbl_8029EF80; /* 15.0 */
extern f32 lbl_8029EF84; /* 10.0 - deterministic re-arm: 10*rnd+15 */
extern f32 lbl_8029EF88; /* 2.0 */
extern f32 lbl_8029EF8C; /* 4.0 - random re-arm: 4*rnd+2 */

extern void *g_currentSaveSlot; /* see include/game/SaveSlotState.h */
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

extern u8 g_stateAssetTable[0xD0];
extern void SetScreenFadeOverlayEasingType(void *overlay, s32 easingType); /* no shared header exists project-wide for this one yet - see game/WaitAndFadeSaveScreenTransition.c's own copy of this same extern */
extern void ForwardZeroArgToSetSoundModeByte(s32 unused); /* real void(void) (game/StereoMonoModeThunk.c) - this call site's own dead-r3 setup reproduced as a 1-arg local extern, same technique game/OptionsMenu.c's own copy of this extern already documents */

/* permuter-found register-allocator perturbation (see this function's own
 * doc comment) - the bare `(u8 *) g_actorManager + 0x4C` expression forces
 * a different addressing strategy through this indirection than an
 * inline addition does, even though the two are semantically identical.
 * DELIBERATELY kept as this raw offset-cast idiom (NOT converted to
 * `g_actorManager->shapeTable`, unlike every other g_actorManager+0x4C
 * consumer - see include/game/ActorManager.h) because this specific
 * source shape is a confirmed, permuter-verified fix for a real
 * register-allocation regression; rewriting it risks losing that fix
 * per this project's own caching-shape-preservation convention. */
static inline u8 *ActorManagerPlus4C(u8 *arg0) {
    return arg0 + 0x4C;
}

/**
 * @note Address: 0x800C5ABC
 * @note Size: 0x3A0
 * @note Match: 98.94% (fuzzy)
 *
 * NonMatching, 97.5% -> 98.0% fuzzy (decomp-permuter found the win at
 * iteration 775: score 1170 -> 775, verified as a real object-code change
 * via a real rebuild + report regen, not the raw score alone). The fix
 * is the ActorManagerPlus4C() indirection above plus reordering the
 * `state->xHeld` comparison operands - both semantically no-ops, but
 * they perturb MWCC's addressing-mode choice for the render-slot-entry
 * pointer computation below into retail's real form.
 *
 * 2026-09-10: 98.17% -> 98.60% fuzzy, a real bug fixed (not a tie-break):
 * `if (g_fadeState != 0)` compared the ARRAY's own address (always
 * true - an array never decays to NULL) instead of dereferencing its
 * first byte, unlike the identical adjacent `g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE`
 * check right above it - fixed to `g_fadeState[0] != 0`, confirmed via
 * disasm (retail's real `lbzu`+`cmplwi` load-and-compare, not the
 * `addic.`-on-a-pointer nonsense the bug compiled to). 928 vs retail's
 * 924 bytes; remaining 4-byte/25-instruction gap is the same
 * long-lived-pointer register-timing class as this function's already-
 * documented residual above (retail delays copying `lbl_8029C1A0`'s
 * loaded value into its long-lived register until after the first
 * field read; this compile assigns it directly) - not chased further.
 *
 * 2026-09-18: 98.64% -> 98.69% fuzzy, another real dropped-argument bug:
 * `fn_800BEC88()` was called with zero arguments against a stale 0-arg
 * header - real ground-truth disasm shows retail leaves r3 resident from
 * the preceding `state->frameCopyPendingPtr` NULL-gate load rather than
 * reloading it; fixed now that fn_800BEC88's real 1-arg signature is
 * confirmed via its own landed body (game/sweep/sweep_800BEC88.c).
 *
 * GAME_STATE_HOLE_PREVIEW (19)'s real per-frame update - see
 * include/game/GameState.h's own enum comment and
 * include/game/HolePreviewState.h for the full evidence trail this pass
 * confirmed. `elapsedFrames` is the standard GameStateFunc update shape's
 * first argument (`&g_gameStates[19]` itself, the 2nd MainLoop argument,
 * is never read here).
 *
 * Gated on `lbl_8029C1A0->pendingAction` (see HolePreviewState.h): while
 * clear, this runs the NORMAL per-frame path - ticks
 * MaybeUpdateHolePreviewLogic (the real pad/mode-dispatch driver, formerly
 * fn_800C6080) once per catch-up frame, then, when frame updates aren't
 * suspended, draws a fullscreen gradient backdrop, the "Hole N" banner
 * content (DrawHolePreviewModeSelector), and - ONLY while X is held on pad 0
 * (state->xHeld) - the full 15-quad aerial course-layout map atlas
 * (lbl_80250E68) plus the active player's own render-slot portrait
 * texture and a "Hole N" text label. Once `pendingAction` becomes nonzero
 * (MaybeUpdateHolePreviewLogic's own mode-0-confirm special cases), this
 * instead runs the alternate per-catch-up-frame branch (AdvanceHolePreviewPendingAction, a
 * still-unclaimed neighbor) with a much simpler draw/text-window
 * teardown tail - presumably a one-shot "not ready yet" bounce/fade
 * before falling back to Course Select. */
void MaybeUpdateHolePreviewState(s32 elapsedFrames) {
    HolePreviewState *state = (HolePreviewState *) lbl_8029C1A0;
    s32 tick;

    if (state->pendingAction == 0) {
        MaybeUpdateHolePreviewLogic(state, elapsedFrames);

        if (g_frameUpdateSuspended == 0) {
            MaybeResetTextWindows();
            SetTextRenderState();
            MaybeDrawFullscreenGradientQuad(0xA1D8E1FF, 0x33A5CBFF);
            DrawHolePreviewModeSelector(state);

            if (0 != state->xHeld) {
                /* Active player's own render-slot portrait, same
                 * g_renderSlotHandleTable[7] "camera target" slot Champion mode and
                 * game/LevelStateUpdateAttractMode.c's own analogous
                 * message-overlay block already use - real slotRec/entry
                 * struct shapes not independently confirmed, raw offset
                 * casts flagged honestly rather than guessed field names
                 * (same precedent as that file's own comment). */
                u8 *slotRec = (u8 *) g_renderSlotHandleTable[7];
                u8 *nested = *(u8 **) ActorManagerPlus4C((u8 *) g_actorManager);
                u8 *entry = nested + (*(u16 *) (slotRec + 0x14) * 8);
                u8 *sub = *(u8 **) (entry + 8);

                MaybeEnableBlendingB();
                BindTextTexture(*(u16 *) (sub + 0x2E));
                MaybeSetTevPresetB(1);

                DrawQuadOffsetXY(&lbl_80250E68[0], 1, 0xC8, 0x96);
                DrawQuadAtCorners(&lbl_80250E68[1], 1, 0xC8, 0xCE, 0xE8, 0x106);
                DrawQuadOffsetXY(&lbl_80250E68[2], 1, 0xC8, 0x106);
                DrawQuadAtCorners(&lbl_80250E68[3], 1, 0xE8, 0x96, 0x190, 0xCE);
                DrawQuadAtCorners(&lbl_80250E68[4], 1, 0xE8, 0xCE, 0x190, 0x106);
                DrawQuadAtCorners(&lbl_80250E68[5], 1, 0xE8, 0x106, 0x190, 0x126);
                DrawQuadOffsetXY(&lbl_80250E68[6], 1, 0x190, 0x96);
                DrawQuadAtCorners(&lbl_80250E68[7], 1, 0x190, 0xCE, 0x1B0, 0x106);
                DrawQuadOffsetXY(&lbl_80250E68[8], 1, 0x190, 0x106);
                DrawQuadOffsetXY(&lbl_80250E68[9], 1, 0x11E, 0x9C);
                DrawQuadOffsetXY(&lbl_80250E68[10], 1, 0xF7, 0x9A);
                DrawQuadOffsetXY(&lbl_80250E68[10], 1, 0x164, 0x9A);
                DrawQuadOffsetXY(&lbl_80250E68[11], 1, 0xE0, 0xA1);
                DrawQuadOffsetXY(&lbl_80250E68[11], 1, 0x181, 0xA1);
                DrawQuadOffsetXY(&lbl_80250E68[12], 1, 0xEB, 0xC9);
                DrawQuadOffsetXY(&lbl_80250E68[13], 1, 0xEB, 0xE1);
                DrawQuadOffsetXY(&lbl_80250E68[14], 1, 0xEB, 0xF9);

                SetFontAtlas(0);
                MaybeForwardSimpleEvent1(0x117, 0xCB, 0x12, 0x18, 1,
                    (void *) g_activeVsSetupStringTable->holePreviewPrompt, 0x1E6173FF);
            }

            if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
                DrawScreenFadeOverlay(&g_screenFadeOverlay);
            }
            if (g_fadeState.phase != 0) {
                fn_8013F0F0(&g_fadeState);
            }

            RestoreRenderState();
            FinishFrameCopy();
        }
    } else {
        for (tick = 0; tick < elapsedFrames; tick++) {
            if (tick > 0) {
                g_padStatus = UpdatePadSystem(0);
            }
            AdvanceHolePreviewPendingAction(state, g_padStatus, lbl_8029EF70);
        }

        MaybeResetTextWindows();
        SetTextRenderState();
        if (state->frameCopyPendingPtr != 0) {
            fn_800BEC88(state->frameCopyPendingPtr);
        }
        if (state->needsInitTextRenderState != 0) {
            MaybeInitTextRenderState((s32 *) state->needsInitTextRenderState);
        }
        RestoreRenderState();
        FinishFrameCopy();
        if (state->frameCopyPendingPtr != 0) {
            ForwardToDrainMessageQueue(state->frameCopyPendingPtr);
        }
    }
}

/**
 * @note Address: 0x800C5E5C
 * @note Size: 0x224
 * @note Match: 98.92% (fuzzy)
 *
 * AdvanceHolePreviewPendingAction (was fn_800C5E5C) - the "not ready yet" one-shot deferred-action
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
 *     slot type-2 (MarkSlotType2) and creates the actual text
 *     window (CreateTextWindow) into state->needsInitTextRenderState,
 *     wiring its scroll buffer if created. Advances to phase 2
 *     regardless of whether alloc/create succeeded (a real one-shot
 *     retry is NOT attempted here on failure).
 *   phase 2: ticks MaybeAdvanceViewportTextScrollStatus/MaybeUpdateTextScrollTimer on the pending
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
 * `CreateTextWindow` block ran unconditionally after
 * `MarkSlotType2`, but retail's real disasm re-loads and re-checks
 * `state->frameCopyPendingPtr` for NULL right after that call and skips
 * the whole text-window block if it's now NULL (a real `lwz`+`cmplwi`+
 * `beq` sequence, not a display artifact - confirmed via rawdiff).
 * Added the matching `if (state->frameCopyPendingPtr != NULL)` guard.
 * Sole remaining residual: retail's `GetLanguage(unused)` call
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

            SetAmbientSoundChannel(0, 0);
            fn_800BEC50(state->frameCopyPendingPtr, 0, 0, 0x280, 0x1E0);

            msgSet = ((state->pendingAction == 1) ? 0 : 0x12) & 0xFFFFFFFFFFFFFFFFu;
            if (fn_800BEDD8(state->frameCopyPendingPtr, &lbl_80167B98[msgSet], 0, 0) != 0) {
                MarkSlotType2(state->frameCopyPendingPtr);
            }

            if (state->frameCopyPendingPtr != NULL) {
                u32 textWindow = CreateTextWindow(msgSet, GetLanguage(0), 0x18B, 0x280, 0x1A4, 0x280);
                state->needsInitTextRenderState = textWindow;
                if (textWindow != 0) {
                    SetTextWindowBuffer((s32 *) state->needsInitTextRenderState, 1);
                }
            }
        }
        state->promptPhase += 1;
        break;
    case 2:
        MaybeAdvanceViewportTextScrollStatus((u32 *) state->frameCopyPendingPtr);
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
                memset(&g_levelTransitionParams, 0, 0xAC);
                argList[0] = 1;
                argList[1] = 1;
                OpStartChampionOrStrokePlayPreset(NULL, &argList[1]);
            } else {
                memset(&g_levelTransitionParams, 0, 0xAC);
                *((u8 *) g_currentSaveSlot + 0x42) |= 0x40;
                g_nextGameStateIndex = 3;
                g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            }

            new_var->promptPhase += 1;
        }
        break;
    }

    return -1;
}

/**
 * @note Address: 0x800C6080
 * @note Size: 0x438
 * @note Match: 91.05% (fuzzy)
 *
 * See game/HolePreviewState.h for the full writeup of this function's real
 * mode-dispatch/timer/fade mechanism (was fn_800C6080).
 */
void MaybeUpdateHolePreviewLogic(HolePreviewState *state, s32 catchUpFrames) {
    s32 tick;
    PadSlot *pad0;
    s8 stickX;
    s8 stickY;
    u32 input;
    u8 worldCleared;

    for (tick = 0; tick < catchUpFrames; tick++) {
        if (tick > 0) {
            state->pads[0] = UpdatePadSystem(0);
        } else {
            state->pads[0] = g_padStatus;
        }
        state->pads[1] = UpdatePadSystem(1);
        state->pads[2] = UpdatePadSystem(2);
        state->pads[3] = UpdatePadSystem(3);

        pad0 = state->pads[0];
        input = pad0->trg;

        /* Same "accumulate stick tilt into a synthetic phantom-d-pad trg
         * bit" idiom as VsArenaSetupState.stickXAccum/stickYAccum. */
        stickX = pad0->prevStickX;
        if (stickX < -0x1E) {
            if (state->stickXAccum == 0) {
                input |= 1; /* phantom LEFT */
            }
            state->stickXAccum = stickX + state->stickXAccum + 0x1E;
        } else if (stickX > 0x1E) {
            if (state->stickXAccum == 0) {
                input |= 2; /* phantom RIGHT */
            }
            state->stickXAccum = (stickX + state->stickXAccum) - 0x1E;
        } else {
            state->stickXAccum = 0;
        }

        stickY = pad0->prevStickY;
        if (stickY < -0x1E) {
            if (state->stickYAccum == 0) {
                input |= 4; /* phantom DOWN */
            }
            state->stickYAccum = stickY + state->stickYAccum + 0x1E;
        } else if (stickY > 0x1E) {
            if (state->stickYAccum == 0) {
                input |= 8; /* phantom UP */
            }
            state->stickYAccum = (stickY + state->stickYAccum) - 0x1E;
        } else {
            state->stickYAccum = 0;
        }

        if (state->stickXAccum < -500) {
            input |= 1;
            state->stickXAccum += 200;
        } else if (state->stickXAccum > 500) {
            input |= 2;
            state->stickXAccum -= 200;
        }

        if (state->stickYAccum < -500) {
            input |= 4;
            state->stickYAccum += 200;
        } else if (state->stickYAccum > 500) {
            input |= 8;
            state->stickYAccum -= 200;
        }

        state->xHeld = (u8) ((pad0->held & PAD_BUTTON_X) != 0);
        if (state->xHeld == 0) {
            if (input & PAD_BUTTON_B) {
                g_nextGameStateIndex = GAME_STATE_SAVE_SLOT_SELECT;
                g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            } else if (input & PAD_BUTTON_A) {
                MaybePlayUISound(0x178);
                switch (state->mode) {
                case 0: /* Course Select choice */
                    worldCleared = *((u8 *) g_currentSaveSlot + 0x42);
                    if (worldCleared == 0) {
                        state->pendingAction = 1;
                    } else if (*((u8 *) g_currentSaveSlot + 0x3A) == 0xF
                               && !(worldCleared & 0x40)) {
                        state->pendingAction = 2;
                    } else {
                        g_nextGameStateIndex = GAME_STATE_COURSE_SELECT;
                        g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                    }
                    break;
                case 1: /* VS Arena choice - the confirmed 19->20 edge */
                    g_nextGameStateIndex = GAME_STATE_VS_ARENA;
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                    break;
                case 2: /* internal-only pending sentinel */
                    g_nextGameStateIndex = GAME_STATE_LOADING;
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                    break;
                }
            } else if (input & 8) { /* down: move cursor toward mode 0 */
                if (state->mode != 0) {
                    state->mode -= 1;
                    MaybePlayUISound(0x177);
                } else {
                    MaybePlayUISound(0x17C);
                }
            } else if (input & 4) { /* up: move cursor toward mode 1 */
                if (state->mode < 1) {
                    state->mode += 1;
                    MaybePlayUISound(0x177);
                } else {
                    MaybePlayUISound(0x17C);
                }
            }
        }

        if (state->mode != 0) {
            FadeUpPicwickOverlay(state->fadeB, lbl_8029EF74);
            FadeDownPicwickOverlay(state->fadeA, lbl_8029EF78);
        } else {
            FadeUpPicwickOverlay(state->fadeA, lbl_8029EF74);
            FadeDownPicwickOverlay(state->fadeB, lbl_8029EF78);
        }

        state->frameCounter += 1;
        state->timer -= lbl_8029EF70;
        if (state->timer < lbl_8029EF7C) {
            if (state->useRandomRetarget != 0) {
                state->useRandomRetarget = 0;
                state->timer = (lbl_8029EF84 * fn_80141044()) + lbl_8029EF80;
            } else {
                state->useRandomRetarget = (u8) ((MTRandomSmall() & 1) + 1);
                state->timer = (lbl_8029EF8C * fn_80141044()) + lbl_8029EF88;
            }
        }

        TickChampionActorManagerFrame((s32) g_actorManager, lbl_8029EF70);
        AdvanceScreenFadeOverlay(&g_screenFadeOverlay, lbl_8029EF70);
    }
}

/**
 * @note Address: 0x800C64B8
 * @note Size: 0x214
 * @note Match: 98.83% (fuzzy)
 *
 * GAME_STATE_HOLE_PREVIEW (19)'s "mode panel" content draw - was
 * fn_800C64B8. Called every normal-path frame by
 * MaybeUpdateHolePreviewState (game/MaybeUpdateHolePreviewState.c) once
 * frame updates aren't suspended.
 *
 * Draws (in order): the active player's own render-slot portrait texture
 * (same g_renderSlotHandleTable render-slot-handle array MaybeUpdateHolePreviewState's
 * own aerial-map block uses, but slot index 4 here rather than that
 * block's slot 7). g_actorManager itself is a plain s32 holding a
 * pointer VALUE, not a pointer-typed global - its own +0x4C field holds
 * a SECOND, nested pointer (the real render-slot-entry array base),
 * confirmed via ground-truth disasm cross-check against this same
 * addressing idiom (double indirection, `*(g_actorManagerValue+0x4C)`,
 * NOT plain `g_actorManagerValue+0x4C` pointer arithmetic - see this
 * cluster's sibling MaybeUpdateHolePreviewState.c fix, landed alongside
 * this function, which had the same idiom missing exactly this
 * dereference). Real slotRec/entry struct field names beyond +0x14/+8
 * still unconfirmed. Then a
 * 9-row x 6-column scrolling tiled background (the SAME single source
 * quad, lbl_80250DA8[0], redrawn 54 times via DrawQuadOffsetXY at an
 * animated per-tile offset derived from state->frameCounter - a
 * conveyor-belt/diagonal-scroll wallpaper effect, tile pitch 128x64,
 * wrapping via the `& 0x7F`/`& 0x3F` masks); 3 fixed static quads/frame
 * pieces (lbl_80250DA8[1]/[2], an offset quad [3], a 4-corner quad [4],
 * another offset quad [5]); and finally, gated on state->mode (the 2-
 * choice Course-Select/VS-Arena cursor - see HolePreviewState.h), EXACTLY
 * ONE of a highlighted-selection 4-corner quad (mode's own choice,
 * lbl_80250DA8[9] mode 0 / lbl_80250DA8[0xA] mode 1) and the OTHER mode's
 * plain unhighlighted offset quad (lbl_80250DA8[6] mode 0 / lbl_80250DA8[7]
 * mode 1) - i.e. whichever mode is currently selected gets the "at
 * corners" highlighted treatment, the other gets the plain small quad.
 * Finishes with the mode-specific text label (MaybeForwardSimpleEvent1,
 * `g_activeVsSetupStringTable->modeDescription[state->mode]` - mode 0/1
 * give the real "Try to become the Frolf Champion!"/"Select a character
 * and compete." blurbs, see include/game/LanguageStringTables.h).
 *
 * `g_activeVsSetupStringTable` is a real `VsSetupStringTable *`
 * (include/game/LanguageStringTables.h,
 * [[kero_exploded_struct_to_array_pattern]]), indexed as
 * `->modeDescription[state->mode]` - this is why that site matches; an
 * untyped hand-rolled offset there used to produce a real byte diff.
 *
 * Remaining 7 real word diffs are all the render-slot `entry` lookup
 * (an indexed-vs-immediate-offset `lwzx`-vs-`lwz` class - 4 variants
 * tried with no effect) plus one register-numbering tie-break in the
 * scrolling loop (r27/r29 swapped) - a permuter run is the reasonable
 * next step, not further hand restructuring. */
void DrawHolePreviewModeSelector(HolePreviewState *state) {
    u8 *slotRec = (u8 *) g_renderSlotHandleTable[4];
    u8 *nested = (u8 *) g_actorManager->shapeTable;
    u8 *entry = nested + (*(u16 *) (slotRec + 0x14) * 8);
    u8 *sub = *(u8 **) (entry + 8);
    s32 row, col;
    s32 dy;

    MaybeEnableBlendingB();
    BindTextTexture(*(u16 *) (sub + 0x2E));
    MaybeSetTevPresetB(1);

    dy = 0;
    for (row = 0; row < 9; row++) {
        for (col = 0; col < 6; col++) {
            u8 scroll = state->frameCounter;
            s32 dx = (scroll & 0x7F) + ((col - 1) << 7);
            DrawQuadOffsetXY(&lbl_80250DA8[0], 1, dx, dy - (scroll & 0x3F));
        }
        dy += 0x40;
    }

    DrawQuad(&lbl_80250DA8[1], 1);
    DrawQuad(&lbl_80250DA8[2], 1);
    DrawQuadOffsetXY(&lbl_80250DA8[3], 1, 0x60, 0x150);
    DrawQuadAtCorners(&lbl_80250DA8[4], 1, 0x80, 0x150, 0x200, 0x1A0);
    DrawQuadOffsetXY(&lbl_80250DA8[5], 1, 0x200, 0x150);

    if (state->mode == 0) {
        DrawQuadAtCorners(&lbl_80250DA8[9], 1, 0xA6, 0xBA, 0x1DA, 0xF4);
    } else {
        DrawQuadOffsetXY(&lbl_80250DA8[6], 1, 0xC0, 0xBF);
    }

    if (state->mode == 1) {
        DrawQuadAtCorners(&lbl_80250DA8[10], 1, 0xA6, 0xF0, 0x1DA, 0x12A);
    } else {
        DrawQuadOffsetXY(&lbl_80250DA8[7], 1, 0xC0, 0xF5);
    }

    SetFontAtlas(0);
    MaybeForwardSimpleEvent1(0x78, 0x15F, 0x12, 0x1A, 1,
        (void *) g_activeVsSetupStringTable->modeDescription[state->mode], 0xFFFFFFFF);
}

/**
 * @note Address: 0x800C6708
 * @note Size: 0x180
 * @note Match: 89.11% (fuzzy)
 *
 * Init handler for game state 19 (hole preview) - allocates+zeroes this
 * state's own 0x40-byte context (GameHeapAlloc, stored to lbl_8029C1A0,
 * freed by MaybeExitHolePreviewState below), resets actor manager/font
 * atlases, sets a computed float into its own +0x1c field, forces
 * synchronous DVD reads (SetDvdReadMode(1)/fn_800AD458(g_actorManager,
 * g_stateAssetTable+0xC8, 0, 0)/SetSyncDvdRead - same shared
 * per-state-entry DVD-load pattern game/MaybeInitVsArenaState.c's own
 * comment already documents), sets up the shared g_screenFadeOverlay
 * fade-in (same SetScreenFadeOverlayThresholds kind=1
 * {0,0,0,1}->{0,0,0,0} pattern as the newly-landed
 * game/SoundTestState.c's own MaybeInitSoundTestState), then re-syncs
 * live audio to the current save slot's own saved settings
 * (ForwardZeroArgToSetSoundModeByte/MaybeSetBgmVolume/MaybeSetSeVolume from
 * g_currentSaveSlot's real SaveSlotData fields, matching game/
 * OptionsMenu.c's own "back button" resync) and resets the ambient
 * sound channel.
 *
 * NonMatching: every confirmed-named callee/global matches disasm
 * exactly; ConfigurePadRepeatState's own real role is unconfirmed (kept opaque, same
 * class of gap this project already accepts for the sibling
 * MaybeInitSoundTestState) - not chased further.
 */
void MaybeInitHolePreviewState(void) {
    extern void *lbl_8029C1A0;
    extern void *g_currentSaveSlot;
    SaveSlotData *saveSlot;
    void *ctx = GameHeapAlloc(0x40);

    memset(ctx, 0, 0x40);
    lbl_8029C1A0 = ctx;
    *(f32 *) ((u8 *) ctx + 0x1c) = 4.0f;

    MaybeResetActorManager(g_actorManager);
    ResetFontAtlases();

    SetDvdReadMode(1);
    fn_800AD458(g_actorManager, g_stateAssetTable + 0xc8, 0, 0);
    SetSyncDvdRead();

    {
        Color4f colorStart __attribute__((aligned(16))) = {0.0f, 0.0f, 0.0f, 1.0f};
        Color4f colorEnd __attribute__((aligned(16))) = {0.0f, 0.0f, 0.0f, 0.0f};
        SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, &colorStart, &colorEnd, 1.0f, -1.4f);
    }

    g_screenFadeOverlay.flags |= 1;
    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
    g_fadeState.phase = 0;

    saveSlot = (SaveSlotData *) g_currentSaveSlot;
    ForwardZeroArgToSetSoundModeByte(!(saveSlot->flags & 1));
    MaybeSetBgmVolume(saveSlot->bgmVolume);
    MaybeSetSeVolume(saveSlot->seVolume);

    SetAmbientSoundChannel(0, 3);
    ConfigurePadRepeatState(0x1f, 0xf, 8, 4);
}

/**
 * @note Address: 0x800C66CC
 * @note Size: 0x3C
 * @note Match: 100% (fuzzy)
 *
 * Exit handler for game state 19 (hole preview): clears pad-slot 0x1F's
 * flags, resets the actor manager, then frees and clears this state's own
 * context (lbl_8029C1A0, allocated by MaybeInitHolePreviewState above).
 */
void MaybeExitHolePreviewState(void) {

    extern void *lbl_8029C1A0;

    ClearPadSlotFlags(0x1FU);

    MaybeResetActorManager(g_actorManager);

    GameHeapFree(lbl_8029C1A0);

    lbl_8029C1A0 = 0;

}
