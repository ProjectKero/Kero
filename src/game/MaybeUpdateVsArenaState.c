#include <dolphin/types.h>
#include "game/MaybeUpdateVsArenaState.h"
#include "game/UpdateVsArenaSetupState.h"
#include "game/RenderPipelineState.h"
#include "game/DrawGradientQuad.h"
#include "game/SetTevPresetA.h"
#include "game/Message.h"
#include "game/DrawOffsetQuad.h"
#include "game/MaybeDrawColorFadeWidget.h"
#include "game/fn_8013F0F0.h"

extern VsArenaSetupState *lbl_8029C198; /* see game/MaybeInitVsArenaState.c's own extern comment */
extern s32 g_frameUpdateSuspended; /* real, project-wide "suppress this frame's own draw" gate - see game/MaybeUpdateGashaponState.c's own comment */
extern void *g_actorManager;
extern s32 lbl_80262AD8[]; /* real .bss render-slot-handle array (640 s32 entries), see game/DrawHolePreviewModeSelector.c's own extern comment */
extern u8 g_colorFadeWidget[0xA0]; /* shared "grow state" progress-bar widget, see game/CharacterSelectState.c's own extern comment */
extern u8 g_fadeStateWidget[0x40]; /* shared fade-state widget, see game/CharacterSelectState.c's own extern comment */
extern TexturedRect lbl_802509C8[0x3B]; /* real backing storage: game/sweep_data/sweep_data_8024B138.c's own `u8 lbl_802509C8[0x3B0]` (0x3B0/sizeof(TexturedRect)==0x3B) - this function only ever reads index 0, the scrolling background's single source tile (same idiom as game/MaybeUpdateGashaponState.c's own lbl_8016C688[0x12]) */

/* All 4 still-unclaimed - real bodies not independently decompiled yet.
 * Gated on VsArenaSetupState.tabGlow[0..3].active respectively (see that
 * field's own comment, include/game/UpdateVsArenaSetupState.h) - i.e.
 * each is "tab N's own per-frame update", for tabs 0/1/2/{3,4,5} (ENTRY /
 * ASSIGN PLAYERS / SELECT A CHARACTER AND FROG's combined 3-state tab). */
extern void fn_800C2FC0(VsArenaSetupState *state);
extern void fn_800C3314(VsArenaSetupState *state);
extern void fn_800C3668(VsArenaSetupState *state);
extern void fn_800C3A08(VsArenaSetupState *state);
/* Real 2-arg signature, see game/fn_800C3E7C.c's own doc comment - the
 * GET READY tab's own per-player update, gated here on
 * tabGlow[4..7].active (tabs 4-7 == states 6-9, GET READY for players
 * 0-3, matching UpdateVsArenaSetupState.h's own per-tab comment). */
extern void fn_800C3E7C(VsArenaSetupState *state, s32 playerIndex);

