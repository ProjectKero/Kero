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
#include "game/Actor.h"
#include "game/PsVec.h"
#include "game/RotatingTexMtx.h"
#include "game/Scene.h"
#include "game/ShapeRecord.h"
#include "game/ShapeStreamFns.h"
#include <dolphin/mtx.h>
#include "game/BuildRotationMatrices.h"
#include "game/DolphinRuntimeState.h"
#include "game/DrawShapePrimitive.h"
#include "game/GetTextureCacheSlot.h"
#include "game/MtxRowConcat.h"
#include "game/sweep_data/DrawBillboardShape.h"
#include "game/BuildAabbCorners.h"
#include "game/DepthSortedDrawList.h"
#include "game/DrawBillboardNode.h"
#include "game/TransformPoint.h"
#include "game/ClassifyAabbCorners.h"
#include "game/ApplySharedTexMtxTexGen.h"


#include "game/HitComboTarget.h"
#include "game/StartActorEvent.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/Mtx44Identity.h"
#include "game/SinCosPoly.h"
#include "game/UpdateRotatingTexMatrix.h"
#include "game/ActorCode1FExtraData.h"
#include "game/MTRandomFloat.h"
#include "game/FloatSplitUtil.h"
#include "perlin/noise.h"
#include "game/TickActorCode1F.h"
#include "game/CheckAndSetActorExtraDataFields0x1C0x1E0x1F.h"
#include "game/InitActorExtraDataForCode1F.h"
#include "game/MTRandom.h"

f32 g_texMtxRotateTime;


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



/* The level's number textures: the glyph sheet for positive numbers and
 * the one for negative numbers. */
#define LEVEL_NUMBER_TEXTURE(index) (g_levelData->textures[3 + (index)])

/* Binds `texture` and sets up blended, unlit drawing of position-indexed,
 * directly textured glyph quads. */
/* A plain (not 16-byte aligned) matrix, copied word by word. */
typedef struct BillboardMtx {
    Mtx44 m;
} BillboardMtx;







/* The byte at +0x1f: bit 0 is one flag, the upper seven bits another set. */
typedef struct Fn62350Flags {
    u8 upper : 7;
    u8 first : 1;
} Fn62350Flags;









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
    if (alpha > 1.0f) {
        alpha = 1.0f;
    } else if (alpha < 0.0f) {
        alpha = 0.0f;
    }
    SetRenderOption(RENDER_OPTION_TEV_COLOR0_ALIAS, (u8) (s32) (255.0f * alpha));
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
 * @note Match: 99.88% (fuzzy)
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
        mtx.m[3][2] = mtx.m[3][1] = mtx.m[3][0] = 0.0f;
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
            mtx2.m[3][2] = mtx2.m[3][1] = mtx2.m[3][0] = 0.0f;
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
        mtx3.m[3][2] = mtx3.m[3][1] = mtx3.m[3][0] = 0.0f;
        TransposeMtx44InPlace(mtx3.m);
        if (node->flags & ACTOR_FLAG_SCALED) {
            ScaleMtx44Rows3(mtx3.m, &node->scale);
        }
        mtx3.m[3][0] = node->pos.x;
        mtx3.m[3][1] = 0.25f * node->scale.y + node->pos.y;
        mtx3.m[3][2] = node->pos.z;
        SetChannelMtxMirrored(0, mtx3.m, node->flags & ACTOR_FLAG_SCALED);
        DrawBillboardNumberFaded(number->value, TRUE, 1.0f);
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

/* Retail recomputes the stream-table index at each use: this code was built
 * without CSE (as in DrawShapePrimitive). */
#pragma opt_common_subs off

