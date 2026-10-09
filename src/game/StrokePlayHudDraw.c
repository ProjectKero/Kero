#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/StrokePlayHud.h"
#include "game/StrokePlayHudDraw.h"
#include "game/Actor.h"
#include "game/WidgetRecords.h"
#include "game/WidgetRecord.h"
#include "game/DolphinRuntimeState.h"
#include "game/RenderPipeline.h"
#include "game/DrawQuadAtCorners.h"
#include "game/RenderPipelineState.h"
#include "game/GameStates.h"
#include "game/Scene.h"
#include "game/TevSlotOption.h"
#include "game/SetTevPresetA.h"
#include "game/game.h"
#include "game/main.h"
#include "game/DrawMultilineText.h"
#include "game/DrawQuad.h"
#include "game/Message.h"
#include "game/PadTriggerPopup.h"
#include "game/ChampionLevel.h"
#include "game/PsVec.h"
#include "game/SharedConstants.h"
#include "game/BlizzardMonster.h"

static void DrawStrokePlayGlyphQuad(FontAtlasContext *atlas, GlyphQuadCursor *cursor, s16 u, s16 v);




static void DrawStrokePlayGlyphQuad(FontAtlasContext *atlas, GlyphQuadCursor *cursor, s16 u, s16 v);















/* The texture of the HUD shape in render slot 0x126, which every piece of
 * the Stroke Play HUD is drawn from. */
TexturedRect g_strokePlayHudRects[12] = {
    { 41, 20, 169, 148, 0, 10752, 4096, 14848 },
    { 169, 28, 225, 140, 4096, 10752, 5888, 14336 },
    { 561, 28, 593, 140, 6144, 10752, 7168, 14336 },
    { 0, 0, 8, 112, 5888, 10752, 6144, 14336 },
    { 555, 100, 579, 124, 10240, 10752, 11008, 11520 },
    { 80, 72, 560, 408, 0, 0, 15360, 10752 },
    { 0, 0, 64, 48, 7168, 10752, 9216, 12288 },
    { 0, 0, 24, 48, 9472, 10752, 10240, 12288 },
    { 0, 0, 8, 48, 9216, 10752, 9472, 12288 },
    { 0, 0, 64, 48, 7168, 12288, 9216, 13824 },
    { 0, 0, 24, 48, 9472, 12288, 10240, 13824 },
    { 0, 0, 8, 48, 9216, 12288, 9472, 13824 },
};

/* Stroke Play's popup draw functions, by a record's kind. */
void (*g_strokePlayPopupDrawFns[2])(PadTriggerPopupRecord *record, s32 textureId, f32 openness, f32 viewportWidth,
                                    f32 viewportHeight) = {
    DrawStrokePlayPopup,
    DrawStrokePlayPopupNone,
};

static inline s32 GetStrokePlayHudTextureId(void) {
    ShapeRecord *shape = g_scene->shapeTable->entries[(g_actorTable[0x126])->param2].shape;

    return shape->firstPrimitive.textureId;
}

/**
 * @note Address: 0x80099170
 * @note Size: 0x5D4
 * @note Match: 88.32% (fuzzy)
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
    for (; i >= 0; i--) {
        f32 slide;
        f32 left;
        f32 top;
        f32 y;
        s32 highlighted;

        if (openness >= 1.0f) {
            slide = 0.0f;
        } else {
            slide = openness - i * step;
            if (slide >= step) {
                slide = 0.0f;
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
        left = pos.x - 55.0f;
        top = y - 6.5f;
        SetTevPresetB(1);
        if (highlighted) {
            s32 topInt = (s32) top;
            s32 capX = (s32) (376.0f + left);

            DrawQuadOffsetXY(&g_strokePlayHudRects[6], 1, (s32) left, topInt);
            DrawQuadOffsetXY(&g_strokePlayHudRects[7], 1, capX, topInt);
            DrawQuadAtCorners(&g_strokePlayHudRects[8], 1, (s32) (64.0f + left), topInt, capX,
                              (s32) (48.0f + top));
        } else {
            s32 topInt = (s32) top;
            s32 capX = (s32) (376.0f + left);

            DrawQuadOffsetXY(&g_strokePlayHudRects[9], 1, (s32) left, topInt);
            DrawQuadOffsetXY(&g_strokePlayHudRects[10], 1, capX, topInt);
            DrawQuadAtCorners(&g_strokePlayHudRects[11], 1, (s32) (64.0f + left), topInt, capX,
                              (s32) (48.0f + top));
        }
        ClearVtxDesc(0);
        SetVtxAttr(0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
        SetVtxAttr(0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        SetFontAtlas(0);
        DrawMultilineText((s32) pos.x, y + 6, 0x12, 0x18, 1, record->items[i].text,
                          (record->items[i].flags & PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED) ? 0x78FF : 0x49FF);
    }
}

/**
 * @note Address: 0x8009916C
 * @note Size: 0x4
 * @note Match: 100% (fuzzy)
 *
 * Draws nothing: popup kind 1's entry in g_strokePlayPopupDrawFns.
 */
