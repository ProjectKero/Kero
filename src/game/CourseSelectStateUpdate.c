#include <dolphin/types.h>
#include "game/ActorManager.h"
#include "game/CourseSelectState.h"
#include "game/GameSystem.h"
#include "game/ScreenFadeOverlay.h"
#include "game/UpdateFadeState.h"
#include "game/RenderPipelineState.h"
#include "game/Message.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawTiledScrollBackground.h"
#include "game/DrawQuad.h"
#include "game/DrawOffsetQuad.h"
#include "game/MTRandom.h"
#include "game/DrawActiveWidgetRecords.h"
#include "game/fn_800BC8B8.h"
#include "game/fn_8013F0F0.h"
#include "game/DrawIndexedLevelBox.h"
#include "game/fn_800ABF8C.h"
#include "game/DrawChampionActorManagerFrame.h"
#include "game/fn_800BEC88.h"
#include "game/MaybeInitTextRenderState.h"
#include "game/sweep_800BEC50.h"
#include "game/UpdateActivePadTriggerPopupRecords.h"
#include "game/SetupHubTransitionHintWidget.h"
#include "game/ReleasePadTriggerPopupRecord.h"
#include "game/fn_800BB594.h"
#include "game/TickChampionActorManagerFrame.h"
#include "game/fn_80043A74.h"
#include "game/fn_8004443C.h"
#include "game/fn_8004484C.h"
#include "game/fn_800ACA70.h"

extern void *lbl_8029C0A8;   /* the real CourseSelectState blob pointer - shared slot with CharacterSelectState's own lbl_8029C0A8 */
extern PadSlot *g_padStatus;
extern s32 g_frameUpdateSuspended;
#include "game/FadeState.h"
extern f32 lbl_8029D3F0; /* 0.033333335 = 1/30 - fixed per-catch-up-tick dt, same convention as CharacterSelectState's own lbl_8029E564 */
extern f32 lbl_8029D3F4; /* 37.699112 = 12*pi - pulsePhase wrap bound, same shape as CharacterSelectState's own (ruled-out-as-3D) highlightPulsePhase wrap */
extern f32 lbl_8029D390; /* 0.0 */
extern f32 lbl_8029D394; /* -1.0 */
extern u32 lbl_80168500[3]; /* real backing storage: game/sweep_data/sweep_data_80167448.c's own `u32 lbl_80168500[3]` (3 pooled floats, unrelated to the substep table which lives right after it at lbl_8016850C) - used here only as a byte-arithmetic base to reach 2 embedded TexturedRect literals inside the neighboring still-opaque `lbl_80168594[0x1D4]` data blob, matching retail's own real (unusual) addressing exactly. */

typedef s32 (*CourseSelectSubstepFn)(CourseSelectState *state, PadSlot *pad, f32 dt);
extern CourseSelectSubstepFn lbl_8016850C[15]; /* real backing storage: game/sweep_data/sweep_data_80167448.c's own `void *lbl_8016850C[15]` - [0..2] are 3 unrelated pooled float constants (NOT part of the substep table), [3..14] are the real 12 array slots (phase 0-11) this function's own per-tick dispatch can reach - all of phase 0-7 are now landed (game/MaybeUpdateCourseSelectIdle.c/HintMenu.c/HintSubmenu.c/HintCategoryBrowser.c/TransitionOut.c/PlanetTilt.c/Selection.c), phases 8-11 (fn_800451CC/fn_80043EB4/fn_80044F3C/fn_80044B74) are still unclaimed. Phase 11 is CONFIRMED reachable via substep 0's (game/MaybeUpdateCourseSelectIdle.c) own ground-truth-disasm-verified `return 0xb` path; see include/game/CourseSelectState.h's own `phase` field comment. */

/* alternate per-tick update path taken instead of the normal substep dispatch when state->field0x228 != 0 - still-unclaimed neighbor, real 3-arg signature confirmed via this call site */
/* phase-7 idle-draw step - still-unclaimed neighbor */
/* phase-7 (field0x150==0) draw step - still-unclaimed neighbor */
/* still-unclaimed neighbor, real 2-arg (actorManager, f32[4]) signature confirmed via this call site */