/**
 * @note Address: 0x80061DAC
 * @note Size: 0x25C
 * @note Match: 99.04% (fuzzy)
 *
 * Draws the shape primitive `item` of `node` with separate texture
 * coordinate arrays and no vertex colors (the layout of DrawShapePrimitive's
 * SHAPE_PRIMITIVE_SEPARATE_UVS branch), textured through the rotating
 * texture matrix (channel 6). When the camera is within 100.0f of the
 * node, first draws the back faces (front-face culling), then draws the
 * front faces.
 *
 * NonMatching: register numbering only.
 */
void DrawShapePrimitiveSeparateUvs(Actor *node, void *item) {
    ShapePrimitive *prim = item;
    u8 *vertices;
    u8 *uv;
    u16 *stream;
    s32 uvSetCount;
    s32 i;
    s32 triangleCount;
    s32 quadCount;
    void *next;

    BindTextTexture(prim->textureId);
    SetChannelMtx(6, g_rotatingTexMtx);
    g_renderState.unk6EB |= 1;
    SetTexCoordGenValue(0, 0x1E);
    vertices = (u8 *) prim->vertices;
    uvSetCount = prim->uvSetCount;
    uv = vertices + prim->vertexCount * 0x14;
    ClearVtxDesc(GX_VTXFMT0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_INDEX16, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_NRM, GX_INDEX16, GX_NRM_XYZ, GX_S16, 0);
    GXSetArray(GX_VA_POS, vertices, 0x14);
    GXSetArray(GX_VA_NRM, vertices + 0xC, 0x14);
    stream = (u16 *) (uv + prim->uvCount * uvSetCount * 4);
    for (i = 0; i < uvSetCount; i++) {
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0 + i, GX_INDEX16, GX_TEX_ST, GX_S16, 10);
        GXSetArray(i + GX_VA_TEX0, uv, uvSetCount * 4);
        uv += 4;
    }
    triangleCount = stream[0];
    quadCount = stream[1];
    stream += 2;
    if (100.0f > SquareDistVec(&g_scene->activeView->camera.eye, &((Actor *) node)->pos)) {
        SetRenderOption(RENDER_OPTION_CULL_MODE, 1);
        FlushChannelState();
        next = stream;
        if (triangleCount > 0) {
            next = g_shapeTriangleStreamFns[18 + uvSetCount](GX_VTXFMT0, triangleCount, stream);
        }
        if (quadCount > 0) {
            g_shapeQuadStreamFns[18 + uvSetCount](GX_VTXFMT0, quadCount, next);
        }
        SetRenderOption(RENDER_OPTION_CULL_MODE, 2);
    }
    FlushChannelState();
    if (triangleCount > 0) {
        stream = g_shapeTriangleStreamFns[18 + uvSetCount](GX_VTXFMT0, triangleCount, stream);
    }
    if (quadCount > 0) {
        g_shapeQuadStreamFns[18 + uvSetCount](GX_VTXFMT0, quadCount, stream);
    }
}

/**
 * @note Address: 0x80062008
 * @note Size: 0x16C
 * @note Match: 100% (fuzzy)
 *
 * Draw callback of a node whose extra data is a small state block: loads the
 * node's model matrix (position, plus its scale when it has one) and, unless
 * the block's mode byte (+0x1E) is 1, draws it through DrawShapePrimitiveSeparateUvs. When
 * node flag 0x80000 is set, render slot 47 exists and bit 0 of the block's
 * flags word (+0x14) is set, also draws that slot's shape once more turned
 * by the block's roll (+0x48) about Z. Real struct names are unconfirmed -
 * kept as raw offsets.
 */
