#include <dolphin/types.h>
#include "game/MaybeUpdateSlideshowState.h"
#include "game/GameSystem.h"
#include "game/Message.h"
#include "game/RenderPipelineState.h"
#include "game/AdvanceGrowState.h"
#include "game/UpdateFadeState.h"
#include "game/MaybeDrawColorFadeWidget.h"

extern void *lbl_8029C108; /* the Slideshow state's own blob - see game/MaybeExitSlideshowState.c's own extern comment */
extern PadSlot *g_padStatus;
extern u8 g_colorFadeWidget[0xA0];
extern u8 g_fadeStateWidget[0x40];
extern volatile BOOL g_frameUpdateSuspended;
extern void fn_8013F0F0(u8 *widget); /* g_fadeStateWidget's own draw function, MaybeDrawColorFadeWidget's sibling - still not independently decompiled */
typedef s32 (*SlideshowSubStateFunc)(void *ctx, PadSlot *pad);
extern SlideshowSubStateFunc lbl_8016D680[6]; /* real sub-state dispatch table, indexed by the state blob's own +0 byte */
extern void fn_800BB594(void *arg); /* still-undecompiled */
extern void fn_800BC998(void *arg); /* still-undecompiled */
extern void fn_800BEC88(void *ctx); /* still-undecompiled */
extern void fn_80081D94(void *ctx); /* still-undecompiled */
extern void fn_800BB32C(void); /* still-undecompiled */
extern void fn_800BC8B8(void); /* still-undecompiled */
extern void Thunk_800BEC64(void); /* still-undecompiled */

/**
 * @note Address: 0x80082AB4
 * @note Size: 0x1F8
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
 * byte) and calls fn_800BB594/fn_800BC998 with a field forwarded from
 * g_padStatus's own struct. Advances the shared g_colorFadeWidget/
 * g_fadeStateWidget fade timers (MaybeAdvanceGrowState/
 * MaybeUpdateFadeState, both already-landed) once per iteration.
 *
 * After the loop, unless frame updates are globally suspended
 * (g_frameUpdateSuspended): resets text windows/render state, dispatches
 * on the blob's own current state byte (2 or 3: conditionally call
 * fn_800BEC88 via the blob's own +0x18 field; default: fn_80081D94),
 * unconditionally calls fn_800BB32C/fn_800BC8B8, draws the shared
 * g_colorFadeWidget/g_fadeStateWidget overlays (same dirty-byte-gated
 * MaybeDrawColorFadeWidget pattern this project's own already-landed
 * functions establish), restores render state/finishes the frame copy,
 * and conditionally calls Thunk_800BEC64 via the same +0x18 field.
 *
 * NonMatching: every confirmed-named callee/global/branch matches disasm
 * exactly; fn_800BB594/fn_800BC998/fn_800BEC88/fn_80081D94/fn_800BB32C/
 * fn_800BC8B8/Thunk_800BEC64 and the sub-state table's own callee bodies
 * are still opaque externs (same class of gap this project already
 * accepts for adjacent state-machine clusters) - not chased further.
 */
void MaybeUpdateSlideshowState(s32 elapsedFrames) {
    void *blob = lbl_8029C108;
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

        fn_800BB594((u8 *) g_padStatus + 8);
        fn_800BC998((u8 *) g_padStatus + 8);

        if (g_colorFadeWidget[0] != 0) {
            MaybeAdvanceGrowState(g_colorFadeWidget, 0.033333335f);
        }
        if (g_fadeStateWidget[0] != 0) {
            MaybeUpdateFadeState(g_fadeStateWidget, 0.033333335f);
        }
    }

    if (!g_frameUpdateSuspended) {
        MaybeResetTextWindows();
        MaybeSetTextRenderState();

        if (*(u8 *) blob == 2 || *(u8 *) blob == 3) {
            if (*(void **) ((u8 *) blob + 0x18) != NULL) {
                fn_800BEC88(blob);
            }
        } else {
            fn_80081D94(blob);
        }

        fn_800BB32C();
        fn_800BC8B8();

        if (g_colorFadeWidget[0] != 0) {
            MaybeDrawColorFadeWidget(g_colorFadeWidget);
        }
        if (g_fadeStateWidget[0] != 0) {
            fn_8013F0F0(g_fadeStateWidget);
        }

        MaybeRestoreRenderState();
        MaybeFinishFrameCopy();

        if (*(void **) ((u8 *) blob + 0x18) != NULL) {
            Thunk_800BEC64();
        }
    }
}
