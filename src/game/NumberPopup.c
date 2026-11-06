#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <stddef.h>

#include "game/AlignedMtx44.h"
#include "game/AlignedVec4.h"
#include "game/ActorTreeOps.h"
#include "game/ModelNodeDraw.h"
#include "game/Actor.h"
#include "game/RenderPipeline.h"
#include "game/Quads.h"
#include "game/FadeSequenceExtraData.h"
#include "game/GameState.h"
#include "game/Mtx44.h"
#include "game/NumberPopup.h"
#include "game/PsVec.h"
#include "game/ActorPool.h"
#include "game/RenderPipelineState.h"
#include "game/Scene.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/TevSlotOption.h"
#include "dolphin/gx/GXEnum.h"
#include "dolphin/gx/GXGeometry.h"
#include "dolphin/gx/GXVert.h"
#include "game/BindLevelTexture.h"
#include "game/AlphaBlend.h"
#include "game/DepthSortedDrawList.h"
#include "dolphin/mtx.h"

/* A digit glyph's width and half height, in world units. */
f32 g_numberPopupGlyphWidth[2] = {0.44f, 0.5f};
f32 g_numberPopupGlyphHalfHeight[2] = {0.25f, 0.25f};

/* The glyph atlas the popup's digits, plus and minus come from: twelve
 * 64x72 cells of a 4-column texture. */
TexturedRect g_numberPopupGlyphs[0xC] = {
    { 0, 0, 64, 72, 4096, 10532, 8192, 15798 },
    { 0, 0, 64, 72, 0, 0, 4096, 5266 },
    { 0, 0, 64, 72, 4096, 0, 8192, 5266 },
    { 0, 0, 64, 72, 8192, 0, 12288, 5266 },
    { 0, 0, 64, 72, 12288, 0, 16384, 5266 },
    { 0, 0, 64, 72, 0, 5266, 4096, 10532 },
    { 0, 0, 64, 72, 4096, 5266, 8192, 10532 },
    { 0, 0, 64, 72, 8192, 5266, 12288, 10532 },
    { 0, 0, 64, 72, 12288, 5266, 16384, 10532 },
    { 0, 0, 64, 72, 0, 10532, 4096, 15798 },
    { 0, 0, 64, 72, 12288, 10532, 16384, 15798 },
    { 0, 0, 64, 72, 8192, 10532, 12288, 15798 },
};

/* Places glyph `glyph` in `column` of the popup at `cursor` (the left edge
 * of its quad), colours it opaque white and grows the popup's bounds to
 * take it in. */
static inline f32 PlaceNumberPopupGlyph(Actor *actor, FadeSequenceExtraData *popup, FadeSequenceEntry *entry, s32 sizeKind, s32 column, s32 glyph, f32 cursor) {
    f32 width;
    f32 halfHeight;

    entry->column = column;
    entry->color[0] = entry->color[1] = entry->color[2] = entry->fade = 1.0f;
    width = g_numberPopupGlyphWidth[sizeKind];
    halfHeight = g_numberPopupGlyphHalfHeight[sizeKind];
    entry->glyph = glyph;
    entry->x0 = cursor;
    entry->x1 = cursor + width;
    entry->y0 = -halfHeight;
    entry->y1 = halfHeight;
    if (actor->extentMin.x > entry->x0) {
        actor->extentMin.x = entry->x0;
    }
    if (actor->extentMax.x < entry->x1) {
        actor->extentMax.x = entry->x1;
    }
    if (actor->extentMin.y > entry->y0) {
        actor->extentMin.y = entry->y0;
    }
    if (actor->extentMax.y < entry->y1) {
        actor->extentMax.y = entry->y1;
    }
    popup->count += 1;
    return cursor - width;
}

/* Scales the popup uniformly by `scale`. */
static inline void SetPopupScale(Actor *ctx, f32 scale) {
    ctx->scale.z = scale;
    ctx->scale.y = scale;
    ctx->scale.x = scale;
}