void DrawBillboardShape(Actor *node, void *item) {
    u8 *extra = (u8 *) ((Actor *) node)->extraData;
    AlignedMtx44 mtx;
    AlignedMtx44 roll;
    ShapeRecord *shape;
    Actor *slot;

    GetChannelMtx(1, mtx.m);
    mtx.m[3][0] = 0.0f;
    mtx.m[3][1] = 0.0f;
    mtx.m[3][2] = 0.0f;
    TransposeMtx44InPlace(mtx.m);
    if (node->flags & ACTOR_FLAG_SCALED) {
        ScaleMtx44Rows3(mtx.m, &node->scale);
    }
    mtx.m[3][0] = node->pos.x;
    mtx.m[3][1] = node->pos.y;
    mtx.m[3][2] = node->pos.z;
    SetChannelMtxMirrored(0, mtx.m, node->flags & ACTOR_FLAG_SCALED);
    if (extra[0x1E] != 1) {
        DrawShapePrimitiveSeparateUvs(node, item);
        if (node->flags & 0x80000) {
            slot = g_actorTable[47];
            if (slot != NULL && (*(u32 *) (extra + 0x14) & 1)) {
                shape = g_scene->shapeTable->entries[slot->shapeIndex].shape;
                GetTextureCacheSlot(g_renderState.texBindingCache, shape->firstPrimitive.textureId);
                RotZToMtx44(roll.m, *(f32 *) (extra + 0x48));
                ConcatMtx44(roll.m, roll.m, mtx.m);
                SetChannelMtxMirrored(0, roll.m, node->flags & ACTOR_FLAG_SCALED);
                DrawShapePrimitive(slot, &shape->firstPrimitive);
            }
        }
    }
}

/**
 * @note Address: 0x80062174
 * @note Size: 0x18C
 * @note Match: 100.00% (fuzzy)
 *
 * Unless level flag 0x800 is set, and only when `node`'s box is at least
 * partly in view: queues the first primitive of `node`'s shape for depth
 * sorting by the view depth of its box centre, then loads a model matrix
 * that keeps the view's rotation undone (so the node faces the camera),
 * scaled by the node's scale and placed at its position, and draws the
 * node's extra data through DrawBillboardNumber.
 */
void DrawBillboardNode(SceneView *view, Actor *node, ShapeTable *table) {
    ShapePrimitive *prim = &table->entries[node->shapeIndex].shape->firstPrimitive;
    Vec center;
    AlignedMtx44 mtx;
    Vec corners[8];

    if (g_levelData->flags & 0x800) {
        return;
    }
    BuildNodeLocalToWorldMtx(view->modelMtx.m, node);
    ConcatMtx44(view->modelViewMtx.m, view->modelMtx.m, view->viewMtx);
    BuildAabbCorners(corners, &node->extentMin.x, &node->extentMax.x, view->modelMtx.m);
    switch (ClassifyAabbCorners(corners, 6, view->planes)) {
    case 0:
    case 1:
        MidpointVec(&center, &prim->min, &prim->max);
        TransformPoint(&center, &center, view->modelViewMtx.m);
        AddDepthSortedDrawNoVertices(view->drawStream, center.z, node, prim);
        GetChannelMtx(1, mtx.m);
        mtx.m[3][0] = 0.0f;
        mtx.m[3][1] = 0.0f;
        mtx.m[3][2] = 0.0f;
        TransposeMtx44InPlace(mtx.m);
        if (node->flags & ACTOR_FLAG_SCALED) {
            ScaleMtx44Rows3(mtx.m, &node->scale);
        }
        mtx.m[3][0] = node->pos.x;
        mtx.m[3][1] = node->pos.y;
        mtx.m[3][2] = node->pos.z;
        SetChannelMtxMirrored(0, mtx.m, node->flags & ACTOR_FLAG_SCALED);
        DrawBillboardNumber(((Actor *) node)->extraData);
        SetRenderOption(RENDER_OPTION_0x8F, 0);
        break;
    }
}

