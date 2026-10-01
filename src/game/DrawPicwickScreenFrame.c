#include <dolphin/types.h>
#include "game/PicwickScreenData.h"
#include "game/SharedConstants.h"
#include "game/Scene.h"
#include "m2c_macros.h"
#include "game/SaveSlotState.h"
#include "game/RenderPipelineState.h"
#include "game/DrawGradientQuad.h"
#include "game/SetTevPresetA.h"
#include "game/DrawQuad.h"
#include "game/DrawOffsetQuad.h"
#include "game/Message.h"
#include "game/DrawPicwickFrogsTab.h"
#include "game/ScreenFadeOverlay.h"
#include "game/DrawPicwickScreenFrame.h"
#include "game/FadeState.h"
#include "game/DrawPicwickScreenBackdrop.h"
#include "game/DrawPicwickItemsTab.h"
#include "game/DrawPicwickOptionsTab.h"
#include "game/DrawPicwickSelectionWindow.h"
#include "game/DolphinRuntimeState.h"


/* Shared 640-entry render-slot-handle array - see game/LevelStateUpdate.c's
 * own extern comment for the full identity writeup; the same
 * "resolve slot -> shape's texture id" lookup this array's callers
 * all share (see game/DrawPicwickFrogsTab.c's own identical inline
 * pattern, repeated 4 times below the same way retail does - a real
 * shared helper function was checked for and ruled out, ground-truth
 * disasm shows each of the 4 call sites fully inlined, not a `bl` to a
 * common callee). */

/* Opaque atlas-rect-ish tables - same identity as game/
 * DrawPicwickFrogsTab.c's own identical externs - both real
 * TexturedRect arrays, see that file's own extern comment. */

/* Shared f32 constant - same "small pool of statics" idiom as game/
 * PicwickMenuGrid.c's/game/UpdatePicwickScreenFrame.c's own top comments. Used here as
 * both a straight alpha scale (`rate * accumulator`) and, once, as a
 * "full scale minus accumulator" inverse-alpha (`rate - accumulator`) -
 * confirmed via disasm to be the exact same constant at both sites, not
 * two different unnamed values. */


/* Still-unclaimed sibling draw helpers for the Picwick screen (game state
 * 4, see game/PicwickMenuGrid.c's own top comment for the full screen
 * writeup) - real 1-arg `(void *state)` signatures confirmed via this
 * function's own call-site register usage (ground-truth disasm), not
 * decompiled here (out of this function's own scope, matching this
 * project's established "well-evidenced local extern" tolerance for
 * transitively-reached siblings). */
/* the tab BAR itself - called unconditionally, every frame */
/* the ITEMS tab's own draw half, sibling of DrawPicwickFrogsTab - gated on state+0x28 */
/* the OPTIONS tab's own draw half - gated on state+0x30 */
/* an xHeld (state+0x7DC)-gated overlay, purpose unconfirmed */
/* real signature: include/game/ScreenFadeOverlay.h - gated on g_screenFadeOverlay's own first byte, still unclaimed */
/* gated on g_fadeState, still unclaimed */

