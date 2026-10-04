#include <dolphin/types.h>
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include "game/AlignedMtx44.h"
#include "game/AllocActor.h"
#include "game/AllocExtraBuffer.h"
#include "game/Actor.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawQuad.h"
#include "game/FadeSequenceExtraData.h"
#include "game/GameState.h"
#include "game/Message.h"
#include "game/MessageChannelParams.h"
#include "game/Mtx44Identity.h"
#include "game/NumberPopup.h"
#include "game/PsVec.h"
#include "game/PoolNodeList.h"
#include "game/RenderPipelineState.h"
#include "game/ScaleMtx44ByAxisVec.h"
#include "game/Scene.h"
#include "game/ScaleVec4.h"
#include "game/SetChannelMtx.h"
#include "game/SetSlotOption.h"
#include "game/SharedConstants.h"
#include "game/TevStageSetters.h"
#include "game/TransformPoints.h"
#include "game/TransposeMtx44InPlace.h"


/* The glyph atlas the popup's digits, plus and minus come from. */

/* Places glyph `glyph` in `column` of the popup at `cursor` (the left edge
 * of its quad), colours it opaque white and grows the popup's bounds to
 * take it in. */
/* TexturedRect[0xC]: RE-DERIVED after a fresh accessor search (the original
 * "no accessor found" verdict above this comment was wrong - a narrower
 * tools/elfutil.py find_address_taken_refs window missed it; a full-window
 * re-run finds a real hit at fn_80052168, disasm 0x80052408-0x80052428).
 * Two independent pieces of evidence:
 *   1. Byte pattern: every one of the 12 records reads as s16 octets
 *      {x0=0,y0=0,x1=64,y1=72, u0,v0,u1,v1} - x0/y0/x1/y1 are IDENTICAL
 *      across all 12 records (a fixed 64x72 cell) while u/v step through
 *      {0,4096,8192,12288,16384} x {0,5266,10532,15798} - textbook 4-column
 *      sprite-atlas UV grid, exactly the shape already established for
 *      every other TexturedRect table in this file.
 *   2. Disasm confirms it: fn_80052168 materializes this object's address
 *      into r29 (`lis r3,.. / addi r29,r3,..` at 0x800523EC/0x80052400),
 *      then indexes it with `r22 = r29 + (byte<<4)` (0x10-byte stride) at
 *      0x80052428, and reads `lha r0,8(r22)` / `lha r3,0xa(r22)` at
 *      0x8005259c - s16 loads at offsets 8/0xa, exactly TexturedRect's own
 *      u0/v0 field offsets. */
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

static inline f32 PlaceNumberPopupGlyph(Actor *actor, FadeSequenceExtraData *popup, FadeSequenceEntry *entry, s32 sizeKind, s32 column, s32 glyph, f32 cursor) {
    f32 width;
    f32 halfHeight;

    entry->column = column;
    entry->color[2] = 1.0f;
    entry->color[1] = 1.0f;
    entry->color[0] = 1.0f;
    entry->fade = 1.0f;
    entry->glyph = glyph;
    width = g_numberPopupGlyphWidth[sizeKind];
    halfHeight = g_numberPopupGlyphHalfHeight[sizeKind];
    entry->x0 = cursor;
    entry->x1 = cursor + width;
    entry->y0 = -halfHeight;
    entry->y1 = halfHeight;
    if (actor->vecA.x > entry->x0) {
        actor->vecA.x = entry->x0;
    }
    if (actor->vecB.x < entry->x1) {
        actor->vecB.x = entry->x1;
    }
    if (actor->vecA.y > entry->y0) {
        actor->vecA.y = entry->y0;
    }
    if (actor->vecB.y < entry->y1) {
        actor->vecB.y = entry->y1;
    }
    popup->count = popup->count + 1;
    return cursor - width;
}

/**
 * @note Address: 0x80052168
 * @note Size: 0x630
 * @note Match: 95.72% (fuzzy)
 *
 * The depth-sorted draw QueueCallbackNodeDraw queues for a number popup:
 * a quad per glyph, facing the camera at the parent node's position (scaled
 * by the popup's own scale when it has one), alpha blended and unlit, with
 * each glyph's colour and fade scaled to bytes and its texture coordinates
 * from the glyph atlas. The texture is one of the level data's text
 * textures, the plus/minus one's when `signFlags` has bit 0.
 *
 * NonMatching: register numbering and the order of the local arrays (see the diff against retail).
 */
