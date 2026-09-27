#include <dolphin/types.h>
#include "game/MaybeInitSlideshowState.h"
#include "game/MaybeUpdateSlideshowState.h"
#include "game/GameSystem.h"
#include "game/Message.h"
#include "game/RenderPipelineState.h"
#include "game/ScreenFadeOverlay.h"
#include "game/FadeState.h"
#include "game/UpdateActiveWidgetRecords.h"
#include "game/UpdateActivePadTriggerPopupRecords.h"

#include "game/DrawActiveWidgetRecords.h"
#include "game/PadTriggerPopupManager.h"
#include "game/sweep_800BEC50.h"
extern volatile BOOL g_frameUpdateSuspended;
typedef s32 (*SlideshowSubStateFunc)(void *ctx, PadSlot *pad);
extern SlideshowSubStateFunc lbl_8016D680[6]; /* real sub-state dispatch table, indexed by the state blob's own +0 byte */
#include "game/fn_800BEC88.h"
extern void fn_80081D94(void *ctx); /* still-undecompiled */

/**
 * @note Address: 0x80082AB4
 * @note Size: 0x1F8
 * @note Match: 86.35% (fuzzy)
 *
 * Update handler for game state 12 (slideshow) - real 1-arg signature
 * (s32 elapsedFrames), also used directly as this loop's own trip count
 * (once per elapsed frame): advances the slideshow blob's own +0xc timer
 * by a fixed per-frame rate, wrapping it past a threshold; then, once per
 * loop iteration, advances a wraparound counter (+8, wraps at 0x780),
 * refreshes the pad status (UpdatePadSystem/g_padStatus) on the first
 * iteration only, and dispatches through a real 6-entry function-pointer
 * table (lbl_8016D680, indexed by the blob's own +0 sub-state byte) -
 * on a real state change, updates +0/+1/+2 (new/old state + a reset
 * byte) and calls UpdateActiveWidgetRecords/UpdateActivePadTriggerPopupRecords with
 * `(g_padStatus->trg, 0.033333335f)` - the same real named 1/30 pooled
 * constant and fixed-dt convention every other real caller of these 2
 * functions uses (confirmed via ground-truth disasm; this call site
 * previously had a stale wrong 1-arg prototype passing
 * `&g_padStatus->trg` instead of its value and dropping `dt` entirely -
 * fixed now that UpdateActiveWidgetRecords's real 2-arg signature is confirmed).
 * Advances the shared g_screenFadeOverlay/g_fadeState fade timers
 * (AdvanceScreenFadeOverlay/UpdateFadeState, both already-landed)
 * once per iteration - same 0.033333335f constant.
 *
 * After the loop, unless frame updates are globally suspended
 * (g_frameUpdateSuspended): resets text windows/render state, dispatches
 * on the blob's own current state byte (2 or 3: conditionally call
 * fn_800BEC88 via the blob's own +0x18 field; default: fn_80081D94),
 * unconditionally calls DrawActiveWidgetRecords/DrawActivePadTriggerPopupRecords, draws the shared
 * g_screenFadeOverlay/g_fadeState overlays (same dirty-byte-gated
 * DrawScreenFadeOverlay pattern this project's own already-landed
 * functions establish), restores render state/finishes the frame copy,
 * and, gated by that same +0x18 field, calls the now-landed
 * ForwardToThpPlayerDrawDone passing that field's own pointer value as its real
 * arg0 (confirmed via ground-truth disasm - retail leaves r3 resident
 * from the preceding `lwz`/`cmplwi` gate rather than reloading it; a
 * previous pass here dropped this argument entirely, calling
 * ForwardToThpPlayerDrawDone() with zero args against a stale local extern -
 * fixed now that ForwardToThpPlayerDrawDone's real 1-arg signature is confirmed
 * via its own landed body, 83.73% -> 85.87%).
 *
 * NonMatching: every confirmed-named callee/global/branch matches disasm
 * exactly; fn_800BEC88/fn_80081D94/DrawActiveWidgetRecords/DrawActivePadTriggerPopupRecords
 * and the sub-state table's own callee bodies are still opaque externs
 * (same class of gap this project already accepts for adjacent
 * state-machine clusters) - not chased further.
 */
void MaybeUpdateSlideshowState(s32 elapsedFrames) {
    void *blob = g_slideshowState;
    f32 *timer = (f32 *) ((u8 *) blob + 0xc);
    s32 i;

    *timer += (f32) elapsedFrames * 0.033333335f; /* real 1/30-per-frame rate, confirmed via direct DOL float read */
    if (*timer > 37.699112f) { /* real ~12*pi wrap threshold, confirmed via direct DOL float read */
        *timer -= 37.699112f;
    }

    for (i = 0; i < elapsedFrames; i++) {
        s32 newState;

        *(u32 *) ((u8 *) blob + 8) = (*(u32 *) ((u8 *) blob + 8) + 1) % 0x780;

        if (i == 0) {
            g_padStatus = UpdatePadSystem(0);
        }

        newState = lbl_8016D680[*(u8 *) blob](blob, g_padStatus);
        if (newState >= 0 && newState != *(u8 *) blob) {
            *((u8 *) blob + 1) = *(u8 *) blob;
            *((u8 *) blob + 2) = 0;
            *(u8 *) blob = (u8) newState;
        }

        UpdateActiveWidgetRecords((s32) g_padStatus->trg, 0.033333335f);
        UpdateActivePadTriggerPopupRecords((s32) g_padStatus->trg, 0.033333335f);

        if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
            AdvanceScreenFadeOverlay(&g_screenFadeOverlay, 0.033333335f);
        }
        if (g_fadeState.phase != 0) {
            UpdateFadeState(&g_fadeState, 0.033333335f);
        }
    }

    if (!g_frameUpdateSuspended) {
        ResetRenderState();
        SetTextRenderState();

        if (*(u8 *) blob == 2 || *(u8 *) blob == 3) {
            if (*(void **) ((u8 *) blob + 0x18) != NULL) {
                fn_800BEC88(blob);
            }
        } else {
            fn_80081D94(blob);
        }

        DrawActiveWidgetRecords();
        DrawActivePadTriggerPopupRecords();

        if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
            DrawScreenFadeOverlay(&g_screenFadeOverlay);
        }
        if (g_fadeState.phase != 0) {
            DrawFadeState(&g_fadeState);
        }

        RestoreRenderState();
        FinishFrameCopy();

        {
            s32 *extra = *(s32 **) ((u8 *) blob + 0x18);
            if (extra != NULL) {
                ForwardToThpPlayerDrawDone(extra);
            }
        }
    }
}
