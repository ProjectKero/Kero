#include <dolphin/types.h>
#include "game/MaybeUpdateSlideshowState.h"
#include "game/GameSystem.h"
#include "game/Message.h"
#include "game/RenderPipelineState.h"
#include "game/ScreenFadeOverlay.h"
#include "game/UpdateFadeState.h"
#include "game/fn_800BB594.h"
#include "game/UpdateActivePadTriggerPopupRecords.h"

extern void *lbl_8029C108; /* the Slideshow state's own blob - see game/MaybeExitSlideshowState.c's own extern comment */
extern PadSlot *g_padStatus;
#include "game/FadeState.h"
#include "game/DrawActiveWidgetRecords.h"
#include "game/fn_800BC8B8.h"
#include "game/sweep_800BEC50.h"
extern volatile BOOL g_frameUpdateSuspended;
extern void fn_8013F0F0(u8 *fadeState); /* g_fadeState's own draw function, DrawScreenFadeOverlay's sibling - still not independently decompiled */
typedef s32 (*SlideshowSubStateFunc)(void *ctx, PadSlot *pad);
extern SlideshowSubStateFunc lbl_8016D680[6]; /* real sub-state dispatch table, indexed by the state blob's own +0 byte */
extern void fn_800BEC88(void *ctx); /* still-undecompiled */
extern void fn_80081D94(void *ctx); /* still-undecompiled */
extern const f32 lbl_8029E4FC; /* 0.033333335f (1/30) - real named pooled constant every use in this function reads from (confirmed via ground-truth disasm/rawdiff - a bare literal here dedupes into an unlinked anonymous MWCC pool label instead) */
extern const f32 lbl_8029E500; /* 37.699112f - real named pooled constant for the timer wrap threshold, same fix as lbl_8029E4FC above */

/**
 * @note Address: 0x80082AB4
 * @note Size: 0x1F8
 * @note Match: 85.87%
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
 * byte) and calls fn_800BB594/UpdateActivePadTriggerPopupRecords with
 * `(g_padStatus->trg, lbl_8029E4FC)` - the same real named 1/30 pooled
 * constant and fixed-dt convention every other real caller of these 2
 * functions uses (confirmed via ground-truth disasm; this call site
 * previously had a stale wrong 1-arg prototype passing
 * `&g_padStatus->trg` instead of its value and dropping `dt` entirely -
 * fixed now that fn_800BB594's real 2-arg signature is confirmed).
 * Advances the shared g_screenFadeOverlay/g_fadeState fade timers
 * (AdvanceScreenFadeOverlay/MaybeUpdateFadeState, both already-landed)
 * once per iteration - same lbl_8029E4FC constant.
 *
 * After the loop, unless frame updates are globally suspended
 * (g_frameUpdateSuspended): resets text windows/render state, dispatches
 * on the blob's own current state byte (2 or 3: conditionally call
 * fn_800BEC88 via the blob's own +0x18 field; default: fn_80081D94),
 * unconditionally calls DrawActiveWidgetRecords/fn_800BC8B8, draws the shared
 * g_screenFadeOverlay/g_fadeState overlays (same dirty-byte-gated
 * DrawScreenFadeOverlay pattern this project's own already-landed
 * functions establish), restores render state/finishes the frame copy,
 * and, gated by that same +0x18 field, calls the now-landed
 * Thunk_800BEC64 passing that field's own pointer value as its real
 * arg0 (confirmed via ground-truth disasm - retail leaves r3 resident
 * from the preceding `lwz`/`cmplwi` gate rather than reloading it; a
 * previous pass here dropped this argument entirely, calling
 * Thunk_800BEC64() with zero args against a stale local extern -
 * fixed now that Thunk_800BEC64's real 1-arg signature is confirmed
 * via its own landed body, 83.73% -> 85.87%).
 *
 * NonMatching: every confirmed-named callee/global/branch matches disasm
 * exactly; fn_800BEC88/fn_80081D94/DrawActiveWidgetRecords/fn_800BC8B8
 * and the sub-state table's own callee bodies are still opaque externs
 * (same class of gap this project already accepts for adjacent
 * state-machine clusters) - not chased further.
 */
void MaybeUpdateSlideshowState(s32 elapsedFrames) {
    void *blob = lbl_8029C108;
    f32 *timer = (f32 *) ((u8 *) blob + 0xc);
    s32 i;

    *timer += (f32) elapsedFrames * lbl_8029E4FC; /* real 1/30-per-frame rate, confirmed via direct DOL float read */
    if (*timer > lbl_8029E500) { /* real ~12*pi wrap threshold, confirmed via direct DOL float read */
        *timer -= lbl_8029E500;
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

        fn_800BB594((s32) g_padStatus->trg, lbl_8029E4FC);
        UpdateActivePadTriggerPopupRecords((s32) g_padStatus->trg, lbl_8029E4FC);

        if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
            AdvanceScreenFadeOverlay(&g_screenFadeOverlay, lbl_8029E4FC);
        }
        if (g_fadeState.phase != 0) {
            MaybeUpdateFadeState(&g_fadeState, lbl_8029E4FC);
        }
    }

    if (!g_frameUpdateSuspended) {
        MaybeResetTextWindows();
        SetTextRenderState();

        if (*(u8 *) blob == 2 || *(u8 *) blob == 3) {
            if (*(void **) ((u8 *) blob + 0x18) != NULL) {
                fn_800BEC88(blob);
            }
        } else {
            fn_80081D94(blob);
        }

        DrawActiveWidgetRecords();
        fn_800BC8B8();

        if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
            DrawScreenFadeOverlay(&g_screenFadeOverlay);
        }
        if (g_fadeState.phase != 0) {
            fn_8013F0F0((u8 *) &g_fadeState);
        }

        RestoreRenderState();
        FinishFrameCopy();

        {
            s32 *extra = *(s32 **) ((u8 *) blob + 0x18);
            if (extra != NULL) {
                Thunk_800BEC64(extra);
            }
        }
    }
}