/**
 * @note Address: 0x80052ED0
 * @note Size: 0x44
 * @note Match: 100%
 *
 * Writes the actor's FadeSequenceExtraData kind (`kind`), state (0), timer
 * (`timer`) and the never-read `unused`. When kind == 1, additionally zeroes the actor's
 * scale and the extra data's phase and sets bit 0x10000000 in its flags. Sole caller:
 * OpSetNumberPopupMode.
 */
void SetNumberPopupMode(Actor *ctx, s32 kind, f32 timer, f32 unused) {
    FadeSequenceExtraData *extraData = ctx->extraData;

    extraData->kind = kind;
    extraData->timer = timer;
    extraData->unused = unused;
    extraData->state = FADE_SEQUENCE_STATE_GROW;

    if (kind == 1) {
        SetPopupScale(ctx, 0.0f);
        extraData->phase = 0.0f;
        ctx->flags |= ACTOR_FLAG_SCALED;
    }
}

/**
 * @note Address: 0x800529E4
 * @note Size: 0x4EC
 * @note Match: 100%
 *
 * Spawns a number popup (an actor of type 10 whose extra data holds one
 * quad per glyph): `value` as decimal digits, at least `minDigits` of them
 * (0 for as many as it needs, 1 at least), led by a minus when `signFlags`
 * has bit 0 (a negative value flips that bit) or a plus when it has bit 1.
 * The glyphs run right to left from the number's centre, the first drawn
 * being the lowest digit; `sizeKind` picks the glyph size (0 or 1).
 */