/**
 * @note Address: 0x80046A8C
 * @note Size: 0x4B0
 * @note Match: 54.49%
 *
 * GAME_STATE_COURSE_SELECT (3)'s real per-frame update. Structurally a
 * close sibling of game/CharacterSelectState.c's own
 * MaybeUpdateCharacterSelectState: same pulsePhase-wrap-at-12*pi shape,
 * same tick>0-gated pad refresh, same shared g_screenFadeOverlay/g_fadeState
 * grow/fade-state ticks, same RestoreRenderState/FinishFrameCopy
 * tail. Real differences: this screen's own substep table
 * (lbl_8016850C[3..12], 10 entries vs CharacterSelectState's 2) can be
 * bypassed entirely in favor of a separate `fn_80043A74(state, pad, dt)`
 * path when state->field0x228 is set (real purpose of that flag
 * unconfirmed - possibly a "non-interactive" display mode), and the
 * post-loop draw dispatch is a real phase-keyed switch (phase 5/7/8 each
 * draw something different - a scrolling background tile, a confirm-panel
 * quad, and up to 8 small glyph quads respectively) instead of
 * CharacterSelectState's simpler always-2-quads draw.
 *
 * See game/MaybeUpdateCourseSelectSelection.c (substep 7) for the real 3D
 * carousel rotation mechanism itself - this function only dispatches into
 * it, it doesn't touch the rotation matrix directly.
 *
 * NonMatching: real control flow, every substep-table/global reference,
 * and every phase-branch condition confirmed via full disasm cross-check;
 * a few call sites (DrawIndexedLevelBox's own 3rd argument, GetLanguage-
 * adjacent leftover-register cases elsewhere in this cluster) leave a
 * coincidentally-live register argument this project's own convention
 * flags rather than guesses (see this file's own inline comments) - not
 * byte-tuned against retail (honest first-cut landing, same bar as
 * game/UpdateVsArenaSetupState.c).
 *
 * 3 real structural bugs found+fixed 2026-09-06 (44.3% -> 54.5% fuzzy),
 * confirmed via ground-truth disasm cross-check, NOT register tie-breaks:
 * 1) `(f32) elapsedFrames * lbl_8029D3F0` was recomputed a 2nd time at the
 *    phase==7 draw call site - retail computes it ONCE at function entry
 *    and holds it alive in a callee-saved FP register (f31, confirmed via
 *    the prologue's own `stfd f31`/`psq_st f31` save and a later
 *    `fmr f1, f31` reuse) for the whole function. Now a single `elapsedDt`
 *    local, matching retail's shape exactly (fmuls/fadds as 2 separate
 *    instructions, not the fmadds our old 2 separate recomputations forced
 *    the compiler into).
 * 2) The per-tick substep dispatch (`lbl_8016850C[3 + state->phase]`)
 *    addressed the wrong (if numerically-equivalent) base symbol - retail's
 *    real disasm computes this via `lbl_80168500 + 0x18 + phase*4` (the
 *    SAME neighbor-symbol byte-arithmetic base this file's own
 *    `lbl_80168500` extern comment already documents for 2 TexturedRect
 *    literals further down) - held live in its own callee-saved register
 *    (r31) for the whole function, not `lbl_8016850C` directly. Fixed by
 *    hoisting a single `u8 *table = (u8*)lbl_80168500;` local, reused at
 *    all 3 sites (the substep dispatch and both TexturedRect literals).
 * 3) The post-loop phase==8/9/10 special-case check compiled as a
 *    range-check (`(u8)(phase-8)<=1` plus a separate ==10 check) from an
 *    ascending `state->phase == 8 || state->phase == 9 || state->phase ==
 *    10` - retail's real disasm is 3 fully separate sequential
 *    `cmplwi`/`beq` checks in the literal order 9, 8, 10 (confirmed via
 *    disasm, not a guess) - MWCC only picks the range-check shape for an
 *    ascending/contiguous evaluation order; reordering the literal `||`
 *    operands to 9, 8, 10 (matching retail's real check order) reproduces
 *    the exact same 3-way sequential-compare shape byte-for-byte at that
 *    branch. A `switch` with the same case order was ALSO tried first and
 *    rejected - MWCC lowers contiguous case labels to the same
 *    range-check shape regardless of source declaration order, only a
 *    literal `||` chain preserves the real evaluation order.
 * 4) `fn_800BEC88()` was called with zero arguments against a stale
 *    0-arg header - real ground-truth disasm shows retail leaves r3
 *    resident from the preceding `state->frameCopyPendingPtr` NULL-gate
 *    load rather than reloading it; fixed now that fn_800BEC88's real
 *    1-arg signature is confirmed via its own landed body
 *    (game/sweep/sweep_800BEC88.c). Doesn't move this function's overall
 *    fuzzy% (dwarfed by the larger structural gap below/already-shifted
 *    byte offsets from earlier diffs), but a real correctness fix
 *    nonetheless.
 *
 * Remaining gap is the same class of register-allocation tie-break already
 * documented in game/LevelStateStrokePlay.c/LevelStateAttractMode.c (extra
 * callee-saved registers vs retail), plus the already-documented
 * leftover-register pad/phase skip condition above (genuinely
 * UB-dependent, not reproducible via portable C) - not chased further this
 * session.
 */