/**
 * @note Address: 0x80062300
 * @note Size: 0x50
 * @note Match: 100.00% (fuzzy)
 *
 * Calls SetChannelMtx(6, g_rotatingTexMtx) (whatever that shared matrix
 * currently holds), marks bit 0 of the shared render-state global's
 * own `unk6EB` per-slot pending-copy bitmask (include/game/
 * RenderPipelineState.h's own documented field), and calls
 * SetTexCoordGenValue(0, 0x1e). Always returns 1. Was previously
 * unclaimed; no real caller found via static analysis. New dedicated
 * file - NOT address-contiguous with game/UpdateRotatingTexMatrix.c despite being
 * nearby: a real, still-unclaimed function (HitComboTarget, size 0x110)
 * occupies the gap between them.
 */
BOOL ApplySharedTexMtxTexGen(Actor *node, void *item) {
    SetChannelMtx(6, g_rotatingTexMtx);

    g_renderState.unk6EB |= 1;

    SetTexCoordGenValue(0, 0x1e);

    return 1;
}

/**
 * @note Address: 0x80062350
 * @note Size: 0x110
 * @note Match: 100% (fuzzy)
 *
 * If `a`'s own extraData substruct's own +0x1E byte is already set, does
 * nothing (it runs once). Otherwise: if its own +0x1F bit 0 is set, advances the shared
 * `g_levelData+0x77B` counter by `(counter+1) * stride - 1` (stride
 * being the substruct's own +0x1C halfword), clamped to at most 3, and
 * a leftover value of 0 is later forwarded to StartActorEvent. If bit 0 is
 * NOT set, and the counter is nonzero, rewrites the substruct's own
 * +0x1C stride in place as `stride * (counter+1)`; either way, the
 * (possibly updated) +0x1C halfword becomes the leftover value later
 * forwarded to StartActorEvent. Then: clears bit 0x4 of `a`'s own flags,
 * and if bit 0x800000 is set, dispatches via
 * StartActorEvent(g_scene->eventRecords, a->unk18, a, leftoverValue)
 * (same call shape as game/FinishHitReaction.c's own dispatch, but with
 * a computed 4th arg instead of a literal). Sets bit 0x40 on the
 * substruct's own +0x1F byte, plays sound 0x168 at `a`'s own +0x38
 * position (via PlaySfxAtPositionB), marks the substruct's own +0x1E
 * byte as 1, and resets its own +0x2C float to 0. Was previously
 * unclaimed, address-contiguous right after this file's own
 * ApplySharedTexMtxTexGen; no real caller found via static analysis. Real
 * struct/field names past the confirmed Actor/Scene fields
 * unconfirmed - kept as raw offsets.
 */
s32 HitComboTarget(Actor *target, Actor *mover, Vec *moverPos) {
    u8 *sub = (u8 *) target->extraData;
    Actor *actor = target;

    if (sub[0x1e] == 0) {
        s32 leftover;

        if (sub[0x1f] & 1) {
            s16 stride = *(s16 *) (sub + 0x1c);
            u8 counter = g_levelData->field77B;

            counter = (u8) ((counter + 1) * stride - 1);
            g_levelData->field77B = counter;

            if (g_levelData->field77B >= 4) {
                g_levelData->field77B = 3;
            }

            leftover = 0;
        } else {
            u8 counter = g_levelData->field77B;

            if (counter != 0) {
                s16 stride = *(s16 *) (sub + 0x1c);
                *(s16 *) (sub + 0x1c) = (s16) (stride * (counter + 1));
            }

            leftover = *(s16 *) (sub + 0x1c);
        }

        actor->flags &= ~ACTOR_FLAG_SOLID;

        if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
            StartActorEvent(g_scene->eventRecords, actor->unk18, actor, leftover);
        }

        ((Fn62350Flags *) (sub + 0x1f))->upper |= 0x20;

        PlaySfxAtPositionB(0x168, &actor->pos, 50.0f);

        sub[0x1e] = 1;
        *(f32 *) (sub + 0x2c) = 0.0f;
    }

    return 0;
}

/**
 * @note Address: 0x80062460
 * @note Size: 0x80
 * @note Match: 100% (fuzzy)
 *
 * Called once per frame from UpdateLevelState: rebuilds g_rotatingTexMtx as a
 * Z rotation by 0.2 * g_scene->elapsedTime.
 */
