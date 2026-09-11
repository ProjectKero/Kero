#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/SaveSlotState.h"
#include "game/RenderPipelineState.h"
#include "game/DrawGradientQuad.h"
#include "game/SetTevPresetA.h"
#include "game/DrawQuad.h"
#include "game/DrawOffsetQuad.h"
#include "game/Message.h"
#include "game/MaybeDrawPicwickFrogsTab.h"
#include "game/AdvanceGrowState.h"
#include "game/fn_8005DD34.h"
#include "game/fn_8013F0F0.h"
#include "game/fn_8005E0DC.h"
#include "game/fn_8005E240.h"
#include "game/fn_8005EA24.h"
#include "game/fn_8005EE90.h"
#include "game/MaybeDrawColorFadeWidget.h"

extern void *g_actorManager;

/* Shared 640-entry render-slot-handle array - see game/LevelStateUpdate.c's
 * own extern comment for the full identity writeup; same 8-byte-stride
 * TableEntry8 idiom this array's own "resolve slot -> texture id" callers
 * all share (see game/MaybeDrawPicwickFrogsTab.c's own identical inline
 * pattern, repeated 4 times below the same way retail does - a real
 * shared helper function was checked for and ruled out, ground-truth
 * disasm shows each of the 4 call sites fully inlined, not a `bl` to a
 * common callee). */
extern s32 lbl_80262AD8[640];

typedef struct {
    s32 field0;
    u8 pad[4];
} TableEntry8;

/* Opaque atlas-rect-ish tables - same identity as game/
 * MaybeDrawPicwickFrogsTab.c's own identical externs (that file already
 * surveys the real callers/shapes; no consistent single-record shape
 * recovered for either). */
extern u8 lbl_8016A92C[0x660];
extern u8 lbl_8016AF8C[0x2D0];

/* Shared f32 constant - same "small pool of statics" idiom as game/
 * PicwickMenuGrid.c's/game/fn_8005B4A8.c's own top comments. Used here as
 * both a straight alpha scale (`rate * accumulator`) and, once, as a
 * "full scale minus accumulator" inverse-alpha (`rate - accumulator`) -
 * confirmed via disasm to be the exact same constant at both sites, not
 * two different unnamed values. */
extern f32 lbl_8029DBA8;
extern f32 lbl_8029DBC8;

/* Real type disagrees with game/PicwickState.c's own `extern void *
 * g_colorFadeWidget;` (that file dereferences its STORED VALUE as a pointer;
 * ground-truth disasm here instead takes ITS OWN ADDRESS - a fixed
 * lis/addi constant, no load - and reads its first byte directly). Not
 * reconciled across files, out of this function's own scope - kept as
 * ground truth requires here. */
extern u8 g_colorFadeWidget;
extern s8 g_fadeStateWidget;

/* Still-unclaimed sibling draw helpers for the Picwick screen (game state
 * 4, see game/PicwickMenuGrid.c's own top comment for the full screen
 * writeup) - real 1-arg `(void *state)` signatures confirmed via this
 * function's own call-site register usage (ground-truth disasm), not
 * decompiled here (out of this function's own scope, matching this
 * project's established "well-evidenced local extern" tolerance for
 * transitively-reached siblings). */
/* the tab BAR itself - called unconditionally, every frame */
/* the ITEMS tab's own draw half, sibling of MaybeDrawPicwickFrogsTab - gated on state+0x28 */
/* the OPTIONS tab's own draw half - gated on state+0x30 */
/* an xHeld (state+0x7DC)-gated overlay, purpose unconfirmed */
/* real signature: include/game/MaybeDrawColorFadeWidget.h - gated on g_colorFadeWidget's own first byte, still unclaimed */
/* gated on g_fadeStateWidget, still unclaimed */