void DrawNumberPopup(SceneView *view, Actor *node) {
    Actor *parent = *(Actor **) node;
    FadeSequenceExtraData *popup = node->extraData;
    AlignedMtx44 mtx;
    f32 in[12][12];
    f32 out[12][12];
    u8 colors[12][4];
    f32 scaled[4];
    s32 fog;
    s32 count;
    s32 i;
    FadeSequenceEntry *entry;

    Mtx44Identity(mtx.m);
    SetChannelMtx(0, mtx.m);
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
    GetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, &fog);
    if (fog != 0) {
        SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 0);
    }
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0);
    BindTextTexture(g_levelData->textures[(popup->signFlags & 1) + 3].boundIndex);
    SetChannelParams(0, 0xF, 0, 0, 0, 1);
    SetChannelParams(2, 0xF, 0, 0, 0, 1);
    SetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 4);
    SetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 4);
    SetSlotOption(1, SLOT_OPTION_COLOR_PRESET, 1);
    SetSlotOption(1, SLOT_OPTION_ALPHA_PRESET, 1);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_COMP0, 4);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 0x40);
    SetRenderOption(RENDER_OPTION_Z_COMP_LOC, 0);
    DisableTexCoordGen(0, 0, 4, 0x3C);
    SetTevOrder(0, 0, 0, 4);
    SetTexCoordGenCount(1);
    ClearVtxDesc(GX_VTXFMT0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_F32, 0);
    FlushChannelState();
    count = popup->count;
    GXBegin(GX_QUADS, GX_VTXFMT0, (count * 4) & 0xFFFC);
    entry = popup->entries;
    for (i = 0; i < count; i++, entry++) {
        TexturedRect *glyph = &g_numberPopupGlyphs[entry->glyph];
        f32 *quadIn = in[i];
        f32 *quadOut = out[i];
        u8 *color = colors[i];

        ScaleVec4(scaled, entry->color, 255.0f);
        quadIn[0] = entry->x0;
        quadIn[1] = entry->y1;
        quadIn[2] = 0.0f;
        quadIn[3] = entry->x1;
        quadIn[4] = entry->y1;
        quadIn[5] = 0.0f;
        quadIn[6] = entry->x1;
        quadIn[7] = entry->y0;
        quadIn[8] = 0.0f;
        quadIn[9] = entry->x0;
        quadIn[10] = entry->y0;
        quadIn[11] = 0.0f;
        AddVec((Vec *) &quadIn[0], (Vec *) &quadIn[0], &node->pos);
        AddVec((Vec *) &quadIn[3], (Vec *) &quadIn[3], &node->pos);
        AddVec((Vec *) &quadIn[6], (Vec *) &quadIn[6], &node->pos);
        AddVec((Vec *) &quadIn[9], (Vec *) &quadIn[9], &node->pos);
        color[0] = (s32) scaled[0];
        color[1] = (s32) scaled[1];
        color[2] = (s32) scaled[2];
        color[3] = (s32) scaled[3];
        TransformPoints(mtx.m, quadOut, quadIn, 4);
        GXPosition3f32(quadOut[0], quadOut[1], quadOut[2]);
        GXColor4u8(color[0], color[1], color[2], color[3]);
        GXTexCoord2f32(6.1035156e-05f * (f32) glyph->u0, 6.1035156e-05f * (f32) glyph->v0);
        GXPosition3f32(quadOut[3], quadOut[4], quadOut[5]);
        GXColor4u8(color[0], color[1], color[2], color[3]);
        GXTexCoord2f32(6.1035156e-05f * (f32) glyph->u1, 6.1035156e-05f * (f32) glyph->v0);
        GXPosition3f32(quadOut[6], quadOut[7], quadOut[8]);
        GXColor4u8(color[0], color[1], color[2], color[3]);
        GXTexCoord2f32(6.1035156e-05f * (f32) glyph->u1, 6.1035156e-05f * (f32) glyph->v1);
        GXPosition3f32(quadOut[9], quadOut[10], quadOut[11]);
        GXColor4u8(color[0], color[1], color[2], color[3]);
        GXTexCoord2f32(6.1035156e-05f * (f32) glyph->u0, 6.1035156e-05f * (f32) glyph->v1);
    }
    SetDrawItemList(NULL);
    if (fog != 0) {
        SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 1);
    }
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 0);
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 1);
}

