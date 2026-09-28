#include <dolphin/types.h>
#include <dolphin/gx.h>
#include <stdlib.h>
#include "game/DrawBillboardNumber.h"
#include "game/DrawEngineFlush.h"
#include "game/GameState.h"
#include "game/Message.h"
#include "game/RenderPipelineState.h"
#include "game/SetSlotOption.h"
#include "game/TevStageSetters.h"
#include "game/TextureCacheEntry.h"

Vec g_billboardGlyphPositions[8] ATTRIBUTE_ALIGN(32) = {
    {-0.3753903f, 0.013258249f, 0.0f},
    {-0.13674176f, -0.22539029f, 0.0f},
    {-0.16325825f, 0.22539029f, 0.0f},
    {0.07539028f, -0.013258249f, 0.0f},
    {0.0f, 0.16875f, 0.0f},
    {0.0f, -0.16875f, 0.0f},
    {0.3f, 0.16875f, 0.0f},
    {0.3f, -0.16875f, 0.0f},
};

Vec g_billboardTwoDigitPositions[8] ATTRIBUTE_ALIGN(32) = {
    {-0.45f, 0.16875f, 0.0f},
    {-0.45f, -0.16875f, 0.0f},
    {-0.15f, 0.16875f, 0.0f},
    {-0.15f, -0.16875f, 0.0f},
    {0.15f, 0.16875f, 0.0f},
    {0.15f, -0.16875f, 0.0f},
    {0.45f, 0.16875f, 0.0f},
    {0.45f, -0.16875f, 0.0f},
};

Vec g_billboardThreeDigitPositions[10] ATTRIBUTE_ALIGN(32) = {
    {-0.45f, 0.16875f, 0.0f},
    {-0.45f, -0.16875f, 0.0f},
    {-0.225f, 0.16875f, 0.0f},
    {-0.225f, -0.16875f, 0.0f},
    {0.0f, 0.16875f, 0.0f},
    {0.0f, -0.16875f, 0.0f},
    {0.225f, 0.16875f, 0.0f},
    {0.225f, -0.16875f, 0.0f},
    {0.45f, 0.16875f, 0.0f},
    {0.45f, -0.16875f, 0.0f},
};

u8 g_billboardQuadVertices[4][4] = {
    {0, 2, 3, 1},
    {2, 4, 5, 3},
    {4, 6, 7, 5},
    {6, 8, 9, 7},
};

GlyphUVRect g_billboardGlyphs[12] = {
    {0x1000, 0x2924, 0x2000, 0x3DB6},
    {0, 0, 0x1000, 0x1492},
    {0x1000, 0, 0x2000, 0x1492},
    {0x2000, 0, 0x3000, 0x1492},
    {0x3000, 0, 0x4000, 0x1492},
    {0, 0x1492, 0x1000, 0x2924},
    {0x1000, 0x1492, 0x2000, 0x2924},
    {0x2000, 0x1492, 0x3000, 0x2924},
    {0x3000, 0x1492, 0x4000, 0x2924},
    {0, 0x2924, 0x1000, 0x3DB6},
    {0x3000, 0x2924, 0x4000, 0x3DB6},
    {0x2000, 0x2924, 0x3000, 0x3DB6},
};

Vec g_billboardTwoDigitPositionsSmall[8] ATTRIBUTE_ALIGN(32) = {
    {-0.315f, 0.118125f, 0.0f},
    {-0.315f, -0.118125f, 0.0f},
    {-0.105000004f, 0.118125f, 0.0f},
    {-0.105000004f, -0.118125f, 0.0f},
    {0.105000004f, 0.118125f, 0.0f},
    {0.105000004f, -0.118125f, 0.0f},
    {0.315f, 0.118125f, 0.0f},
    {0.315f, -0.118125f, 0.0f},
};

Vec g_billboardThreeDigitPositionsSmall[10] ATTRIBUTE_ALIGN(32) = {
    {-0.315f, 0.118125f, 0.0f},
    {-0.315f, -0.118125f, 0.0f},
    {-0.1575f, 0.118125f, 0.0f},
    {-0.1575f, -0.118125f, 0.0f},
    {0.0f, 0.118125f, 0.0f},
    {0.0f, -0.118125f, 0.0f},
    {0.1575f, 0.118125f, 0.0f},
    {0.1575f, -0.118125f, 0.0f},
    {0.315f, 0.118125f, 0.0f},
    {0.315f, -0.118125f, 0.0f},
};

/* The level's number textures (g_levelData +0x4AC and +0x4B8): the glyph
 * sheet for positive numbers and the one for negative numbers. */