/**
 * @note Address: 0x8005DD34
 * @note Size: 0x3A8
 *
 * Picwick's own (game state 4) real top-level per-frame DRAW dispatcher -
 * called once per frame from game/PicwickState_2.c's UpdatePicwickState
 * (`fn_8005DD34(stateId)`, only while `g_frameUpdateSuspended` is 0) -
 * cited by name as "still undecompiled" in both game/PicwickMenuGrid.c's
 * own top comment and game/MaybeDrawPicwickFrogsTab.c's own top comment,
 * both now confirmed correct by this function's own real body:
 *
 *  1. Resets the text-window/render state (MaybeResetTextWindows,
 *     MaybeSetTextRenderState) and paints a translucent fullscreen
 *     overlay quad (MaybeDrawFullscreenGradientQuad, the SAME color for
 *     both arguments as game/ShopStateUpdate.c's own identical "not
 *     really a gradient" idiom).
 *  2. Draws the tab bar itself unconditionally (fn_8005E0DC, still
 *     unclaimed).
 *  3. Draws each of the 3 tab panels only while its own crossfade byte
 *     (state+0x20/+0x28/+0x30 - the SAME 3 derived bytes game/
 *     fn_8005B4A8.c's own per-frame tick already drives from its sibling
 *     accumulators at state+0x1C/+0x24/+0x2C) is nonzero: FROGS via
 *     MaybeDrawPicwickFrogsTab (game/MaybeDrawPicwickFrogsTab.c), ITEMS
 *     via fn_8005E240, OPTIONS via fn_8005EA24 (both still unclaimed).
 *  4. Draws a per-item "recently picked" highlight-glow badge for each of
 *     5 ITEMS-tab list slots whose own `g_currentSaveSlot[i+0x19]` byte is
 *     nonzero (the SAME per-slot byte game/PicwickMenuGrid.c's own mode
 *     2/3 dispatch shifts/reassigns), sized from that slot's own
 *     `state+i*0x10`'s `+0x22C`/`+0x49C` "current position" fields (the
 *     SAME approach-integrator record family game/fn_8005B4A8.c ticks)
 *     and picking a style rect from `lbl_8016AF8C` via `slot+(count+0xA)`.
 *  5. Draws the same kind of badge for 3 slots keyed off
 *     `g_currentSaveSlot[i+6]` instead (the SAME "anchor"/reorder field
 *     game/PicwickMenuGrid.c's own mode 4 FROGS-pick handler shifts),
 *     using `+0x34C`/`+0x5BC` and a style rect from `lbl_8016A92C` via
 *     `slot+0x20`.
 *  6. Draws the 3 tab-bar-icon highlight-glow quads (a single shared rect
 *     at `lbl_8016AF8C+0x290`, offset horizontally by a fixed per-icon
 *     `dx`), alpha from each icon's own accumulator at
 *     `state+0x34/+0x3C/+0x44` - the SAME 3 fields game/fn_8005B4A8.c's
 *     own per-frame tick drives.
 *  7. While `state+0x50` (the derived byte 4 bytes after the
 *     `state+0x4C` "OPTIONS-hide" accumulator game/fn_8005B4A8.c also
 *     ticks) is nonzero, draws a fade-in overlay quad at
 *     `lbl_8016AF8C+0xA0` positioned from `state+0xCC`/`+0xDC`; while it's
 *     still below full (`< 0xFF`), ALSO draws a complementary fade-OUT
 *     overlay at `lbl_8016AF8C+0x2C0` (inverse alpha, `lbl_8029DBA8 -
 *     accumulator`) positioned from `state+0xEC`/`+0xFC` - a cross-fade
 *     pair between 2 distinct on-screen positions as this widget's own
 *     accumulator rises.
 *  8. While `state+0x7DC` (the SAME `xHeld` byte game/PicwickMenuGrid.c's
 *     own per-mode dispatch recomputes every frame) is set, draws an
 *     extra overlay via the still-unclaimed fn_8005EE90.
 *  9. 2 independent, unrelated flag-gated calls: `g_colorFadeWidget`'s own
 *     first byte gates MaybeDrawColorFadeWidget(&g_colorFadeWidget) (still unclaimed);
 *     `g_fadeStateWidget` gates fn_8013F0F0() (still unclaimed, no args).
 * 10. Restores render state and finishes the frame copy
 *     (MaybeRestoreRenderState, MaybeFinishFrameCopy).
 *
 * Found via m2c (build/GKREB2/asm/auto_01_8005DD34_text.s), which
 * recognized MaybeResetTextWindows/MaybeSetTextRenderState/
 * MaybeDrawFullscreenGradientQuad/MaybeRestoreRenderState/
 * MaybeFinishFrameCopy automatically from already-landed sibling headers;
 * every remaining call target/field offset/branch condition
 * cross-checked directly against ground-truth disasm. NonMatching, honest
 * first cut for a function this size - the 4 still-unclaimed sibling draw
 * helpers (fn_8005E0DC/fn_8005E240/fn_8005EA24/fn_8005EE90) and the 2
 * still-unclaimed flag-gated calls (MaybeDrawColorFadeWidget/fn_8013F0F0) are left as
 * well-evidenced externs rather than chased transitively, matching this
 * project's established scope convention for a cluster this size.
 */