void UpdateRotatingTexMatrix(void) {
    f32 sinV;
    f32 cosV;

    Mtx44Identity(g_rotatingTexMtx);
    SinCosPoly(&sinV, &cosV, 0.2f * g_scene->elapsedTime);

    g_rotatingTexMtx[0][0] = cosV;
    g_rotatingTexMtx[0][1] = sinV;
    g_rotatingTexMtx[1][0] = -sinV;
    g_rotatingTexMtx[1][1] = cosV;
    g_rotatingTexMtx[2][1] = (g_rotatingTexMtx[2][0] = 0.5f);

    g_texMtxRotateTime = g_scene->elapsedTime;
}

/**
 * @note Address: 0x800624E0
 * @note Size: 0x2BC
 * @note Match: 99.43% (fuzzy)
 *
 * The tick of a code 0x1F billboard. State 0 jitters it: unless mode bit 8 is
 * set the position, and always the scale, follow noise2 of the start values
 * and the running time. While the actor has flag 0x80000 a flicker runs, and
 * in each even half of it a new random angle is picked. A code 0x42 actor
 * also fires its event (-1) once the level player, in state 0x13, comes
 * within its radius, but only if the player is hurt (bit 1 of its record) or
 * the level asks for sub-state 0xD. State 1 counts `timer` to 1 and then
 * leaves the actor flagged 0x20000040 in state 2.
 *
 * NonMatching: float register numbering in the radius test.
 */
