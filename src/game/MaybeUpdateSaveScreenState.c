#include <dolphin/types.h>
#include "game/ActorManager.h"
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/RenderPipelineState.h"
#include "game/StoreDualSlotValue.h"
#include "game/ScreenFadeOverlay.h"
#include "game/UpdateFadeState.h"
#include "game/TickChampionActorManagerFrame.h"
#include "game/fn_800BB594.h"
#include "game/UpdateActivePadTriggerPopupRecords.h"
#include "game/DrawActiveWidgetRecords.h"
#include "game/fn_800BC8B8.h"
#include "game/fn_8013F0F0.h"
#include "game/MaybeAdvanceViewportTextScrollStatus.h"
#include "game/fn_8008A920.h"
#include "game/fn_8008ABF4.h"
#include "game/fn_800BEC88.h"
#include "game/sweep/fn_800BA768.h"
#include "game/sweep_800BEC50.h"

extern PadSlot *g_padStatus;
extern s32 g_frameUpdateSuspended;
extern void *lbl_8029C168; /* the Movie state's own private blob pointer, see game/MaybeExitSaveScreenState.c's own extern comment */
#include "game/FadeState.h"
#include "game/DrawSaveScreenTextCrawl.h"
extern void *lbl_80169B4C[6]; /* per-language message-pointer-table base array, see game/SaveSlotSelectState.c's own extern comment */

/* 15-entry function-pointer dispatch table indexed by `state->unk0`
 * (14 DISTINCT entries - slots 3/4 both point at WaitAndFadeSaveScreenTransition, a real
 * shared-handler duplication, not a mistake), shared by
 * WaitAndFadeSaveScreenTransition.c/UpdateSaveScreenActorState.c. All 14 distinct entries are now landed:
 * UpdateSaveScreenActorState (slot 0), InitConfigDependentState (slot 1), fn_8009ED88
 * (slot 2), WaitAndFadeSaveScreenTransition (slots 3/4), UpdateSaveCardMountPhase (slot 5), UpdateSaveCardWritePhase
 * (slot 6), ValidateSaveRecordMagicChecksum (slot 7), fn_8009E868 (slot 8), fn_8009E0C4
 * (slot 9), fn_8009E2E8 (slot 10), BuildOrRepairSaveRecord (slot 11), fn_8009E03C
 * (slot 12), fn_8009DF78 (slot 13), fn_8009DE74 (slot 14) - see
 * src/game/sweep_data/sweep_data_8016F3C0.c for the raw table
 * definition. */
extern void *g_saveScreenStateHandlers[15];
typedef s32 (*SaveScreenStateHandler)(void *state, PadSlot *pad, f32 dt);

/* fn_800BA768's own real signature is `void fn_800BA768(void *widget)`
 * (include/game/sweep/fn_800BA768.h) - but its real compiled body's LAST
 * store is to `widget+0x2C`, leaving whatever value that store used in
 * r3 at return, which THIS caller's very next instruction (a `bl` to
 * GetLanguage with no intervening r3 load, confirmed via ground-
 * truth disasm) genuinely relies on being left alone. Rather than
 * fabricate a fake argument, GetLanguage is locally re-declared
 * 0-arg here (matching the real `s32 GetLanguage(s32 unused)` from
 * include/game/GetLanguage.h, with its own dead `unused` argument
 * dropped) - same technique already used by game/SaveSlotSelectState.c
 * for this exact fn_800BA768-then-GetLanguage call pair. */
extern s32 GetLanguage(void);

/* Real 1-arg signature confirmed via this call site (called once per
 * elapsed-frame loop iteration with just `state`, return value unused) -
 * not yet independently landed; size 0x2C4 suggests real per-frame movie
 * UI/text-crawl work, not confirmed further. */