#define LEVEL_NUMBER_TEXTURE(index) (((TextureCacheEntry *) ((u8 *) g_levelData + 0x4AC))[index])

/* Binds `texture` and sets up blended, unlit drawing of position-indexed,
 * directly textured glyph quads. */
static inline void BeginBillboardNumber(s32 texture) {
    BindTextTexture(texture);
    SetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 2);
    SetSlotOption(0, SLOT_OPTION_REMAP_COLOR_TEXC_TEXA, 2);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, GX_BL_SRCALPHA);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, GX_BL_INVSRCALPHA);
    SetTevOrder(0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    ClearVtxDesc(GX_VTXFMT0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_INDEX8, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    FlushChannelState();
}

/* One glyph quad: the positions `quad` indexes, textured with `rect`. */
static inline void DrawGlyphQuad(u8 *quad, GlyphUVRect *rect) {
    GXPosition1x8(quad[0]);
    GXTexCoord2s16(rect->u0, rect->v0);
    GXPosition1x8(quad[1]);
    GXTexCoord2s16(rect->u1, rect->v0);
    GXPosition1x8(quad[2]);
    GXTexCoord2s16(rect->u1, rect->v1);
    GXPosition1x8(quad[3]);
    GXTexCoord2s16(rect->u0, rect->v1);
}

/**
 * @note Address: 0x80061338
 * @note Size: 0x6C4
 * @note Match: 98.95% (fuzzy)
 *
 * Draws a billboard number node's value as glyph quads. With
 * BILLBOARD_NUMBER_GLYPH it is a single glyph after a tilted plus sign (a
 * times sign). Otherwise it is the value's sign followed by two digits (up
 * to 99) or three, from the level's positive or negative number texture.
 *
 * NonMatching: register numbering only (the quad loops' cursors and abs()).
 */
void DrawBillboardNumber(BillboardNumber *number) {
    GlyphUVRect *rects[4];
    s16 value;
    s32 absValue;
    s32 i;

    if (number->flags & BILLBOARD_NUMBER_GLYPH) {
        BeginBillboardNumber(LEVEL_NUMBER_TEXTURE(0).boundIndex);
        rects[0] = &g_billboardGlyphs[BILLBOARD_GLYPH_PLUS];
        rects[1] = &g_billboardGlyphs[number->value];
        GXSetArray(GX_VA_POS, g_billboardGlyphPositions, sizeof(Vec));
        GXBegin(GX_QUADS, GX_VTXFMT0, 8);
        for (i = 0; i < 2; i++) {
            DrawGlyphQuad(g_billboardQuadVertices[i * 2], rects[i]);
        }
        GXEnd();
        return;
    }

    value = number->value;
    absValue = abs(value);
    if (absValue < 100) {
        if (value >= 0) {
            BeginBillboardNumber(LEVEL_NUMBER_TEXTURE(0).boundIndex);
            rects[0] = &g_billboardGlyphs[BILLBOARD_GLYPH_PLUS];
        } else {
            BeginBillboardNumber(LEVEL_NUMBER_TEXTURE(1).boundIndex);
            rects[0] = &g_billboardGlyphs[BILLBOARD_GLYPH_MINUS];
        }
        rects[1] = &g_billboardGlyphs[absValue / 10];
        rects[2] = &g_billboardGlyphs[absValue % 10];
        GXSetArray(GX_VA_POS, g_billboardTwoDigitPositions, sizeof(Vec));
        GXBegin(GX_QUADS, GX_VTXFMT0, 12);
        for (i = 0; i < 3; i++) {
            DrawGlyphQuad(g_billboardQuadVertices[i], rects[i]);
        }
        GXEnd();
        return;
    }

    if (value >= 0) {
        BeginBillboardNumber(LEVEL_NUMBER_TEXTURE(0).boundIndex);
        rects[0] = &g_billboardGlyphs[BILLBOARD_GLYPH_PLUS];
    } else {
        BeginBillboardNumber(LEVEL_NUMBER_TEXTURE(1).boundIndex);
        rects[0] = &g_billboardGlyphs[BILLBOARD_GLYPH_MINUS];
    }
    rects[1] = &g_billboardGlyphs[absValue / 100];
    rects[2] = &g_billboardGlyphs[absValue % 100 / 10];
    rects[3] = &g_billboardGlyphs[absValue % 100 % 10];
    GXSetArray(GX_VA_POS, g_billboardThreeDigitPositions, sizeof(Vec));
    GXBegin(GX_QUADS, GX_VTXFMT0, 16);
    for (i = 0; i < 4; i++) {
        DrawGlyphQuad(g_billboardQuadVertices[i], rects[i]);
    }
    GXEnd();
}