void DrawStrokePlayPopupNone(PadTriggerPopupRecord *record, s32 textureId, f32 openness, f32 viewportWidth, f32 viewportHeight) {
}

/**
 * @note Address: 0x80099064
 * @note Size: 0x108
 * @note Match: 100.00% (fuzzy)
 *
 * Stroke Play's version of DrawActivePadTriggerPopupRecords: draws every
 * active popup through g_strokePlayPopupDrawFns[kind], with the HUD
 * texture, its openness and the active view's viewport size.
 */
void DrawStrokePlayPopupRecords(void) {
    PadTriggerPopupManager *mgr = g_padTriggerPopupManager;

    if (mgr != NULL) {
        f32 viewportWidth = g_scene->activeView->viewportWidth;
        f32 viewportHeight = g_scene->activeView->viewportHeight;
        s32 textureId = GetStrokePlayHudTextureId();
        s32 mask = mgr->activeMask;
        s32 i;

        for (i = 0; mask != 0; i++) {
            s32 bit = 1 << i;

            if (mask & bit) {
                mask &= ~bit;
                g_strokePlayPopupDrawFns[mgr->records[i].kind](&mgr->records[i], textureId, mgr->records[i].openness,
                                                               viewportWidth, viewportHeight);
            }
        }
    }
}

/**
 * @note Address: 0x80098FBC
 * @note Size: 0xA8
 * @note Match: 100.00% (fuzzy)
 *
 * Draws Stroke Play's large overlay panel (g_strokePlayHudRects[5]) in
 * white at `alpha` (0..1) opacity. UpdateLevelStateStrokePlay calls it
 * while its fade value is above 0.
 */
void DrawStrokePlayOverlayPanel(f32 alpha) {
    s32 textureId = GetStrokePlayHudTextureId();

    EnableBlendingB();
    BindTextTexture(textureId);
    SetTevPresetA(1);
    DrawColoredQuad(&g_strokePlayHudRects[5], 1, 0xFFFFFF00 | (u8) (255.0f * alpha));
}

/**
 * @note Address: 0x80098E0C
 * @note Size: 0x1B0
 * @note Match: 100% (fuzzy)
 *
 * This file's copy of DrawWidgetGlyphQuad: one glyph quad at `cursor`,
 * `advance` x `rowStep` pixels, textured from atlas cell (u, v), except
 * that it always draws at depth 1.0 instead of `cursor->z`.
 */
static void DrawStrokePlayGlyphQuad(FontAtlasContext *atlas, GlyphQuadCursor *cursor, s16 u, s16 v) {
    u8 *colorBytes = (u8 *) &cursor->color;
    s16 duU = (s16) (cursor->advance * (f32) atlas->atlasCellWidth);
    f32 z = 1.0f;

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);

    GXPosition3f32(cursor->x, cursor->y, z);
    GXColor4u8(colorBytes[0], colorBytes[1], colorBytes[2], colorBytes[3]);
    GXTexCoord2s16(u, v);

    GXPosition3f32(cursor->x + cursor->advance, cursor->y, z);
    GXColor4u8(colorBytes[0], colorBytes[1], colorBytes[2], colorBytes[3]);
    GXTexCoord2s16((s16) (u + duU), v);

    GXPosition3f32(cursor->x + cursor->advance, cursor->y + cursor->rowStep, z);
    GXColor4u8(colorBytes[0], colorBytes[1], colorBytes[2], colorBytes[3]);
    GXTexCoord2s16((s16) (u + duU), (s16) (v + atlas->unk2A));

    GXPosition3f32(cursor->x, cursor->y + cursor->rowStep, z);
    GXColor4u8(colorBytes[0], colorBytes[1], colorBytes[2], colorBytes[3]);
    GXTexCoord2s16(u, (s16) (v + atlas->unk2A));
    GXEnd();
}