void TickActorCode1F(Scene *scene, Actor *actor) {
    Actor *player;
    ActorCode1FExtraData *extra = (ActorCode1FExtraData *) actor->extraData;

    player = g_levelData->player;
    switch (extra->state) {
    case 0:
        if (!(extra->mode & 8)) {
            actor->pos.x = 0.1f * noise2(extra->base.x, scene->elapsedTime) + extra->base.x;
            actor->pos.y = 0.1f * noise2(extra->base.y, scene->elapsedTime) + extra->base.y;
            actor->pos.z = 0.1f * noise2(extra->base.z, scene->elapsedTime) + extra->base.z;
        }
        actor->scale.x = 0.1f * noise2(extra->base.x, 2.0f * scene->elapsedTime) + extra->scaleBase.x;
        actor->scale.y = 0.1f * noise2(extra->base.y, 2.0f * scene->elapsedTime) + extra->scaleBase.y;
        actor->scale.z = 0.1f * noise2(extra->base.z, 2.0f * scene->elapsedTime) + extra->scaleBase.z;
        if (actor->flags & 0x80000) {
            s32 half;

            extra->flickerTime += scene->frameDt;
            SplitFloatToInt(&half, 2.5f * extra->flickerTime);
            if (!(half & 1)) {
                if (!(extra->bits & 1)) {
                    extra->flickerAngle = 3.1415927f * MTRandomFloat();
                }
                extra->bits |= 1;
            } else {
                extra->bits &= ~1;
            }
        } else {
            extra->bits &= ~1;
            extra->flickerTime = 0.0f;
        }
        if (actor->subtype == 0x42 && player != NULL && ((RenderSlotExtraData *) player->extraData)->pose == 0x13) {
            LevelData *level = g_levelData;
            s32 event;

            if (!(level->playerStates[level->activePlayer].preset.unk26 & 1)) {
                if (level->flags & 0x08000000) {
                    event = -1;
                } else {
                    event = level->pendingEvent;
                }
                if (event != 0xD) {
                    break;
                }
            }
            {
                f32 dx = actor->pos.x - player->pos.x;
                f32 radius = actor->vecB.z * actor->scale.z;
                f32 dz = actor->pos.z - player->pos.z;

                if (dz * dz + dx * dx < radius * radius && (actor->flags & ACTOR_FLAG_HAS_EVENT)) {
                    StartActorEvent(g_scene->eventRecords, actor->eventIndex, actor, -1);
                }
            }
        }
        break;
    case 1:
        extra->timer += scene->frameDt;
        if (extra->timer > 1.0f) {
            extra->state = 2;
            actor->flags |= (ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
        }
        break;
    }
}

/**
 * @note Address: 0x8006279C
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Returns whether the actor's own extra-data buffer +0x1E byte counter
 * (the same field game/ActorCounterByte0x1E_1.c/_2.c decrement/increment,
 * game/ResetActorCounterByte0x1E_1.c/_2.c reset to 1) is currently 0.
 */
BOOL IsActorCounterByte0x1EZero(Actor *actor) {
    void *extraData = actor->extraData;
    return *(u8 *) ((u8 *) extraData + 0x1E) == 0;
}

/**
 * @note Address: 0x800627B0
 * @note Size: 0xC
 * @note Match: 100% (fuzzy)
 *
 * Stores a s16 into the actor's own extra-data buffer at +0x1C. Reached
 * only through g_actorEventOpcodeTable via
 * game/ActorEventHandlerCluster_8002DC24.c's OpSetActorExtraDataShortField0x1C.
 */
void SetActorExtraDataShortField0x1C(Actor *actor, s32 value) {
    void *extraData = actor->extraData;
    *(s16 *) ((u8 *) extraData + 0x1C) = value;
}

/**
 * @note Address: 0x800627BC
 * @note Size: 0x48
 * @note Match: 100% (fuzzy)
 *
 * Reached through game/ActorEventHandlerCluster_8002DC24.c's OpResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete. If a
 * 2-bit sub-field of the actor's own extra-data +0x1F byte (the same
 * byte game/ActorEventHandlerCluster_8002DC24.c's own OpForwardSetExtraDataFlagBits0x1F
 * documents as a `field:7,bit0:1` bitfield - `(byte>>1)&0x30` reads 2
 * bits inside that 7-bit `field`) is not already fully set (!= 0x30):
 * resets the extra-data +0x1E byte counter to 0, sets its own +0x2C
 * float to a shared default constant, and updates the actor's own
 * flags word with the exact same clear-mask (0xDFFFFFBF, clearing bits
 * 0x20000000/0x40) game/SpawnGlowRingNode.c is confirmed to use, then sets
 * bit 4.
 */
void ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(Actor *actor) {
    void *extraData = actor->extraData;

    if (((*(u8 *) ((u8 *) extraData + 0x1F) >> 1) & 0x30) != 0x30) {
        *(s8 *) ((u8 *) extraData + 0x1E) = 0;
        *(f32 *) ((u8 *) extraData + 0x2C) = 0.0f;
        actor->flags &= ~(ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
        actor->flags |= ACTOR_FLAG_SOLID;
    }
}

/**
 * @note Address: 0x80062804
 * @note Size: 0xA8
 * @note Match: 100% (fuzzy)
 *
 * Fills the extra data InitCtxSubtypeAndAllocExtraData has just allocated
 * for codes 0x1F and 0x42: a random phase (0 to 70 in tens) at +0x1C, the
 * node's position at +0x20 and scale at +0x30 to remember, +0x1E cleared;
 * then gives the node draw kind 9, flags 0x10200020 and the callback
 * ApplySharedTexMtxTexGen.
 */
void InitActorExtraDataForCode1F(Actor *node) {
    u8 *extra = (u8 *) node->extraData;

    *(s16 *) (extra + 0x1C) = (MTRandomSmall() & 7) * 10;
    *(Vec *) (extra + 0x20) = node->pos;
    *(Vec *) (extra + 0x30) = node->scale;
    extra[0x1E] = 0;
    node->drawKind = 9;
    node->flags |= 0x10200020;
    ((Actor *) node)->callback = ApplySharedTexMtxTexGen;
}