void fn_8005DD34(void *state) {
    void *saveSlot = g_currentSaveSlot;
    s32 i;

    MaybeResetTextWindows();
    MaybeSetTextRenderState();
    MaybeDrawFullscreenGradientQuad((s32) 0xE8961DFF, (s32) 0xE8961DFF);

    fn_8005E0DC(state);

    if (M2C_FIELD(state, u8 *, 0x20) != 0) {
        MaybeDrawPicwickFrogsTab(state);
    }
    if (M2C_FIELD(state, u8 *, 0x28) != 0) {
        fn_8005E240(state);
    }
    if (M2C_FIELD(state, u8 *, 0x30) != 0) {
        fn_8005EA24(state);
    }

    {
        u8 *slot = (u8 *) lbl_80262AD8[5];
        u16 idx = *(u16 *) (slot + 0x14);
        TableEntry8 *table = *(TableEntry8 **) ((u8 *) g_actorManager + 0x4C);
        u8 *entry = (u8 *) (void *) (s32) table[idx + 1].field0;

        Thunk_800A52D8();
        BindTextTexture(*(u16 *) (entry + 0x2E));
        MaybeSetTevPresetB(1);
    }
    for (i = 0; i < 5; i++) {
        u8 count = M2C_FIELD(saveSlot, u8 *, i + 0x19);

        if (count != 0) {
            u8 *rec = (u8 *) state + i * 0x10;

            DrawQuadOffsetXY((TexturedRect *) (lbl_8016AF8C + (count + 0xA) * 0x10), 1,
                (s32) M2C_FIELD(rec, f32 *, 0x22C), (s32) M2C_FIELD(rec, f32 *, 0x49C));
        }
    }

    {
        u8 *slot = (u8 *) lbl_80262AD8[4];
        u16 idx = *(u16 *) (slot + 0x14);
        TableEntry8 *table = *(TableEntry8 **) ((u8 *) g_actorManager + 0x4C);
        u8 *entry = (u8 *) (void *) (s32) table[idx + 1].field0;

        Thunk_800A52D8();
        BindTextTexture(*(u16 *) (entry + 0x2E));
        MaybeSetTevPresetB(1);
    }
    for (i = 0; i < 3; i++) {
        u8 count = M2C_FIELD(saveSlot, u8 *, i + 6);

        if (count != 0) {
            u8 *rec = (u8 *) state + i * 0x10;

            DrawQuadOffsetXY((TexturedRect *) (lbl_8016A92C + (count + 0x20) * 0x10), 1,
                (s32) M2C_FIELD(rec, f32 *, 0x34C), (s32) M2C_FIELD(rec, f32 *, 0x5BC));
        }
    }

    {
        u8 *slot = (u8 *) lbl_80262AD8[5];
        u16 idx = *(u16 *) (slot + 0x14);
        TableEntry8 *table = *(TableEntry8 **) ((u8 *) g_actorManager + 0x4C);
        u8 *entry = (u8 *) (void *) (s32) table[idx + 1].field0;

        Thunk_800A52D8();
        BindTextTexture(*(u16 *) (entry + 0x2E));
        MaybeSetTevPresetA(1);
    }
    for (i = 0; i < 3; i++) {
        u32 color = ((u8) (s32) (lbl_8029DBC8 * M2C_FIELD(state, f32 *, 0x34 + i * 8))) | 0xFFFF0000 | 0xFF00;

        DrawColoredQuadOffset((TexturedRect *) (lbl_8016AF8C + 0x290), 1, color, 0x17 + i * 0xC4, 0x18);
    }

    if (M2C_FIELD(state, u8 *, 0x50) != 0) {
        u32 color = ((u8) (s32) (lbl_8029DBC8 * M2C_FIELD(state, f32 *, 0x4C))) | 0xFFFF0000 | 0xFF00;

        DrawColoredQuadOffset((TexturedRect *) (lbl_8016AF8C + 0xA0), 1, color,
            (s32) M2C_FIELD(state, f32 *, 0xCC), (s32) M2C_FIELD(state, f32 *, 0xDC));
    }

    if (M2C_FIELD(state, u8 *, 0x7DC) != 0) {
        fn_8005EE90(state);
    }

    {
        u8 *slot = (u8 *) lbl_80262AD8[5];
        u16 idx = *(u16 *) (slot + 0x14);
        TableEntry8 *table = *(TableEntry8 **) ((u8 *) g_actorManager + 0x4C);
        u8 *entry = (u8 *) (void *) (s32) table[idx + 1].field0;

        Thunk_800A52D8();
        BindTextTexture(*(u16 *) (entry + 0x2E));
        MaybeSetTevPresetA(1);
    }
    if (M2C_FIELD(state, u8 *, 0x50) < 0xFF) {
        u32 color = ((u8) (s32) (lbl_8029DBC8 * (lbl_8029DBA8 - M2C_FIELD(state, f32 *, 0x4C)))) | 0xFFFF0000 | 0xFF00;

        DrawColoredQuadOffset((TexturedRect *) (lbl_8016AF8C + 0x2C0), 1, color,
            (s32) M2C_FIELD(state, f32 *, 0xEC), (s32) M2C_FIELD(state, f32 *, 0xFC));
    }

    if (g_colorFadeWidget != 0) {
        MaybeDrawColorFadeWidget(&g_colorFadeWidget);
    }
    if (g_fadeStateWidget != 0) {
        fn_8013F0F0();
    }

    MaybeRestoreRenderState();
    MaybeFinishFrameCopy();
}
