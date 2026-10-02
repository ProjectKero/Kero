#include <dolphin/types.h>
#include <dolphin/gx.h>
#include <stdlib.h>
#include "game/DrawBillboardNumber.h"
#include "game/DrawEngineFlush.h"
#include "game/GameState.h"
#include "game/Message.h"
#include "game/RenderPipelineState.h"
#include "game/AlignedMtx44.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/DrawShapePrimitiveSeparateUvs.h"
#include "game/ScaleMtx44Rows3.h"
#include "game/SetChannelMtx.h"
#include "game/SharedConstants.h"
#include "game/TransposeMtx44InPlace.h"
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
/* A plain (not 16-byte aligned) matrix, copied word by word. */
typedef struct BillboardMtx {
    Mtx44 m;
} BillboardMtx;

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
 * @note Address: 0x80060F38
 * @note Size: 0x400
 *
 * Draws `value` (a sign and two digits below 100, else a sign and three) as
 * glyph quads from the level's positive number texture, faded by `alpha`
 * (clamped to 0 to 1 and fed to the texture stage's constant colour). With
 * `small` it uses the rows at 0.7 scale. A negative value under 100 takes its
 * sign from glyph 21, which is past the 12 glyphs of the table (retail reads
 * the small position rows there), so only non-negative values are ever drawn
 * that way.
 */
void DrawBillboardNumberFaded(s32 value, BOOL small, f32 alpha) {
    GlyphUVRect *rects[4];
    s32 i;

    BindTextTexture(LEVEL_NUMBER_TEXTURE(0).boundIndex);
    SetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 2);
    SetSlotOption(0, SLOT_OPTION_REMAP_COLOR_TEXC_TEXA, 2);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, GX_BL_SRCALPHA);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, GX_BL_INVSRCALPHA);
    SetTevOrder(0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    ClearVtxDesc(GX_VTXFMT0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_INDEX8, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    if (alpha > lbl_8029DC38) {
        alpha = lbl_8029DC38;
    } else if (alpha < kExtraDataField0x2CZero) {
        alpha = kExtraDataField0x2CZero;
    }
    SetRenderOption(RENDER_OPTION_TEV_COLOR0_ALIAS, (u8) (s32) (lbl_8029DC40 * alpha));
    SetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 4);
    SetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_TEXA, 3);
    SetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_APREV, 2);
    FlushChannelState();

    if (value < 100) {
        if (value >= 0) {
            rects[0] = &g_billboardGlyphs[BILLBOARD_GLYPH_PLUS];
        } else {
            rects[0] = &g_billboardGlyphs[21];
        }
        rects[1] = &g_billboardGlyphs[value / 10];
        rects[2] = &g_billboardGlyphs[value % 10];
        if (small) {
            GXSetArray(GX_VA_POS, g_billboardTwoDigitPositionsSmall, sizeof(Vec));
        } else {
            GXSetArray(GX_VA_POS, g_billboardTwoDigitPositions, sizeof(Vec));
        }
        GXBegin(GX_QUADS, GX_VTXFMT0, 12);
        for (i = 0; i < 3; i++) {
            GlyphUVRect *rect = rects[i];
            u8 *quad = g_billboardQuadVertices[i];
        
            GXPosition1x8(quad[0]);
            GXTexCoord2s16(rect->u0, rect->v0);
            GXPosition1x8(quad[1]);
            GXTexCoord2s16(rect->u1, rect->v0);
            GXPosition1x8(quad[2]);
            GXTexCoord2s16(rect->u1, rect->v1);
            GXPosition1x8(quad[3]);
            GXTexCoord2s16(rect->u0, rect->v1);
        }
        GXEnd();
        return;
    }

    if (value >= 0) {
        rects[0] = &g_billboardGlyphs[BILLBOARD_GLYPH_PLUS];
    } else {
        rects[0] = &g_billboardGlyphs[BILLBOARD_GLYPH_MINUS];
    }
    rects[1] = &g_billboardGlyphs[value / 100];
    {
        s32 rem = value % 100;

        rects[2] = &g_billboardGlyphs[rem / 10];
        rects[3] = &g_billboardGlyphs[rem % 10];
    }
    if (small) {
        GXSetArray(GX_VA_POS, g_billboardThreeDigitPositionsSmall, sizeof(Vec));
    } else {
        GXSetArray(GX_VA_POS, g_billboardThreeDigitPositions, sizeof(Vec));
    }
    GXBegin(GX_QUADS, GX_VTXFMT0, 16);
    for (i = 0; i < 4; i++) {
        GlyphUVRect *rect = rects[i];
        u8 *quad = g_billboardQuadVertices[i];
    
        GXPosition1x8(quad[0]);
        GXTexCoord2s16(rect->u0, rect->v0);
        GXPosition1x8(quad[1]);
        GXTexCoord2s16(rect->u1, rect->v0);
        GXPosition1x8(quad[2]);
        GXTexCoord2s16(rect->u1, rect->v1);
        GXPosition1x8(quad[3]);
        GXTexCoord2s16(rect->u0, rect->v1);
    }
    GXEnd();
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
            GlyphUVRect *rect = rects[i];
            u8 *quad = g_billboardQuadVertices[i * 2];
        
            GXPosition1x8(quad[0]);
            GXTexCoord2s16(rect->u0, rect->v0);
            GXPosition1x8(quad[1]);
            GXTexCoord2s16(rect->u1, rect->v0);
            GXPosition1x8(quad[2]);
            GXTexCoord2s16(rect->u1, rect->v1);
            GXPosition1x8(quad[3]);
            GXTexCoord2s16(rect->u0, rect->v1);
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
            GlyphUVRect *rect = rects[i];
            u8 *quad = g_billboardQuadVertices[i];
        
            GXPosition1x8(quad[0]);
            GXTexCoord2s16(rect->u0, rect->v0);
            GXPosition1x8(quad[1]);
            GXTexCoord2s16(rect->u1, rect->v0);
            GXPosition1x8(quad[2]);
            GXTexCoord2s16(rect->u1, rect->v1);
            GXPosition1x8(quad[3]);
            GXTexCoord2s16(rect->u0, rect->v1);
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
    absValue %= 100;
    rects[2] = &g_billboardGlyphs[absValue / 10];
    rects[3] = &g_billboardGlyphs[absValue % 10];
    GXSetArray(GX_VA_POS, g_billboardThreeDigitPositions, sizeof(Vec));
    GXBegin(GX_QUADS, GX_VTXFMT0, 16);
    for (i = 0; i < 4; i++) {
        GlyphUVRect *rect = rects[i];
        u8 *quad = g_billboardQuadVertices[i];
    
        GXPosition1x8(quad[0]);
        GXTexCoord2s16(rect->u0, rect->v0);
        GXPosition1x8(quad[1]);
        GXTexCoord2s16(rect->u1, rect->v0);
        GXPosition1x8(quad[2]);
        GXTexCoord2s16(rect->u1, rect->v1);
        GXPosition1x8(quad[3]);
        GXTexCoord2s16(rect->u0, rect->v1);
    }
    GXEnd();
}