/**
 * @note Address: 0x80098BC0
 * @note Size: 0x24C
 * @note Match: 100.00% (fuzzy)
 *
 * Stroke Play's version of DrawWidgetGlyphGrid: draws `record`'s glyph
 * grid in plain white, tinted by the record's `color` through TEV_COLOR2,
 * starting at the message panel's fixed text origin (221, 43) with a
 * 20-pixel row height. Each column advances by the previous glyph's
 * width, so an empty cell reuses the last one seen (18 before the first).
 */
void DrawStrokePlayWidgetText(WidgetRecord *record, FontAtlasContext *atlas) {
    GlyphQuadCursor cursor;
    GlyphTableEntry **glyphGrid = record->glyphs;
    s32 col;
    s32 row;

    cursor.color = record->color;
    BindTextTexture(atlas->textureId);
    SetChannelParams(0, 8, 1);
    SetChannelParams(2, 8, 1);
    SetTevOrderChannel(0, 4);
    SetSlotOption(1, SLOT_OPTION_COLOR_PRESET, 4);
    SetSlotOption(1, SLOT_OPTION_ALPHA_PRESET, 3);
    SetSlotOption(1, SLOT_OPTION_REMAP_ALPHA_APREV, 1);
    SetSlotOption(2, SLOT_OPTION_COLOR_PRESET, 1);
    SetSlotOption(2, SLOT_OPTION_ALPHA_PRESET, 1);
    SetRenderOption(RENDER_OPTION_TEV_COLOR2, cursor.color);
    SetTevColorIn(1, 0xF, 6, 0xC, 0xF);
    ClearVtxDesc(0);
    SetVtxAttr(0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    SetVtxAttr(0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
    FlushChannelState();

    cursor.y = 43.0f;
    cursor.z = record->z;
    cursor.advance = 18.0f;
    cursor.rowStep = 20.0f;
    for (row = 0; row < record->rows; row++) {
        cursor.x = 221.0f;
        for (col = 0; col < record->cols; col++) {
            GlyphTableEntry *glyph = *glyphGrid++;

            if (glyph != NULL) {
                s16 u = glyph->u * atlas->atlasCellWidth;
                s16 v = glyph->v * atlas->atlasCellHeight;

                cursor.advance = glyph->advance;
                cursor.color = 0xFFFFFFFF;
                DrawStrokePlayGlyphQuad(atlas, &cursor, u, v);
            }
            cursor.x += cursor.advance;
        }
        cursor.y += cursor.rowStep;
    }

    SetSlotOption(1, SLOT_OPTION_COLOR_PRESET, 1);
}

/**
 * @note Address: 0x80098A78
 * @note Size: 0x148
 * @note Match: 100% (fuzzy)
 *
 * What DrawActiveWidgetRecords draws instead in Stroke Play: every active
 * record with a glyph buffer and without flags bit 0x4 gets the Stroke
 * Play message panel (unless flags bit 0x800 is set) - the portrait, both
 * caps and the stretched middle strip, plus the "more text" marker while
 * flags bit 0x4000 is set - and then its text (DrawStrokePlayWidgetText).
 * Unlike the normal draw there is no open/close scaling and no per-record
 * position: the panel sits at a fixed place on screen.
 */
void DrawStrokePlayWidgetRecords(void) {
    s32 textureId = GetStrokePlayHudTextureId();
    WidgetRecordManager *mgr;

    if ((mgr = g_widgetRecordManager) != NULL) {
        s32 i;
        s32 mask = mgr->activeMask;

        for (i = 0; mask != 0; i++) {
            s32 bit = 1 << i;

            if (!(mask & bit)) {
                continue;
            }
            mask &= ~bit;

            if (mgr->records[i].glyphs == NULL || (mgr->records[i].flags & 4)) {
                continue;
            }

            if (!(mgr->records[i].flags & 0x800)) {
                EnableBlendingB();
                BindTextTexture(textureId);
                SetTevPresetB(1);
                DrawQuad(&g_strokePlayHudRects[0], 1);
                DrawQuad(&g_strokePlayHudRects[1], 1);
                DrawQuad(&g_strokePlayHudRects[2], 1);
                DrawQuadAtCorners(&g_strokePlayHudRects[3], 1, 225, 28, 561, 140);
                if (mgr->records[i].flags & 0x4000) {
                    DrawQuad(&g_strokePlayHudRects[4], 1);
                }
            }
            DrawStrokePlayWidgetText(&mgr->records[i], SetFontAtlas(mgr->records[i].fontId));
        }
    }
}