/**
 * @note Address: 0x80052798
 * @note Size: 0x3C
 * @note Match: 100% (fuzzy)
 *
 * The one-case switch on the kind byte (a signed char) is what makes retail
 * branch to the call and then jump over it.
 *
 * If `b`'s own +0x74 substruct's own +0 byte equals 1, forwards to
 * TickNumberPopupPulse with `a`, `b`, that same
 * substruct, and `a`'s own +4 float field. Always returns 0. Not directly called anywhere - only stored as
 * a function-pointer table entry (game/GameStates_2.c's own
 * g_actorTypeCallbacks), so its real 2-arg signature (widest evidence: the
 * body itself, since no direct caller exists to disagree) is safe to
 * declare even though the table casts it to `void*`.
 */
s32 TickNumberPopup(Scene *scene, Actor *actor) {
    FadeSequenceExtraData *sub = actor->extraData;
    f32 delta = scene->frameDt;

    switch ((s8) sub->kind) {
    case 1:
        TickNumberPopupPulse(scene, actor, sub, delta);
        break;
    }

    return 0;
}

/**
 * @note Address: 0x800527D4
 * @note Size: 0x210
 * @note Match: 100% (fuzzy)
 *
 * Steps the sequence in `sub` (actor's extraData, kind 1) by `dt`. States 0
 * and 1 ease the actor's scale toward 1.2f (state 0) or
 * 0.8f (state 1) and swap to each other when the phase reaches
 * 0.3f; when the timer runs out they go to state 2 instead. State 2
 * counts the phase down, writing it into every entry's fade, and releases
 * the actor when it reaches 0.
 */
void TickNumberPopupPulse(Scene *scene, Actor *actor, FadeSequenceExtraData *sub, f32 dt) {
    s32 i;
    f32 scale;
    f32 current;
    f32 step;
    FadeSequenceEntry *entry;
    s32 n;

    sub->timer = sub->timer - dt;
    switch (sub->state) {
    case 0:
        sub->timer = sub->timer - dt;
        if (sub->timer <= 0.0f) {
            sub->state = 2;
            sub->phase = 1.0f;
            return;
        }
        current = actor->scale.x;
        step = 5.0f * (1.2f - current);
        scale = step * dt + current;
        actor->scale.z = scale;
        actor->scale.y = scale;
        actor->scale.x = scale;
        sub->phase = sub->phase + dt;
        if (sub->phase >= 0.3f) {
            sub->state = 1;
            sub->phase = 0.0f;
        }
        break;
    case 1:
        sub->timer = sub->timer - dt;
        if (sub->timer <= 0.0f) {
            sub->state = 2;
            sub->phase = 1.0f;
            return;
        }
        current = actor->scale.x;
        step = 5.0f * (0.8f - current);
        scale = step * dt + current;
        actor->scale.z = scale;
        actor->scale.y = scale;
        actor->scale.x = scale;
        sub->phase = sub->phase + dt;
        if (sub->phase >= 0.3f) {
            sub->state = 0;
            sub->phase = 0.0f;
        }
        break;
    case 2:
        sub->phase = sub->phase - dt;
        if (sub->phase > 0.0f) {
            entry = sub->entries;
            n = sub->count;
            for (i = 0; i < n; i++, entry++) {
                entry->fade = sub->phase;
            }
        } else {
            ReleasePoolNode(g_scene->actorPool, actor);
        }
        break;
    }
}

/**
 * @note Address: 0x800529E4
 * @note Size: 0x4EC
 * @note Match: 87.60% (fuzzy)
 *
 * Spawns a number popup (an actor of type 10 whose extra data holds one
 * quad per glyph): `value` as decimal digits, at least `minDigits` of them
 * (0 for as many as it needs, 1 at least), led by a minus when `signFlags`
 * has bit 0 (a negative value flips that bit) or a plus when it has bit 1.
 * The glyphs run right to left from the number's centre, the first drawn
 * being the lowest digit; `sizeKind` picks the glyph size (0 or 1).
 *
 * NonMatching: register numbering and the order of the local arrays (see the diff against retail).
 */