/**
 * @note Address: 0x8009F32C
 * @note Size: 0x2A0
 * @note Match: 92.02%
 *
 * GAME_STATE_SAVE_SCREEN (10)'s real per-frame update handler - see
 * game/GameStates.c's own dispatch table. Real signature is
 * `(s32 elapsedFrames)` (NOT the stale 0-arg prototype
 * include/game/MaybeUpdateSaveScreenState.h previously had - fixed alongside
 * this file), same "elapsed-frame catch-up loop" convention already
 * confirmed for game/SaveSlotSelectState.c's own
 * MaybeUpdateSaveSlotSelectState - this function is in fact
 * near-byte-identical in shape to that one (same field offsets for
 * `widget`/+0x10, `frameCopyPendingPtr`/+0x54, `prevMessageKind`/+0x6D,
 * `messageKind`/+0x72, same shared g_screenFadeOverlay/g_fadeState/
 * lbl_80169B4C globals, same tail housekeeping sequence), strongly
 * suggesting this is a shared "hub state" update idiom reused across
 * several game states (also seen in game/CharacterSelectState.c,
 * game/CourseSelectStateUpdate.c, game/HubTransitionUpdate.c,
 * game/LevelStateUpdate.c).
 *
 * First advances `state->unk8` (a continuously-running phase
 * accumulator, same role/wrap-at-`12*pi` idiom as
 * SaveSlotSelectState.pulsePhase) by `elapsedFrames * (1/30)`. Then runs
 * the elapsed-frame catch-up loop: advances `state->unkC` (a free-
 * running counter wrapping at 0x780, same role as
 * SaveSlotSelectState.bgScrollPhase), refreshes `g_padStatus` via
 * UpdatePadSystem(0) on every iteration after the first, dispatches
 * through `g_saveScreenStateHandlers[state->unk0](state, g_padStatus, 1/30)`
 * and applies any non-`-1`/non-same-index result as a phase transition
 * (saving the old index to `state->unk1`, resetting `state->unk2`'s
 * own first-tick flag - see WaitAndFadeSaveScreenTransition.c/UpdateSaveScreenActorState.c's own use of
 * both), updates the shared hint/message widget at `state->unk10`
 * whenever `state->unk72` (current message kind) differs from
 * `state->unk6D` (the last-applied one) via fn_800BA768 +
 * MaybeStoreDualSlotValue(widget, lbl_80169B4C[GetLanguage()]
 * [messageKind-1]) - toggling the widget's own `+0x20` bit 2 to hide it
 * when messageKind is 0 - runs the sound-source per-frame tick
 * (fn_8008ABF4(state->unk1C, dt)) and, if `state->unk54`
 * (frameCopyPendingPtr) is set, MaybeAdvanceViewportTextScrollStatus(state->unk54); ticks
 * `TickChampionActorManagerFrame(actorManager, dt)`/fn_800BB594/UpdateActivePadTriggerPopupRecords(g_padStatus->
 * trg, dt) (generic per-tick actor/pad housekeeping, same calls
 * SaveSlotSelectState/CharacterSelectState/CourseSelectState's own
 * update loops make) and advances g_screenFadeOverlay/g_fadeState
 * via AdvanceScreenFadeOverlay/MaybeUpdateFadeState when each is active.
 *
 * After the loop, if `g_frameUpdateSuspended` is 0: runs the shared
 * text-window/render-state reset (MaybeResetTextWindows/
 * SetTextRenderState), ticks `state->unk54`'s pending frame-copy
 * via fn_800BEC88(state->unk54) (gated on that same field), calls DrawSaveScreenTextCrawl(state) (real per-
 * frame movie UI work, not independently decompiled), conditionally
 * ticks `fn_8008A920(state->unk1C)` when `state->unk0==0`, then runs the
 * exact same "flush render queue" tail every sibling hub-state update
 * shares: DrawActiveWidgetRecords(); fn_800BC8B8(); draw g_screenFadeOverlay/
 * g_fadeState if active (DrawScreenFadeOverlay/fn_8013F0F0);
 * RestoreRenderState(); FinishFrameCopy(); and finally
 * ForwardToDrainMessageQueue(state->unk54) if set.
 *
 * NonMatching: real logic 100% confirmed - every one of the 27 distinct
 * call/global targets this function references appears exactly once on
 * each side of tools/elfutil.py's own diff_symbol output (no missing or
 * extra calls), including hand-mapping all 3 shared sda2 float-pool
 * constants used throughout (the 0x4330000080000000 int-to-float magic
 * double, 1.0f/30.0f the fixed per-tick delta, 37.699112f/12*pi the
 * phase-wrap threshold) via a direct DOL byte dump. One real structural
 * fix landed: caching `g_actorManager` and computing `handlers` right
 * before the loop (not at function entry) to match retail's own real
 * instruction placement - same technique game/SaveSlotSelectState.c's
 * own comment documents for its near-identical shape. A 2nd real bug
 * fixed 2026-09-18 (91.99% -> 92.02% fuzzy): `fn_800BEC88()` was called
 * with zero arguments against a stale 0-arg header - real ground-truth
 * disasm shows retail leaves r3 resident from the preceding
 * `state->unk54` NULL-gate load rather than reloading it; fixed to pass
 * that same pointer, now that fn_800BEC88's real 1-arg signature is
 * confirmed via its own landed body (game/sweep/sweep_800BEC88.c).
 * Remaining gap is plain register-allocation/scheduling - not
 * chased further given the size of this cluster (7 of
 * g_saveScreenStateHandlers' 14 distinct entries remain unclaimed `fn_`-named
 * functions - see this file's own extern comment above for the full
 * list), same bar as WaitAndFadeSaveScreenTransition.c/UpdateSaveScreenActorState.c above and
 * MaybeUpdateSaveSlotSelectState's own documented residuals.
 */