Actor *SpawnNumberPopup(s32 mode, s32 signFlags, s32 sizeKind, s32 minDigits, s32 value, Actor *owner) {
    f32 glyphWidth = g_numberPopupGlyphWidth[sizeKind];
    Actor *actor;
    FadeSequenceExtraData *popup;
    FadeSequenceEntry *entry;
    s32 digits;
    s32 total;
    f32 cursor;
    s32 glyphBase;
    s32 rest;

    actor = AllocActor(ACTOR_TYPE_CALLBACK_DRAW, owner, -1);
    actor->flags &= ~(ACTOR_FLAG_HIDDEN_TREE | ACTOR_FLAG_DISABLED);
    actor->extentMin.x = actor->extentMax.x = 0.0f;
    actor->extentMin.y = actor->extentMax.y = 0.0f;
    actor->extentMin.z = actor->extentMax.z = 0.0f;
    actor->pos.x = 0.0f;
    actor->pos.y = 0.0f;
    actor->pos.z = 0.0f;
    actor->rot[2].z = 1.0f;
    actor->rot[1].y = 1.0f;
    actor->rot[0].x = 1.0f;
    actor->rot[0].z = 0.0f;
    actor->rot[0].y = 0.0f;
    actor->rot[1].x = 0.0f;
    actor->rot[1].z = 0.0f;
    actor->rot[2].y = 0.0f;
    actor->rot[2].x = 0.0f;
    SetPopupScale(actor, 1.0f);
    actor->flags &= ~(ACTOR_FLAG_HIDDEN_TREE | ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
    actor->flags |= (ACTOR_FLAG_ROTATED | ACTOR_FLAG_DYNAMIC);

    popup = AllocExtraBuffer(actor, 0x284, 0);
    popup->kind = mode;
    popup->sizeKind = sizeKind;
    entry = popup->entries;
    popup->count = 0;
    popup->timer = 0.0f;
    popup->unused = 0.0f;
    popup->state = FADE_SEQUENCE_STATE_GROW;

    if (value < 0) {
        signFlags ^= NUMBER_POPUP_SIGN_MINUS;
        value = -value;
    }
    digits = minDigits;
    if (minDigits == 0) {
        rest = value;
        digits = 0;
        while (rest != 0) {
            digits++;
            rest /= 10;
        }
        if (digits == 0) {
            digits++;
        }
    }
    total = digits;
    if (signFlags & (NUMBER_POPUP_SIGN_PLUS | NUMBER_POPUP_SIGN_MINUS)) {
        total++;
    }
    cursor = 0.5f * (total - 2) * glyphWidth;
    /* Negative and other numbers pick their digit glyphs separately; both
     * start at glyph 0. */
    glyphBase = (signFlags & NUMBER_POPUP_SIGN_MINUS) ? 0 : 0;
    {
        rest = value;
        while (rest != 0) {
            cursor = PlaceNumberPopupGlyph(actor, popup, entry++, sizeKind, --total, glyphBase + rest % 10, cursor);
            digits--;
            rest /= 10;
        }
    }
    if (value == 0) {
        cursor = PlaceNumberPopupGlyph(actor, popup, entry++, sizeKind, --total, glyphBase, cursor);
        digits--;
    }
    cursor -= digits;
    total -= digits;
    if (signFlags & NUMBER_POPUP_SIGN_MINUS) {
        PlaceNumberPopupGlyph(actor, popup, entry, sizeKind, --total, 11, cursor);
    } else if (signFlags & NUMBER_POPUP_SIGN_PLUS) {
        PlaceNumberPopupGlyph(actor, popup, entry, sizeKind, --total, 10, cursor);
    }
    popup->signFlags = signFlags;
    return actor;
}

/**
 * @note Address: 0x800527D4
 * @note Size: 0x210
 * @note Match: 100%
 *
 * Steps the sequence in `popup` (actor's extraData, kind 1) by `dt`. States 0
 * and 1 ease the actor's scale toward 1.2f (state 0) or
 * 0.8f (state 1) and swap to each other when the phase reaches
 * 0.3f; when the timer runs out they go to state 2 instead. State 2
 * counts the phase down, writing it into every entry's fade, and releases
 * the actor when it reaches 0.
 */
void TickNumberPopupPulse(Scene *scene, Actor *actor, FadeSequenceExtraData *popup, f32 dt) {
    s32 i;
    f32 scale;
    f32 current;
    f32 step;
    FadeSequenceEntry *entry;
    s32 n;

    popup->timer -= dt;
    switch (popup->state) {
    case FADE_SEQUENCE_STATE_GROW:
        popup->timer -= dt;
        if (popup->timer <= 0.0f) {
            popup->state = FADE_SEQUENCE_STATE_FADE;
            popup->phase = 1.0f;
            return;
        }
        current = actor->scale.x;
        step = 5.0f * (1.2f - current);
        scale = step * dt + current;
        SetPopupScale(actor, scale);
        popup->phase += dt;
        if (popup->phase >= 0.3f) {
            popup->state = FADE_SEQUENCE_STATE_SHRINK;
            popup->phase = 0.0f;
        }
        break;
    case FADE_SEQUENCE_STATE_SHRINK:
        popup->timer -= dt;
        if (popup->timer <= 0.0f) {
            popup->state = FADE_SEQUENCE_STATE_FADE;
            popup->phase = 1.0f;
            return;
        }
        current = actor->scale.x;
        step = 5.0f * (0.8f - current);
        scale = step * dt + current;
        SetPopupScale(actor, scale);
        popup->phase += dt;
        if (popup->phase >= 0.3f) {
            popup->state = FADE_SEQUENCE_STATE_GROW;
            popup->phase = 0.0f;
        }
        break;
    case FADE_SEQUENCE_STATE_FADE:
        popup->phase -= dt;
        if (popup->phase > 0.0f) {
            entry = popup->entries;
            n = popup->count;
            for (i = 0; i < n; i++, entry++) {
                entry->fade = popup->phase;
            }
        } else {
            ReleaseActor(g_scene->actorPool, actor);
        }
        break;
    }
}

/**
 * @note Address: 0x80052798
 * @note Size: 0x3C
 * @note Match: 100%
 *
 * The number popup's per-frame tick: when the popup's kind is 1, steps its
 * pulse (TickNumberPopupPulse) by the frame time. Always returns 0. Called
 * only through g_actorTypeCallbacks.
 */
s32 TickNumberPopup(Scene *scene, Actor *actor) {
    FadeSequenceExtraData *sub = actor->extraData;
    f32 delta = scene->frameDt;

    switch (sub->kind) {
    case 1:
        TickNumberPopupPulse(scene, actor, sub, delta);
        break;
    }

    return 0;
}

/**
 * @note Address: 0x80052168
 * @note Size: 0x630
 * @note Match: 100%
 *
 * The depth-sorted draw QueueCallbackNodeDraw queues for a number popup:
 * a quad per glyph, facing the camera at the parent node's position (scaled
 * by the popup's own scale when it has one), alpha blended and unlit, with
 * each glyph's colour and fade scaled to bytes and its texture coordinates
 * from the glyph atlas. The texture is one of the level data's text
 * textures, the plus/minus one's when `signFlags` has bit 0.
 */
void DrawNumberPopup(SceneView *view, Actor *node) {
    Actor *parent = *(Actor **) node;
    FadeSequenceExtraData *popup = node->extraData;
    AlignedMtx44 mtx;
    Vec in[12][4];
    Vec out[12][4];
    u8 colors[12][4];
    AlignedVec4 scaled;
    FadeSequenceEntry *entry;
    s32 i;
    s32 count;
    u32 fog;
    u8 *color;
    Vec *quadIn;
    Vec *quadOut;

    Mtx44Identity(mtx.m);
    SetChannelMtx(RS_MTX_MODEL, mtx.m);
    GetChannelMtx(1, mtx.m);
    mtx.m[3][2] = mtx.m[3][1] = mtx.m[3][0] = 0.0f;
    TransposeMtx44InPlace(mtx.m);
    if (node->flags & ACTOR_FLAG_SCALED) {
        ScaleMtx44ByAxisVec(mtx.m, &node->scale);
    }
    if (parent != NULL) {
        mtx.m[3][0] = parent->pos.x;
        mtx.m[3][1] = parent->pos.y;
        mtx.m[3][2] = parent->pos.z;
    }
    GetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, (s32 *) &fog);
    if (fog != 0) {
        SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, FALSE);
    }
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, FALSE);
    {
        s32 tex = (popup->signFlags & NUMBER_POPUP_SIGN_MINUS) + 3;
        BindLevelTexture(g_levelData, tex);
    }
    SetChannelParams(0, CHANNEL_FIELD_ENABLE | CHANNEL_FIELD_AMB_SRC | CHANNEL_FIELD_AMB_COLOR | CHANNEL_FIELD_MAT_SRC, 0, GX_SRC_REG, 0, GX_SRC_VTX);
    SetChannelParams(2, CHANNEL_FIELD_ENABLE | CHANNEL_FIELD_AMB_SRC | CHANNEL_FIELD_AMB_COLOR | CHANNEL_FIELD_MAT_SRC, 0, GX_SRC_REG, 0, GX_SRC_VTX);
    SetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 4);
    SetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 4);
    SetSlotOption(1, SLOT_OPTION_COLOR_PRESET, 1);
    SetSlotOption(1, SLOT_OPTION_ALPHA_PRESET, 1);
    EnableAlphaBlend();
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, TRUE);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_COMP0, GX_GREATER);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 0x40);
    SetRenderOption(RENDER_OPTION_Z_COMP_LOC, FALSE);
    DisableTexCoordGen(0, 0, 4, 0x3C);
    SetTevOrder(0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    SetTexCoordGenCount(1);
    ClearVtxDesc(GX_VTXFMT0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_F32, 0);
    FlushChannelState();
    count = popup->count;
    color = colors[0];
    quadIn = in[0];
    quadOut = out[0];
    GXBegin(GX_QUADS, GX_VTXFMT0, (count * 4));
    entry = popup->entries;
    for (i = 0; i < count; i++, entry++, quadIn += 4, quadOut += 4, color += 4) {
        TexturedRect *glyph = &g_numberPopupGlyphs[entry->glyph];

        ScaleVec4(scaled.v, entry->color, 255.0f);
        color[0] = scaled.v[0];
        color[1] = scaled.v[1];
        color[2] = scaled.v[2];
        color[3] = scaled.v[3];
        quadIn[0].x = entry->x0;
        quadIn[0].y = entry->y1;
        quadIn[0].z = 0.0f;
        quadIn[1].x = entry->x1;
        quadIn[1].y = entry->y1;
        quadIn[1].z = 0.0f;
        quadIn[2].x = entry->x1;
        quadIn[2].y = entry->y0;
        quadIn[2].z = 0.0f;
        quadIn[3].x = entry->x0;
        quadIn[3].y = entry->y0;
        quadIn[3].z = 0.0f;
        AddVec(&quadIn[0], &quadIn[0], &node->pos);
        AddVec(&quadIn[1], &quadIn[1], &node->pos);
        AddVec(&quadIn[2], &quadIn[2], &node->pos);
        AddVec(&quadIn[3], &quadIn[3], &node->pos);
        TransformPoints(mtx.m, quadOut, quadIn, 4);
        GXPosition3f32(quadOut[0].x, quadOut[0].y, quadOut[0].z);
        GXColor4u8(color[0], color[1], color[2], color[3]);
        GXTexCoord2f32(6.1035156e-05f * glyph->u0, 6.1035156e-05f * glyph->v0);
        GXPosition3f32(quadOut[1].x, quadOut[1].y, quadOut[1].z);
        GXColor4u8(color[0], color[1], color[2], color[3]);
        GXTexCoord2f32(6.1035156e-05f * glyph->u1, 6.1035156e-05f * glyph->v0);
        GXPosition3f32(quadOut[2].x, quadOut[2].y, quadOut[2].z);
        GXColor4u8(color[0], color[1], color[2], color[3]);
        GXTexCoord2f32(6.1035156e-05f * glyph->u1, 6.1035156e-05f * glyph->v1);
        GXPosition3f32(quadOut[3].x, quadOut[3].y, quadOut[3].z);
        GXColor4u8(color[0], color[1], color[2], color[3]);
        GXTexCoord2f32(6.1035156e-05f * glyph->u0, 6.1035156e-05f * glyph->v1);
    }
    GXEnd();
    SetDrawItemList(NULL);
    if (fog != 0) {
        SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, TRUE);
    }
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, FALSE);
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, TRUE);
}