/**
 * @note Address: 0x800C07FC
 * @note Size: 0x1D0
 *
 * GAME_STATE_VS_ARENA (20)'s real `update` handler - see game/
 * GameStates.c's own dispatch-table entry. Forwards (state,
 * catchUpFrames) unchanged to UpdateVsArenaSetupState (the player-setup
 * wizard's own state-machine tick, see that function's own doc comment)
 * every call, unconditionally.
 *
 * The remaining per-frame DRAW only runs when g_frameUpdateSuspended is
 * zero - same "hide/suppress this frame's own draw" gate every other
 * GAME_STATE_*'s own `update` checks (see game/ShopStateUpdate.c's own
 * comment). Draws a solid fullscreen gradient overlay quad, rebinds the
 * active player's own render-slot portrait texture (lbl_80262AD8[5], the
 * same table[idx+1].a addressing idiom as game/fn_800C3E7C.c's own
 * GetRenderSlotIcon/game/MaybeUpdateGashaponState.c - here using slot
 * index 5, not Gashapon's 4), then a 9-row x 6-column scrolling tiled
 * background (54 quads from a single source tile, lbl_802509C8[0],
 * offset by a running per-tile position derived from `state`'s own
 * unk54 byte - real semantics confirmed via include/game/
 * UpdateVsArenaSetupState.h: "incremented once per catch-up-frame
 * iteration").
 *
 * Then, per the real per-tab `active` gate byte UpdateVsArenaSetupState.h's
 * own tabGlow[8] field documents (see that field's own comment - found
 * and named via THIS function's own disasm), conditionally calls each of
 * the 8 tabs' own per-frame update: tabs 0-3 forward to 4 still-unclaimed
 * 1-arg siblings (fn_800C2FC0/fn_800C3314/fn_800C3668/fn_800C3A08), tabs
 * 4-7 forward to fn_800C3E7C(state, 0..3) - the real per-player GET READY
 * tab updater (fn_800C3E7C's own signature already confirmed via game/
 * fn_800C3E7C.c).
 *
 * Finishes with the same shared "flush progress-bar/fade widgets" tail
 * game/MaybeUpdateGashaponState.c's own tail uses (g_colorFadeWidget/
 * g_fadeStateWidget's own dirty-byte-gated MaybeDrawColorFadeWidget/fn_8013F0F0 calls),
 * though notably WITHOUT that function's own leading SetRenderOption(
 * Z_COMPARE_ENABLE)/MaybeSetTextRenderState() pair first - confirmed via
 * disasm, not an oversight (this function's own tab-update calls above
 * end directly into the fade checks with no such calls between them).
 *
 * NonMatching, 15/118 real word diffs (elfutil.py raw_bytes_match),
 * same compiled size as retail (464 bytes, 0x1D0). All 15 are a single
 * register-tiebreak class: retail assigns r30/r27/r28/r29 to
 * sub/dyAccum/col/row respectively, this compile assigns r29/r29/r27/r28
 * to the same 4 roles (with `sub` and the loop's dy-accumulator both
 * landing on r29, a real 2-way register reuse retail doesn't do) -
 * scoping the render-slot lookup into its own nested block (matching
 * game/MaybeUpdateGashaponState.c's own precedent) had zero effect.
 * Same documented "not reliably hand-fixable, permuter target" class as
 * this project's other small state-handler register residuals - not
 * chased further here.
 */
void MaybeUpdateVsArenaState(s32 catchUpFrames) {
    VsArenaSetupState *state = lbl_8029C198;

    UpdateVsArenaSetupState(state, catchUpFrames);

    if (g_frameUpdateSuspended == 0) {
        void *sub;
        s32 row, col;
        u8 b;
        s32 dx, dy;

        MaybeResetTextWindows();
        MaybeSetTextRenderState();
        MaybeDrawFullscreenGradientQuad(0xA1D8E1FF, 0x33A5CBFF);

        {
            struct { s32 a, b; } *table = *(void **) ((u8 *) g_actorManager + 0x4C);
            void *slotRec = (void *) lbl_80262AD8[5];
            u16 idx = *(u16 *) ((u8 *) slotRec + 0x14);
            sub = (void *) table[idx + 1].a;
        }

        Thunk_800A52D8();
        BindTextTexture(*(u16 *) ((u8 *) sub + 0x2E));
        MaybeSetTevPresetB(1);

        row = 0;
        do {
            col = 0;
            do {
                b = state->unk54;
                dx = (b & 0x7F) + (col - 1) * 128;
                dy = row * 0x40 - (b & 0x3F);
                DrawQuadOffsetXY(&lbl_802509C8[0], 1, dx, dy);
                col += 1;
            } while (col < 6);
            row += 1;
        } while (row < 9);

        if (state->tabGlow[0].active != 0) {
            fn_800C2FC0(state);
        }
        if (state->tabGlow[1].active != 0) {
            fn_800C3314(state);
        }
        if (state->tabGlow[2].active != 0) {
            fn_800C3668(state);
        }
        if (state->tabGlow[3].active != 0) {
            fn_800C3A08(state);
        }
        if (state->tabGlow[4].active != 0) {
            fn_800C3E7C(state, 0);
        }
        if (state->tabGlow[5].active != 0) {
            fn_800C3E7C(state, 1);
        }
        if (state->tabGlow[6].active != 0) {
            fn_800C3E7C(state, 2);
        }
        if (state->tabGlow[7].active != 0) {
            fn_800C3E7C(state, 3);
        }

        if (g_colorFadeWidget[0] != 0) {
            MaybeDrawColorFadeWidget(g_colorFadeWidget);
        }
        if (g_fadeStateWidget[0] != 0) {
            fn_8013F0F0();
        }
        MaybeRestoreRenderState();
        MaybeFinishFrameCopy();
    }
}