/**
 * @note Address: 0x8005DD34
 * @note Size: 0x3A8
 * @note Match: 94.31% (fuzzy)
 *
 * Picwick's own (game state 4) real top-level per-frame DRAW dispatcher -
 * called once per frame from game/PicwickState_2.c's UpdatePicwickState
 * (`DrawPicwickScreenFrame(stateId)`, only while `g_frameUpdateSuspended` is 0) -
 * cited by name as "still undecompiled" in both game/PicwickMenuGrid.c's
 * own top comment and game/DrawPicwickFrogsTab.c's own top comment,
 * both now confirmed correct by this function's own real body:
 *
 *  1. Resets the text-window/render state (ResetRenderState,
 *     SetTextRenderState) and paints a translucent fullscreen
 *     overlay quad (DrawFullscreenGradientQuad, the SAME color for
 *     both arguments as game/ShopStateUpdate.c's own identical "not
 *     really a gradient" idiom).
 *  2. Draws the tab bar itself unconditionally (DrawPicwickScreenBackdrop, still
 *     unclaimed).
 *  3. Draws each of the 3 tab panels only while its own crossfade byte
 *     (state+0x20/+0x28/+0x30 - the SAME 3 derived bytes game/
 *     UpdatePicwickScreenFrame.c's own per-frame tick already drives from its sibling
 *     accumulators at state+0x1C/+0x24/+0x2C) is nonzero: FROGS via
 *     DrawPicwickFrogsTab (game/DrawPicwickFrogsTab.c), ITEMS
 *     via DrawPicwickItemsTab, OPTIONS via DrawPicwickOptionsTab (both still unclaimed).
 *  4. Draws a per-item "recently picked" highlight-glow badge for each of
 *     5 ITEMS-tab list slots whose own `g_currentSaveSlot[i+0x19]` byte is
 *     nonzero (the SAME per-slot byte game/PicwickMenuGrid.c's own mode
 *     2/3 dispatch shifts/reassigns), sized from that slot's own
 *     `state+i*0x10`'s `+0x22C`/`+0x49C` "current position" fields (the
 *     SAME approach-integrator record family game/UpdatePicwickScreenFrame.c ticks)
 *     and picking a style rect from `g_picwickTabRects` via `slot+(count+0xA)`.
 *  5. Draws the same kind of badge for 3 slots keyed off
 *     `g_currentSaveSlot[i+6]` instead (the SAME "anchor"/reorder field
 *     game/PicwickMenuGrid.c's own mode 4 FROGS-pick handler shifts),
 *     using `+0x34C`/`+0x5BC` and a style rect from `g_picwickFrameRects` via
 *     `slot+0x20`.
 *  6. Draws the 3 tab-bar-icon highlight-glow quads (a single shared rect
 *     at `g_picwickTabRects+0x290`, offset horizontally by a fixed per-icon
 *     `dx`), alpha from each icon's own accumulator at
 *     `state+0x34/+0x3C/+0x44` - the SAME 3 fields game/UpdatePicwickScreenFrame.c's
 *     own per-frame tick drives.
 *  7. While `state+0x50` (the derived byte 4 bytes after the
 *     `state+0x4C` "OPTIONS-hide" accumulator game/UpdatePicwickScreenFrame.c also
 *     ticks) is nonzero, draws a fade-in overlay quad at
 *     `g_picwickTabRects+0xA0` positioned from `state+0xCC`/`+0xDC`; while it's
 *     still below full (`< 0xFF`), ALSO draws a complementary fade-OUT
 *     overlay at `g_picwickTabRects+0x2C0` (inverse alpha, `lbl_8029DBA8 -
 *     accumulator`) positioned from `state+0xEC`/`+0xFC` - a cross-fade
 *     pair between 2 distinct on-screen positions as this widget's own
 *     accumulator rises.
 *  8. While `state+0x7DC` (the SAME `xHeld` byte game/PicwickMenuGrid.c's
 *     own per-mode dispatch recomputes every frame) is set, draws an
 *     extra overlay via the still-unclaimed DrawPicwickSelectionWindow.
 *  9. 2 independent, unrelated flag-gated calls: `g_screenFadeOverlay`'s own
 *     first byte gates DrawScreenFadeOverlay(&g_screenFadeOverlay);
 *     `g_fadeState` gates DrawFadeState(&g_fadeState).
 * 10. Restores render state and finishes the frame copy
 *     (RestoreRenderState, FinishFrameCopy).
 */