void MaybeUpdateSaveScreenState(s32 elapsedFrames) {
    void *state = lbl_8029C168;
    s32 actorManager = (s32) g_actorManager;
    SaveScreenStateHandler *handlers;
    s32 i;

    *(f32 *) ((u8 *) state + 8) += (f32) elapsedFrames * (1.0f / 30.0f);
    if (*(f32 *) ((u8 *) state + 8) > 37.699112f) {
        *(f32 *) ((u8 *) state + 8) -= 37.699112f;
    }

    /* Real disasm computes handlers', g_screenFadeOverlay's and
     * g_fadeState's own base addresses together right here
     * (immediately before the loop), not at function entry - same
     * placement game/SaveSlotSelectState.c's own MaybeUpdateSaveSlotSelectState
     * documents for its identical lbl_8016EFF0/g_screenFadeOverlay/
     * g_fadeState triple. */
    handlers = (SaveScreenStateHandler *) g_saveScreenStateHandlers;

    for (i = 0; i < elapsedFrames; i++) {
        s32 result;

        *(u32 *) ((u8 *) state + 0xC) += 1;
        if (*(u32 *) ((u8 *) state + 0xC) >= 0x780) {
            *(u32 *) ((u8 *) state + 0xC) = 0;
        }

        if (i > 0) {
            g_padStatus = UpdatePadSystem(0);
        }

        result = handlers[*(u8 *) ((u8 *) state + 0)](state, g_padStatus, 1.0f / 30.0f);
        if (result >= 0 && result != *(u8 *) ((u8 *) state + 0)) {
            *(u8 *) ((u8 *) state + 1) = *(u8 *) ((u8 *) state + 0);
            *(u8 *) ((u8 *) state + 0) = (u8) result;
            *(u8 *) ((u8 *) state + 2) = 0;
        }

        if (*(s16 *) ((u8 *) state + 0x72) != *(u8 *) ((u8 *) state + 0x6D)) {
            fn_800BA768(*(void **) ((u8 *) state + 0x10));
            if (*(s16 *) ((u8 *) state + 0x72) > 0) {
                s32 lang = GetLanguage();

                MaybeStoreDualSlotValue(*(void **) ((u8 *) state + 0x10),
                    ((u32 *) lbl_80169B4C[lang])[*(s16 *) ((u8 *) state + 0x72) - 1]);
                *(u16 *) (*(u8 **) ((u8 *) state + 0x10) + 0x20) &= ~4;
            } else {
                *(u16 *) (*(u8 **) ((u8 *) state + 0x10) + 0x20) |= 4;
            }
            *(u8 *) ((u8 *) state + 0x6D) = (u8) *(s16 *) ((u8 *) state + 0x72);
        }

        TickChampionActorManagerFrame(actorManager, 1.0f / 30.0f);
        fn_800BB594((s32) g_padStatus->trg, 1.0f / 30.0f);
        UpdateActivePadTriggerPopupRecords((s32) g_padStatus->trg, 1.0f / 30.0f);

        if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
            AdvanceScreenFadeOverlay(&g_screenFadeOverlay, 1.0f / 30.0f);
        }
        if (g_fadeState.phase != 0) {
            MaybeUpdateFadeState(&g_fadeState, 1.0f / 30.0f);
        }

        if (*(s32 *) ((u8 *) state + 0x54) != 0) {
            MaybeAdvanceViewportTextScrollStatus((u32 *) *(void **) ((u8 *) state + 0x54));
        }

        fn_8008ABF4(*(s32 *) ((u8 *) state + 0x1C), 1.0f / 30.0f);
    }

    if (g_frameUpdateSuspended == 0) {
        MaybeResetTextWindows();
        SetTextRenderState();

        if (*(s32 *) ((u8 *) state + 0x54) != 0) {
            fn_800BEC88(*(void **) ((u8 *) state + 0x54));
        }

        DrawSaveScreenTextCrawl(state);

        if (*(u8 *) ((u8 *) state + 0) == 0) {
            fn_8008A920(*(s32 *) ((u8 *) state + 0x1C));
        }

        DrawActiveWidgetRecords();
        fn_800BC8B8();
        if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
            DrawScreenFadeOverlay(&g_screenFadeOverlay);
        }
        if (g_fadeState.phase != 0) {
            fn_8013F0F0(&g_fadeState);
        }
        RestoreRenderState();
        FinishFrameCopy();
        if (*(s32 *) ((u8 *) state + 0x54) != 0) {
            ForwardToDrainMessageQueue((s32 *) *(void **) ((u8 *) state + 0x54));
        }
    }
}
