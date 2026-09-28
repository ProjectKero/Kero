#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/Message.h"
#include "game/MessageChannelParams.h"
#include "game/DrawEngineFlush.h"
#include "game/TevStageSetters.h"
#include "game/game.h"
#include "game/SetSlotOption.h"
#include "game/LayoutText.h"
#include "game/LayoutTextLine.h"
#include "game/DrawTextGlyphs.h"
#include "game/PadTriggerPopup.h"
#include "game/PsVec.h"

extern FontAtlasContext *g_activeFontAtlas;

/* One row's frame quad, in `color`. */
static inline void DrawPadTriggerPopupFrame(PadTriggerPopupFrame *frame, u32 color, f32 x, f32 y, f32 z) {
    u8 *colorBytes = (u8 *) &color;

    SetChannelParams(0, 8, 1);
    SetChannelParams(2, 8, 1);
    SetTevOrderChannel(0, 4);
    FlushChannelState();

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(x, y, z);
    GXColor4u8(colorBytes[0], colorBytes[1], colorBytes[2], colorBytes[3]);
    GXTexCoord2s16(frame->u0, frame->v0);
    GXPosition3f32(x + frame->width, y, z);
    GXColor4u8(colorBytes[0], colorBytes[1], colorBytes[2], colorBytes[3]);
    GXTexCoord2s16(frame->u1, frame->v0);
    GXPosition3f32(x + frame->width, y + frame->height, z);
    GXColor4u8(colorBytes[0], colorBytes[1], colorBytes[2], colorBytes[3]);
    GXTexCoord2s16(frame->u1, frame->v1);
    GXPosition3f32(x, y + frame->height, z);
    GXColor4u8(colorBytes[0], colorBytes[1], colorBytes[2], colorBytes[3]);
    GXTexCoord2s16(frame->u0, frame->v1);
    GXEnd();
}

/**
 * @note Address: 0x800BB8B8
 * @note Size: 0x4A0
 * @note Match: 99.49% (fuzzy)
 *
 * The draw function of popup kind 0 (lbl_8029BDC0): draws the record's items
 * as rows of its style's frame, `lineHeight` apart, with each item's text
 * centred in its row. While the popup opens (`openness` below 1) only as
 * many visible items as `openness` covers are drawn, the last one sliding
 * down into place; a sliding popup is drawn between `pos` and `slidePos`.
 * Rows use the disabled, highlighted or plain item colour.
 *
 * The remaining gap is in the DrawTextCenteredInBox call's argument setup:
 * retail loads the item's text after the frame's size, so the frame
 * pointer sits in r4, where this build loads the text first and uses r5.
 */
