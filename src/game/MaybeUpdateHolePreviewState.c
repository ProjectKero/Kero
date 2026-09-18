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

extern void *lbl_8029C1A0; /* the real per-state blob pointer - see game/HolePreviewState.c's own MaybeExitHolePreviewState and game/OSInternalStateGap1a.c's own placeholder reservation */
extern s32 g_renderSlotHandleTable[]; /* the shared 640-entry render-slot-handle array, see game/LevelStateUpdate.c's own extern comment */
extern VsSetupStringTable *g_activeVsSetupStringTable; /* real shape CONFIRMED 2026-09-11 via direct string-content reads, see include/game/LanguageStringTables.h's own top comment */
extern TexturedRect lbl_80250E68[18]; /* the real aerial-map UV-atlas this screen draws its "<World> / Hole N" quads from (0x120 bytes / sizeof(TexturedRect) == 18) */
extern s32 g_frameUpdateSuspended;
extern PadSlot *g_padStatus;
#include "game/FadeState.h"
extern f32 lbl_8029EF70; /* 0.033333335, 1/30 - see game/MaybeUpdateHolePreviewLogic.c's own comment */

/**
 * @note Address: 0x800C5ABC
 * @note Size: 0x3A0
 * @note Match: 98.69%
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