void DrawPicwickScreenFrame(void *state) {
    void *saveSlot = g_currentSaveSlot;
    s32 i;

    ResetRenderState();
    SetTextRenderState();
    DrawFullscreenGradientQuad((s32) 0xE8961DFF, (s32) 0xE8961DFF);

    DrawPicwickScreenBackdrop(state);

    if (M2C_FIELD(state, u8 *, 0x20) != 0) {
        DrawPicwickFrogsTab(state);
    }
    if (M2C_FIELD(state, u8 *, 0x28) != 0) {
        DrawPicwickItemsTab(state);
    }
    if (M2C_FIELD(state, u8 *, 0x30) != 0) {
        DrawPicwickOptionsTab(state);
    }

    {
        u8 *slot = (u8 *) g_renderSlotHandleTable[5];
        u16 idx = *(u16 *) (slot + 0x14);
        ShapeTable *table = g_scene->shapeTable;
        ShapeRecord *shape = table->entries[idx].shape;

        EnableBlendingB();
        BindTextTexture(shape->firstPrimitive.textureId);
        SetTevPresetB(1);
    }
    for (i = 0; i < 5; i++) {
        u8 count = M2C_FIELD(saveSlot, u8 *, i + 0x19);

        if (count != 0) {
            u8 *rec = (u8 *) state + i * 0x10;

            DrawQuadOffsetXY(&g_picwickTabRects[count + 0xA], 1,
                (s32) M2C_FIELD(rec, f32 *, 0x22C), (s32) M2C_FIELD(rec, f32 *, 0x49C));
        }
    }

    {
        u8 *slot = (u8 *) g_renderSlotHandleTable[4];
        u16 idx = *(u16 *) (slot + 0x14);
        ShapeTable *table = g_scene->shapeTable;
        ShapeRecord *shape = table->entries[idx].shape;

        EnableBlendingB();
        BindTextTexture(shape->firstPrimitive.textureId);
        SetTevPresetB(1);
    }
    for (i = 0; i < 3; i++) {
        u8 count = M2C_FIELD(saveSlot, u8 *, i + 6);

        if (count != 0) {
            u8 *rec = (u8 *) state + i * 0x10;

            DrawQuadOffsetXY(&g_picwickFrameRects[count + 0x20], 1,
                (s32) M2C_FIELD(rec, f32 *, 0x34C), (s32) M2C_FIELD(rec, f32 *, 0x5BC));
        }
    }

    {
        u8 *slot = (u8 *) g_renderSlotHandleTable[5];
        u16 idx = *(u16 *) (slot + 0x14);
        ShapeTable *table = g_scene->shapeTable;
        ShapeRecord *shape = table->entries[idx].shape;

        EnableBlendingB();
        BindTextTexture(shape->firstPrimitive.textureId);
        SetTevPresetA(1);
    }
    for (i = 0; i < 3; i++) {
        u32 color = ((u8) (s32) (kFrogGlowAlphaScale255 * M2C_FIELD(state, f32 *, 0x34 + i * 8))) | 0xFFFF0000 | 0xFF00;

        DrawColoredQuadOffset(&g_picwickTabRects[41], 1, color, 0x17 + i * 0xC4, 0x18);
    }

    if (M2C_FIELD(state, u8 *, 0x50) != 0) {
        u32 color = ((u8) (s32) (kFrogGlowAlphaScale255 * M2C_FIELD(state, f32 *, 0x4C))) | 0xFFFF0000 | 0xFF00;

        DrawColoredQuadOffset(&g_picwickTabRects[10], 1, color,
            (s32) M2C_FIELD(state, f32 *, 0xCC), (s32) M2C_FIELD(state, f32 *, 0xDC));
    }

    if (M2C_FIELD(state, u8 *, 0x7DC) != 0) {
        DrawPicwickSelectionWindow(state);
    }

    {
        u8 *slot = (u8 *) g_renderSlotHandleTable[5];
        u16 idx = *(u16 *) (slot + 0x14);
        ShapeTable *table = g_scene->shapeTable;
        ShapeRecord *shape = table->entries[idx].shape;

        EnableBlendingB();
        BindTextTexture(shape->firstPrimitive.textureId);
        SetTevPresetA(1);
    }
    if (M2C_FIELD(state, u8 *, 0x50) < 0xFF) {
        u32 color = ((u8) (s32) (kFrogGlowAlphaScale255 * (lbl_8029DBA8 - M2C_FIELD(state, f32 *, 0x4C)))) | 0xFFFF0000 | 0xFF00;

        DrawColoredQuadOffset(&g_picwickTabRects[44], 1, color,
            (s32) M2C_FIELD(state, f32 *, 0xEC), (s32) M2C_FIELD(state, f32 *, 0xFC));
    }

    if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
        DrawScreenFadeOverlay(&g_screenFadeOverlay);
    }
    if (g_fadeState.phase != 0) {
        DrawFadeState(&g_fadeState);
    }

    RestoreRenderState();
    FinishFrameCopy();
}