void DrawPadTriggerPopup(PadTriggerPopupRecord *record, s32 texture, f32 openness) {
    Vec pos;
    s32 i;
    u32 color;
    PadTriggerPopupFrame *frame;
    f32 step;
    f32 slide;
    f32 y;
    f32 z;
    s32 shown;

    if (record->flags & 0xC) {
        LerpS16Vec(&pos, &record->pos, &record->slidePos, openness);
    } else {
        S16VecToVec(&pos, &record->pos);
    }

    step = 1.0f / record->visibleCount;
    shown = openness * record->visibleCount + 1.0f;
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

    SetFontAtlas(record->font);
    ClearVtxDesc(0);
    SetVtxAttr(0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    SetVtxAttr(0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
    SetRenderOption(RENDER_OPTION_TEV_COLOR0_ALIAS, 0);

    for (; i >= 0; i--) {
        if (openness >= 1.0f) {
            slide = 0.0f;
        } else {
            slide = openness - i * step;
            if (slide >= step) {
                slide = 0.0f;
            }
        }
        y = record->lineHeight * (i + slide) + pos.y;
        if (record->items[i].flags & PAD_TRIGGER_POPUP_ITEM_DISABLED) {
            color = record->disabledColor;
        } else if (record->items[i].flags & PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED) {
            color = record->highlightColor;
        } else {
            color = record->itemColor;
        }
        z = i * step + pos.z;

        BindTextTexture(texture);
        DrawPadTriggerPopupFrame(&lbl_802500B0[record->style], color, pos.x, y, z);

        SetRenderOption(RENDER_OPTION_TEV_COLOR0_ALIAS, record->textColor);
        frame = &lbl_802500B0[record->style];
        DrawTextCenteredInBox(color, record->items[i].text, frame->width, frame->height, -1, pos.x, y, pos.z);
    }
}

/**
 * @note Address: 0x800BBD58
 * @note Size: 0x11C
 * @note Match: 100% (fuzzy)
 *
 * Draws `text` as one line centred in a `boxWidth` x `boxHeight` box whose
 * top-left corner is (`x`, `y`): lays it out with LayoutTextLine, then
 * emits it with DrawGlyphQuadsForAtlas. The horizontal offset is the
 * integer half of the spare width. `unused` is never read; the only caller
 * passes -1.
 */
void DrawTextCenteredInBox(u32 colorInt, char *text, s32 boxWidth, s32 boxHeight, s32 unused, f32 x, f32 y, f32 depth) {
    GlyphMetric glyphs[256];
    DrawGlyphParams params;
    s32 width;
    FontAtlasContext *atlas = g_activeFontAtlas;
    s32 count = LayoutTextLine(text, glyphs, &params, &width);

    if (count != 0) {
        y += ((f32) boxHeight - params.cellHeight) / 2;
        x += (boxWidth - width) / 2;
        DrawGlyphQuadsForAtlas(atlas, &params, colorInt, glyphs, count, x, y, depth);
    }
}

/**
 * @note Address: 0x800BBE74
 * @note Size: 0x90
 * @note Match: 100% (fuzzy)
 *
 * A float-coordinate sibling of DrawTextLine (game/Message.c): lays
 * out `text` via LayoutText, then delegates the actual glyph emission
 * to DrawGlyphQuadsForAtlas below. `styleId` is unused; every caller
 * passes 0x12.
 */
void DrawTextGlyphs(u32 colorInt, char *text, s32 styleId, f32 x, f32 y, f32 scale) {
    GlyphMetric glyphs[256];
    DrawGlyphParams params;
    FontAtlasContext *atlas = g_activeFontAtlas;
    s32 count = LayoutText(text, glyphs, &params);

    if (count != 0) {
        DrawGlyphQuadsForAtlas(atlas, &params, colorInt, glyphs, count, x, y, scale);
    }
}

/**
 * @note Address: 0x800BBF04
 * @note Size: 0x208
 * @note Match: 100% (fuzzy)
 *
 * The explicit-atlas sibling of game/Message.c's DrawGlyphQuads (called
 * by DrawTextGlyphs and DrawTextCenteredInBox above): the
 * same per-glyph POS3f32 + COLOR4u8 + TEXCOORD2s16 quad loop, advancing
 * `x` by each glyph's `advance`, but it binds `atlas`'s texture and sets up
 * its own slot/channel/TEV state first instead of relying on the caller.
 * The four color bytes are read straight out of `colorInt`'s stack slot.
 */
void DrawGlyphQuadsForAtlas(FontAtlasContext *atlas, DrawGlyphParams *params, s32 colorInt, GlyphMetric *glyphs, s32 count, f32 x, f32 y, f32 depth) {
    u8 *colorBytes = (u8 *) &colorInt;
    s32 i;

    BindTextTexture(atlas->textureId);
    SetSlotOption(1, SLOT_OPTION_COLOR_PRESET, 1);
    SetSlotOption(1, SLOT_OPTION_ALPHA_PRESET, 1);
    SetChannelParams(0, 8, 1);
    SetTevOrderChannel(0, 4);
    FlushChannelState();

    GXBegin(GX_QUADS, GX_VTXFMT0, count * 4);

    for (i = 0; i < count; i++) {
        s16 u = glyphs[i].u;
        s16 v = glyphs[i].v;
        s16 advance = glyphs[i].advance;
        s16 uWidth = advance * params->atlasCellWidth;

        GXPosition3f32(x, y, depth);
        GXColor4u8(colorBytes[0], colorBytes[1], colorBytes[2], colorBytes[3]);
        GXTexCoord2s16(u, v);

        GXPosition3f32(x + advance, y, depth);
        GXColor4u8(colorBytes[0], colorBytes[1], colorBytes[2], colorBytes[3]);
        GXTexCoord2s16(u + uWidth, v);

        GXPosition3f32(x + advance, y + params->cellHeight, depth);
        GXColor4u8(colorBytes[0], colorBytes[1], colorBytes[2], colorBytes[3]);
        GXTexCoord2s16(u + uWidth, v + params->unkA);

        GXPosition3f32(x, y + params->cellHeight, depth);
        GXColor4u8(colorBytes[0], colorBytes[1], colorBytes[2], colorBytes[3]);
        GXTexCoord2s16(u, v + params->unkA);

        x += advance;
    }
    GXEnd();
}
