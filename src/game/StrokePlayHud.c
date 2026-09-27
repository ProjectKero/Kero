#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/StrokePlayHud.h"
#include "game/Actor.h"
#include "game/AllocWidgetRecord.h"
#include "game/DolphinRuntimeState.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawQuadAtCorners.h"
#include "game/MessageChannelParams.h"
#include "game/RenderPipelineState.h"
#include "game/Scene.h"
#include "game/SetSlotOption.h"
#include "game/SetTevPresetA.h"
#include "game/TevStageSetters.h"
#include "game/game.h"

static void DrawStrokePlayGlyphQuad(FontAtlasContext *atlas, GlyphQuadCursor *cursor, s16 u, s16 v);

/* The texture of the HUD shape in render slot 0x126, which every piece of
 * the Stroke Play HUD is drawn from. */
static inline s32 GetStrokePlayHudTextureId(void) {
    ShapeRecord *shape = g_scene->shapeTable->entries[((Actor *) g_renderSlotHandleTable[0x126])->param2].shape;

    return shape->textureId;
}

/**
 * @note Address: 0x80098A78
 * @note Size: 0x148
 * @note Match: 95.67% (fuzzy)
 *
 * What DrawActiveWidgetRecords draws instead in Stroke Play: every active
 * record with a glyph buffer and without flags bit 0x4 gets the Stroke
 * Play message panel (unless flags bit 0x800 is set) - the portrait, both
 * caps and the stretched middle strip, plus the "more text" marker while
 * flags bit 0x4000 is set - and then its text (DrawStrokePlayWidgetText).
 * Unlike the normal draw there is no open/close scaling and no per-record
 * position: the panel sits at a fixed place on screen.
 *
 * NonMatching: retail keeps the record cursor in its own register (a
 * `mr` copy of `mgr`); this build reuses `mgr`'s, shifting every saved
 * register. A permuter run reached 100% only with an inert
 * `if ((mgr && mgr) && mgr) {}` ahead of the null check, not landed.
 */
void DrawStrokePlayWidgetRecords(void) {
    s32 textureId = GetStrokePlayHudTextureId();
    WidgetRecordManager *mgr = g_widgetRecordManager;

    if (mgr != NULL) {
        s32 i;
        s32 mask = mgr->activeMask;

        for (i = 0; mask != 0; i++) {
            s32 bit = 1 << i;

            if (!(mask & bit)) {
                continue;
            }
            mask &= ~bit;

            if (mgr->records[i].buffer1 == NULL || (mgr->records[i].flags & 4)) {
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
    GlyphTableEntry **glyphGrid = record->buffer1;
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
 * @note Address: 0x80098E0C
 * @note Size: 0x1B0
 * @note Match: 97.04% (fuzzy)
 *
 * This file's copy of DrawWidgetGlyphQuad: one glyph quad at `cursor`,
 * `advance` x `rowStep` pixels, textured from atlas cell (u, v), except
 * that it always draws at depth 1.0 instead of `cursor->z`.
 *
 * NonMatching: the same residual as DrawWidgetGlyphQuad - retail holds
 * the GX FIFO address in r6 and `v` in r7, this build uses r4 and r3.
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