void MaybeUpdateCourseSelectState(s32 elapsedFrames) {
    CourseSelectState *state = (CourseSelectState *) lbl_8029C0A8;
    s32 actorManager = (s32) g_actorManager;
    s32 tick;
    /* BUG FIX: retail computes this base pointer ONCE, early (r31, held
     * live for the whole function - confirmed via disasm), and reaches the
     * substep table through IT (`lbl_80168500 + 0x18 + phase*4`), NOT
     * through the separate `lbl_8016850C` symbol this code used to
     * reference directly - the same "byte-arithmetic base into a neighbor
     * symbol" addressing this file's own lbl_80168500 extern comment
     * already documents for the 2 TexturedRect literals below. Using the
     * wrong (if numerically-equivalent) base symbol here produced a real
     * relocation mismatch plus a completely different register-allocation
     * shape for the whole function. */
    u8 *table = (u8 *) lbl_80168500;
    /* BUG FIX: retail computes this ONCE and keeps it alive across the
     * whole function in a callee-saved FP register (f31, confirmed via the
     * prologue's own `stfd f31`/`psq_st f31` save and the later
     * `fmr f1, f31` reuse at the phase==7 dt argument below) - the previous
     * code recomputed the full int-to-float conversion + multiply a SECOND
     * time at that call site instead of reusing the value, a real
     * structural difference (extra code, not just a register tie-break). */
    f32 elapsedDt = (f32) elapsedFrames * lbl_8029D3F0;

    state->pulsePhase += elapsedDt;
    if (state->pulsePhase > lbl_8029D3F4) {
        state->pulsePhase -= lbl_8029D3F4;
    }

    for (tick = 0; tick < elapsedFrames; tick++) {
        if (tick > 0) {
            state->pads[0] = UpdatePadSystem(0);
        } else {
            state->pads[0] = g_padStatus;
        }
        state->pads[1] = UpdatePadSystem(1);
        state->pads[2] = UpdatePadSystem(2);
        state->pads[3] = UpdatePadSystem(3);

        if (state->field0x228 == 0) {
            /* Real retail additionally skips this dispatch when
             * (pads[0] != NULL && phase != 0), gated on a coincidentally-
             * live leftover register this project's convention doesn't
             * reproduce via portable C (same class as
             * CharacterSelectState.c's own documented `heldOr` argument) -
             * always dispatching is the honest simplification. */
            s32 newPhase = ((CourseSelectSubstepFn *) (table + 0x18))[state->phase](state, state->pads[0], lbl_8029D3F0);
            if (newPhase >= 0 && newPhase != state->phase) {
                state->prevPhase = state->phase;
                state->phase = (u8) newPhase;
                state->phaseEntered = 0;
                state->helpOverlayWanted = 0;
            }

            if (state->helpOverlayWanted != 0) {
                if (state->helpOverlayHandle == 0) {
                    state->helpOverlayHandle = (u32) SetupHubTransitionHintWidget(3, -1, (u32) state->texCacheEntry178);
                }
            } else if (state->helpOverlayHandle != 0) {
                ReleasePadTriggerPopupRecord((void *) state->helpOverlayHandle);
                state->helpOverlayHandle = 0;
            }

            TickChampionActorManagerFrame(actorManager, lbl_8029D3F0);
            fn_800BB594((s32) state->pads[0]->trg, lbl_8029D3F0);
        } else {
            fn_80043A74(state, state->pads[0], lbl_8029D3F0);
        }

        UpdateActivePadTriggerPopupRecords((s32) state->pads[0]->trg, lbl_8029D3F0);

        if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
            AdvanceScreenFadeOverlay(&g_screenFadeOverlay, lbl_8029D3F0);
        }
        if (g_fadeState.phase != 0) {
            MaybeUpdateFadeState(&g_fadeState, lbl_8029D3F0);
        }
    }

    if (!g_frameUpdateSuspended) {
        MaybeResetTextWindows();

        /* BUG FIX: retail's real disasm is 3 SEPARATE sequential
         * cmplwi/beq checks against the same target, in the literal order
         * 9, 8, 10 (not ascending) - matching this exact evaluation order
         * in a plain `||` chain (rather than ascending 8,9,10, and rather
         * than a `switch`, which MWCC lowers to a `(phase-8)<=2`-style
         * range check for contiguous case labels, confirmed NOT to match). */
        if (state->phase == 9 || state->phase == 8 || state->phase == 10) {
            SetTextRenderState();
            SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 0);
            if (state->frameCopyPendingPtr != NULL) {
                fn_800BEC88(state->frameCopyPendingPtr);
            }
            if (state->textWindowPtr != NULL) {
                MaybeInitTextRenderState(state->textWindowPtr);
            }
            goto afterDraw;
        } else if (state->phase == 7) {
            fn_8004443C(state, actorManager, elapsedDt);
        } else {
            fn_800ABF8C((void *) actorManager, 0);
            {
                f32 vec4[4];
                vec4[0] = lbl_8029D390;
                vec4[1] = lbl_8029D394;
                vec4[2] = lbl_8029D390;
                vec4[3] = lbl_8029D390;
                fn_800ACA70(actorManager, vec4);
            }
            DrawChampionActorManagerFrame(actorManager);
        }
        SetTextRenderState();

    afterDraw:
        if (state->phase == 7) {
            if (state->field0x150 == 0) {
                fn_8004484C(state);
            }
        } else if (state->phase == 8) {
            if (state->phaseEntered >= 3 && state->phaseEntered < 7) {
                TexturedRect *rect = (TexturedRect *) (table + 0x184);
                s32 i;
                s32 dx;

                BindTextTexture((s32) *(u16 *) (state->texCacheEntry190 + 8));
                MaybeFlushChannelState();
                DrawQuad(rect, 1);

                dx = 0;
                for (i = 0; i < 8; i++) {
                    u8 glyph = state->digitGlyphIndices[i];
                    if (glyph != 0) {
                        DrawQuadOffsetX((TexturedRect *) ((u8 *) rect + glyph * 16), 1, dx);
                    }
                    dx += 0x2a;
                }
            }
        } else if (state->phase == 5) {
            if (state->phaseEntered == 2 && state->field0x224 != 0) {
                TexturedRect *rect = (TexturedRect *) (table + 0xe4);

                BindTextTexture((s32) *(u16 *) (state->texCacheEntry19C + 8));
                MaybeResetTevStage(0);
                MaybeSetTevStageParam(0, 9, 1, 1, 3, 0);
                MaybeSetTevStageParam(0, 0xd, 1, 1, 3, 0xe);
                MaybeFlushChannelState();
                DrawTiledScrollBackground(rect, 1, MTRandomSmall() & 0x7f, 0x80, 0x80);
            }
        }

        DrawActiveWidgetRecords();
        fn_800BC8B8();

        if (state->field0x228 != 0) {
            if (state->field0x229 == 0) {
                DrawIndexedLevelBox(0, -1, 0); /* real 3rd argument is a leftover register at this call site, not independently confirmed */
            }
            if (state->field0x229 > 2) {
                DrawIndexedLevelBox(1, -1, 0); /* same leftover-3rd-argument note as above */
            }
        }

        if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
            DrawScreenFadeOverlay(&g_screenFadeOverlay);
        }
        if (g_fadeState.phase != 0) {
            fn_8013F0F0(&g_fadeState);
        }
        RestoreRenderState();
        FinishFrameCopy();

        if (state->phase == 9) {
            ForwardToDrainMessageQueue(state->frameCopyPendingPtr);
        }
    }
}