/**
 * @note Address: 0x800619FC
 * @note Size: 0x3B0
 *
 * Draw callback of a billboard number node's queued primitive (queued by
 * DrawBillboardNode): sets the channel matrix to face the camera (or, with
 * BILLBOARD_NUMBER_WORLD_ORIENTED, to the node's own transform), then draws
 * the number by its mode. With no mode bit it is DrawBillboardNumber. With
 * BILLBOARD_NUMBER_FADED it is the value faded by `*number->alpha`, drawn at
 * the node (after a second camera-facing matrix when WORLD_ORIENTED is also
 * set). With BILLBOARD_NUMBER_SMALL_ABOVE it is the value in the small rows,
 * fully opaque, a quarter of the node's height above it. Afterwards the
 * node's own matrix is put back if it was WORLD_ORIENTED, and unless
 * `number->hidden` is set the node's shape primitive is drawn with culling
 * set to the back faces.
 */
void DrawBillboardNodePrimitive(Actor *node, void *item) {
    AlignedMtx44 mtx3;
    AlignedMtx44 worldMtx;
    AlignedMtx44 camMtx;
    AlignedMtx44 mtx;
    BillboardMtx mtx2;
    BillboardNumber *number = (BillboardNumber *) node->extraData;
    s32 mode;

    GetChannelMtx(1, camMtx.m);
    if (number->flags >> 1 & 4) {
        BuildNodeLocalToWorldMtx(worldMtx.m, node);
        mtx = worldMtx;
    } else {
        mtx = camMtx;
        mtx.m[3][2] = mtx.m[3][1] = mtx.m[3][0] = kExtraDataField0x2CZero;
        TransposeMtx44InPlace(mtx.m);
        if (node->flags & ACTOR_FLAG_SCALED) {
            ScaleMtx44Rows3(mtx.m, &node->scale);
        }
        mtx.m[3][0] = node->pos.x;
        mtx.m[3][1] = node->pos.y;
        mtx.m[3][2] = node->pos.z;
    }
    SetChannelMtxMirrored(0, mtx.m, node->flags & ACTOR_FLAG_SCALED);

    mode = number->flags >> 1 & 0x7F;
    if (mode == 0) {
        DrawBillboardNumber(number);
    } else if (mode & 2) {
        if (mode & 4) {
            mtx2 = *(BillboardMtx *) &camMtx;
            mtx2.m[3][2] = mtx2.m[3][1] = mtx2.m[3][0] = kExtraDataField0x2CZero;
            TransposeMtx44InPlace(mtx2.m);
            if (node->flags & ACTOR_FLAG_SCALED) {
                ScaleMtx44Rows3(mtx2.m, &node->scale);
            }
            mtx2.m[3][0] = node->pos.x;
            mtx2.m[3][1] = node->pos.y;
            mtx2.m[3][2] = node->pos.z;
            SetChannelMtxMirrored(0, mtx2.m, node->flags & ACTOR_FLAG_SCALED);
        }
        DrawBillboardNumberFaded(number->value, FALSE, *number->alpha);
    } else if (mode & 1) {
        mtx3 = camMtx;
        mtx3.m[3][2] = mtx3.m[3][1] = mtx3.m[3][0] = kExtraDataField0x2CZero;
        TransposeMtx44InPlace(mtx3.m);
        if (node->flags & ACTOR_FLAG_SCALED) {
            ScaleMtx44Rows3(mtx3.m, &node->scale);
        }
        mtx3.m[3][0] = node->pos.x;
        mtx3.m[3][1] = lbl_8029DC44 * node->scale.y + node->pos.y;
        mtx3.m[3][2] = node->pos.z;
        SetChannelMtxMirrored(0, mtx3.m, node->flags & ACTOR_FLAG_SCALED);
        DrawBillboardNumberFaded(number->value, TRUE, lbl_8029DC38);
    }

    if (number->flags >> 1 & 4) {
        BuildNodeLocalToWorldMtx(worldMtx.m, node);
        mtx = worldMtx;
    }
    SetChannelMtxMirrored(0, mtx.m, node->flags & ACTOR_FLAG_SCALED);
    if (number->hidden == 0) {
        SetRenderOption(RENDER_OPTION_CULL_MODE, 2);
        DrawShapePrimitiveSeparateUvs(node, item);
    }
}