/**
 * @note Address: 0x80051F3C
 * @note Size: 0x22C
 * @note Match: 100%
 *
 * For a callback-drawn node (type 10): if its box, placed at its
 * position (plus its parent's), is at least partly in view, queues
 * DrawNumberPopup as its depth-sorted draw at the view depth of its position.
 */
void QueueCallbackNodeDraw(SceneView *view, Actor *node) {
    Actor *parent = node->parent;
    Vec viewPos;
    Vec corners[8];
    s32 i;

    if (node->type != ACTOR_TYPE_CALLBACK_DRAW) {
        return;
    }
    corners[0].x = node->extentMin.x;
    corners[0].y = node->extentMax.y;
    corners[0].z = node->extentMax.z;
    corners[1].x = node->extentMax.x;
    corners[1].y = node->extentMax.y;
    corners[1].z = node->extentMax.z;
    corners[2].x = node->extentMax.x;
    corners[2].y = node->extentMax.y;
    corners[2].z = node->extentMin.z;
    corners[3].x = node->extentMin.x;
    corners[3].y = node->extentMax.y;
    corners[3].z = node->extentMin.z;
    corners[4].x = node->extentMin.x;
    corners[4].y = node->extentMin.y;
    corners[4].z = node->extentMax.z;
    corners[5].x = node->extentMax.x;
    corners[5].y = node->extentMin.y;
    corners[5].z = node->extentMax.z;
    corners[6].x = node->extentMax.x;
    corners[6].y = node->extentMin.y;
    corners[6].z = node->extentMin.z;
    corners[7].x = node->extentMin.x;
    corners[7].y = node->extentMin.y;
    corners[7].z = node->extentMin.z;
    for (i = 0; i < 8; i++) {
        AddVecInPlace(&corners[i], &node->pos);
    }
    if (parent != NULL) {
        for (i = 0; i < 8; i++) {
            AddVecInPlace(&corners[i], &parent->pos);
        }
    }
    if (ClassifyAabbCorners(corners, 6, view->planes) != -1) {
        TransformPoint(&viewPos, &node->pos, view->viewMtx);
        AddDepthSortedDrawNoVertices(view->drawStream, viewPos.z, node, DrawNumberPopup);
    }
}