Actor *SpawnNumberPopup(s32 mode, s32 signFlags, s32 sizeKind, s32 minDigits, s32 value, u32 initData) {
    f32 glyphWidth = g_numberPopupGlyphWidth[sizeKind];
    Actor *actor;
    FadeSequenceExtraData *popup;
    FadeSequenceEntry *entry;
    s32 digits;
    s32 remaining;
    s32 total;
    f32 cursor;
    s32 glyphBase = 0 & ~-(signFlags & 1);

    actor = AllocActor(0xA, initData, -1);
    actor->flags &= ~(ACTOR_FLAG_HIDDEN_TREE | ACTOR_FLAG_DISABLED);
    actor->vecB.x = actor->vecA.x = 0.0f;
    actor->vecB.y = actor->vecA.y = 0.0f;
    actor->vecB.z = actor->vecA.z = 0.0f;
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
    actor->scale.z = 1.0f;
    actor->scale.y = 1.0f;
    actor->scale.x = 1.0f;
    actor->flags &= ~(ACTOR_FLAG_HIDDEN_TREE | ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
    actor->flags |= (ACTOR_FLAG_ROTATED | ACTOR_FLAG_DYNAMIC);

    popup = AllocExtraBuffer(actor, 0x284, 0);
    popup->kind = mode;
    popup->sizeKind = sizeKind;
    entry = popup->entries;
    popup->count = 0;
    popup->timer = 0.0f;
    popup->pad08 = 0.0f;
    popup->state = 0;

    if (value < 0) {
        signFlags ^= 1;
        value = -value;
    }
    digits = minDigits;
    if (minDigits == 0) {
        s32 rest = value;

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
    if (signFlags & 3) {
        total++;
    }
    remaining = digits;
    cursor = 0.5f * (f32) (total - 2) * glyphWidth;
    {
        s32 rest = value;

        while (rest != 0) {
            total--;
            cursor = PlaceNumberPopupGlyph(actor, popup, entry, sizeKind, total, glyphBase + rest % 10, cursor);
            entry++;
            remaining--;
            rest /= 10;
        }
    }
    if (value == 0) {
        total--;
        cursor = PlaceNumberPopupGlyph(actor, popup, entry, sizeKind, total, glyphBase, cursor);
        entry++;
        remaining--;
    }
    cursor = cursor - (f32) remaining;
    total = total - remaining;
    if (signFlags & 1) {
        PlaceNumberPopupGlyph(actor, popup, entry, sizeKind, total - 1, 11, cursor);
    } else if (signFlags & 2) {
        PlaceNumberPopupGlyph(actor, popup, entry, sizeKind, total - 1, 10, cursor);
    }
    popup->signFlags = signFlags;
    return actor;
}

/**
 * @note Address: 0x80052ED0
 * @note Size: 0x44
 * @note Match: 100% (fuzzy)
 *
 * Writes actor's extra-data buffer (ctx->0x74)'s own +0x0/+0x2/+0x4/+0x8
 * fields (mode byte, a zeroed byte, and 2 verbatim floats). When mode == 1,
 * additionally resets ctx's own +0x68/+0x6C/+0x70 and the extra-data buffer's
 * own +0xC field to 0.0f (a pooled zero constant, same .sdata2 address other
 * confirmed zero-reset sites in this project use) and sets bit 0x10000000 in
 * ctx's own +0x10 flags word. Part of the SpawnParamsN family (see
 * game/ForwardSpawnParams1-6.c) - sole caller:
 * game/ActorEventHandlerCluster_8002B608.c's OpForwardSpawnParams6. Real
 * field/parameter meaning beyond the offsets/shape unconfirmed.
 */
void SetNumberPopupMode(s32 a, s32 b, f32 c, f32 d) {
    void *ctx = (void *) a;
    void *extraData = *(void **) ((u8 *) ctx + 0x74);

    *(u8 *) extraData = (u8) b;
    *(f32 *) ((u8 *) extraData + 4) = c;
    *(f32 *) ((u8 *) extraData + 8) = d;
    *(u8 *) ((u8 *) extraData + 2) = 0;

    if (b == 1) {
        *(f32 *) ((u8 *) ctx + 0x70) = 0.0f;
        *(f32 *) ((u8 *) ctx + 0x6C) = 0.0f;
        *(f32 *) ((u8 *) ctx + 0x68) = 0.0f;
        *(f32 *) ((u8 *) extraData + 0xC) = 0.0f;
        *(u32 *) ((u8 *) ctx + 0x10) |= 0x10000000;
    }
}
