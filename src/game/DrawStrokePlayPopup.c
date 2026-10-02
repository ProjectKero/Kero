#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/DrawEngineFlush.h"
#include "game/DrawMultilineText.h"
#include "game/DrawOffsetQuad.h"
#include "game/DrawQuadAtCorners.h"
#include "game/DrawStrokePlayPopup.h"
#include "game/Message.h"
#include "game/MessageChannelParams.h"
#include "game/PadTriggerPopup.h"
#include "game/PsVec.h"
#include "game/RenderPipelineState.h"
#include "game/SetSlotOption.h"
#include "game/SetTevPresetA.h"
#include "game/SharedConstants.h"
#include "game/StrokePlayHud.h"
#include "game/TevStageSetters.h"

extern const f32 lbl_8029EAA8;
extern const f32 lbl_8029EABC;
extern const f32 lbl_8029EAC0;
extern const f32 lbl_8029EAC4;
extern const f32 lbl_8029EAC8;
extern const f32 lbl_8029EACC;
extern const f32 lbl_8029EAD0;

/**
 * @note Address: 0x80099170
 * @note Size: 0x5D4
 * @note Match: 88.21% (fuzzy)
 *
 * The draw function of Stroke Play popup kind 0 (g_strokePlayPopupDrawFns):
 * like DrawPadTriggerPopup it lays the visible items out as rows `lineHeight`
 * apart, the last one sliding down into place while the popup opens
 * (`openness` below 1) and the whole popup drawn between `pos` and `slidePos`
 * while it slides. Each row is three HUD rects, the highlighted item's set
 * (g_strokePlayHudRects[6]-[8]) or the plain set ([9]-[11]), and its text in a
 * blue-grey, or a pale one for the highlighted item. The popup's viewport size
 * arguments are not read.
 *
 * NonMatching: float register numbering, and retail evaluates the rect
 * coordinates in a different order (about five instructions fewer).
 */
void DrawStrokePlayPopup(PadTriggerPopupRecord *record, s32 textureId, f32 openness, f32 viewportWidth,
                         f32 viewportHeight) {
    Vec pos;
    f32 step;
    s32 shown;
    s32 i;

    if (record->flags & 0xC) {
        LerpS16Vec(&pos, &record->pos, &record->slidePos, openness);
    } else {
        S16VecToVec(&pos, &record->pos);
    }
    step = lbl_8029EAA8 / record->visibleCount;
    shown = openness * record->visibleCount + lbl_8029EAA8;
    if (shown > record->visibleCount) {
        shown = record->visibleCount;
    }
    for (i = 0; i < record->itemCount; i++) {
        if (!(record->items[i].flags & PAD_TRIGGER_POPUP_ITEM_HIDDEN)) {
            if (--shown == 0) {
                break;
            }
        }
    }
    for (; i >= 0; i--) {
        f32 slide;
        f32 y;
        f32 left;
        f32 top;
        s32 highlighted;

        if (openness >= lbl_8029EAA8) {
            slide = lbl_8029EABC;
        } else {
            slide = openness - i * step;
            if (slide >= step) {
                slide = lbl_8029EABC;
            }
        }
        highlighted = (record->items[i].flags >> 3) & 1;
        y = record->lineHeight * (i + slide) + pos.y;
        SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 0);
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0);
        SetSlotOption(0, 1, 2);
        SetSlotOption(0, 2, 0);
        SetSlotOption(0, 4, 2);
        SetSlotOption(0, 5, 0);
        SetSlotOption(1, 1, 1);
        SetSlotOption(1, 4, 1);
        SetChannelParams(0, 0xF, 0, 0, 0, 1);
        SetChannelParams(2, 0xF, 0, 0, 0, 1);
        SetTevOrder(0, 0xFF, 0xFF, 4);
        SetTexCoordGenCount(0);
        DisableTexCoordGen(0, 1, 4, 0x3C);
        SetTevOrder(0, 0, 0, 4);
        SetTexCoordGenCount(1);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
        SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
        SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 0);
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 0);
        EnableBlendingB();
        BindTextTexture(textureId);
        top = y - lbl_8029EAC4;
        left = pos.x - lbl_8029EAC0;
        SetTevPresetB(1);
        if (highlighted) {
            s32 topInt = (s32) top;
            s32 capX = (s32) (lbl_8029EAC8 + left);

            DrawQuadOffsetXY(&g_strokePlayHudRects[6], 1, (s32) left, topInt);
            DrawQuadOffsetXY(&g_strokePlayHudRects[7], 1, capX, topInt);
            DrawQuadAtCorners(&g_strokePlayHudRects[8], 1, (s32) (lbl_8029EACC + left), topInt, capX,
                              (s32) (lbl_8029EAD0 + top));
        } else {
            s32 topInt = (s32) top;
            s32 capX = (s32) (lbl_8029EAC8 + left);

            DrawQuadOffsetXY(&g_strokePlayHudRects[9], 1, (s32) left, topInt);
            DrawQuadOffsetXY(&g_strokePlayHudRects[10], 1, capX, topInt);
            DrawQuadAtCorners(&g_strokePlayHudRects[11], 1, (s32) (lbl_8029EACC + left), topInt, capX,
                              (s32) (lbl_8029EAD0 + top));
        }
        ClearVtxDesc(0);
        SetVtxAttr(0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
        SetVtxAttr(0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        SetFontAtlas(0);
        DrawMultilineText((s32) pos.x, (s32) y + 6, 0x12, 0x18, 1, record->items[i].text,
                          (record->items[i].flags & PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED) ? 0x78FF : 0x49FF);
    }
}
