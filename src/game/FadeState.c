#include <dolphin/types.h>
#include <stddef.h>

#include "game/FadeState.h"
#include "game/TextureCacheEntry.h"
#include "game/TexBindingCache.h"
#include "game/RenderEngine.h"
#include "game/RenderPipeline.h"
#include "game/RenderPipelineState.h"
#include "game/Mtx44.h"
#include "game/AlignedMtx44.h"
#include "game/FastSqrt.h"
#include "game/TrigPoly.h"
#include "game/CameraMatrices.h"
#include "game/TexCacheEntries.h"
#include "game/MathConstants.h"
#include <dolphin/gx/GXEnum.h>
#include <dolphin/gx/GXGeometry.h>
#include <dolphin/gx/GXVert.h>
#include "game/DrawItemList.h"
#include "game/PortHooks.h"

/**
 * @note Address: 0x8013F718
 * @note Size: 0x4C
 *
 * `level` <= 0 falls back to 0.001.
 */
void InitFadeState(FadeState *fadeState, s32 phase, f32 duration, f32 level, f32 scaleStart, f32 scaleEnd) {
    f32 z;

    fadeState->phase = phase;
    fadeState->easing = 0;
    fadeState->wipePath = 0;
    fadeState->duration = duration;
    fadeState->elapsed = 0.0f;
    fadeState->scaleStart = scaleStart;
    fadeState->scaleEnd = scaleEnd;
    z = level;
    if (z <= 0.0f) {
        z = 0.001f;
    }
    fadeState->level = z;
    fadeState->flags = 0;
    fadeState->posAccum = 0.0f;
}

/**
 * @note Address: 0x8013F710
 * @note Size: 0x8
 */
void SetFadeStateEasing(FadeState *fadeState, s8 easing) {
    fadeState->easing = easing;
}

/**
 * @note Address: 0x8013F684
 * @note Size: 0x8C
 *
 * Sets the wipe texture and marks its texture-cache slot in use.
 */
void SetFadeWipeTexture(FadeState *fadeState, TextureCacheEntry *entry) {
    RenderState *rs;
    DrawItemList *slot;

    fadeState->texEntry = entry;
    if (entry != NULL) {
        if (entry->handle == -1) {
            LoadTextureCacheEntry(entry, 1, DRAW_ITEM_LIST_FLAG_ALPHA_SOURCE | DRAW_ITEM_LIST_FLAG_BLEND);
        }
        rs = &g_renderState;
        slot = GetTextureCacheSlot(rs->texBindingCache, entry->boundIndex);
        slot->items->alphaPreset = 2;
        slot->items->type = 2;
        slot->items->alphaRemapTex = 2;
        slot->items->colorRemapTex = 2;
        slot->blendFactors = 0x84;
    }
}

/**
 * @note Address: 0x8013F618
 * @note Size: 0x6C
 *
 * Runs while phase is 1 or 2: advances posAccum by rate * dt and elapsed
 * toward duration; on reaching it, clears phase if flags bit 0 is set.
 */
void UpdateFadeState(FadeState *fadeState, f32 dt) {
    s32 phase = fadeState->phase;

    if (phase >= 3) {
        return;
    }
    if (phase < 1) {
        return;
    }

    KERO_TWEEN(&fadeState->posAccum);
    fadeState->posAccum = fadeState->rate * dt + fadeState->posAccum;

    if (fadeState->elapsed < fadeState->duration) {
        KERO_TWEEN(&fadeState->elapsed);
        fadeState->elapsed += dt;
        if (fadeState->elapsed > fadeState->duration) {
            fadeState->elapsed = fadeState->duration;
        }
        return;
    }

    if (fadeState->flags & FADE_STATE_FLAG_STARTED) {
        fadeState->phase = 0;
    }
}

/**
 * @note Address: 0x8013F0F0
 * @note Size: 0x528
 *
 * Draws g_fadeState's textured wipe: a full-screen quad whose texture
 * coordinates are scaled, rotated by posAccum and offset along a circle,
 * so the texture zooms/spins in or out as the fade progresses. Both
 * coordinates take the matrix's x translation (m[3][0]); m[3][1] is
 * never read.
 */
void DrawFadeState(FadeState *fadeState) {
    f32 t = fadeState->elapsed / fadeState->duration;
    f32 scale;
    f32 radius;
    f32 cx;
    f32 cy;
    f32 z;
    f32 sinA;
    f32 cosA;
    ViewportRect viewportRect;
    f32 uv[4][2];
    s32 i;
    AlignedMtx44 mtx;
    AlignedMtx44 rotate;
    AlignedMtx44 translate;

    switch (fadeState->easing) {
    case 0:
        break;
    case 1:
        t = (3.0f - 2.0f * t) * (t * t);
        break;
    case 2:
        t = SinPoly(PI_F * t / 2.0f);
        break;
    case 3:
        t = 1.0f - CosPoly(PI_F * t / 2.0f);
        break;
    }

    if (fadeState->phase == 1) {
        scale = t * (fadeState->scaleEnd - fadeState->scaleStart) + fadeState->scaleStart;
    } else {
        scale = t * (fadeState->scaleStart - fadeState->scaleEnd) + fadeState->scaleEnd;
    }

    switch (fadeState->wipePath) {
    case 0:
        radius = 0.0f;
        break;
    case 1:
        radius = fadeState->pathScale * fadeState->posAccum;
        break;
    case 3:
        radius = fadeState->pathScale * FastSqrt(fadeState->posAccum);
        break;
    case 4:
        radius = fadeState->pathScale / fadeState->posAccum;
        break;
    case 5:
        radius = fadeState->pathScale / FastSqrt(fadeState->posAccum);
        break;
    case 6:
        radius = fadeState->pathRate * FastSqrt(fadeState->posAccum) + fadeState->pathScale;
        break;
    case 7:
        radius = fadeState->pathScale * FastSqrt(CosPoly(fadeState->pathRate * fadeState->posAccum));
        break;
    }

    SinCosPoly(&sinA, &cosA, fadeState->posAccum);
    cx = radius * cosA + 0.5f;
    cy = 0.5f - radius * sinA;
    RotZToMtx44(rotate.m, -fadeState->posAccum);

    Mtx44Identity(translate.m);
    translate.m[3][0] = -(cx - 0.5f);
    translate.m[3][1] = cy - 0.5f;
    translate.m[3][2] = 0.0f;

    Mtx44Identity(mtx.m);
    mtx.m[0][0] = mtx.m[1][1] = 1.0f / scale;
    ConcatMtx44(mtx.m, mtx.m, translate.m);
    ConcatMtx44(mtx.m, mtx.m, rotate.m);

    uv[0][0] = KERO_FULL_WIDTH_SPAN(-0.5f);
    uv[0][1] = -0.5f;
    uv[1][0] = KERO_FULL_WIDTH_SPAN(0.5f);
    uv[1][1] = -0.5f;
    uv[2][0] = KERO_FULL_WIDTH_SPAN(0.5f);
    uv[2][1] = 0.5f;
    uv[3][0] = KERO_FULL_WIDTH_SPAN(-0.5f);
    uv[3][1] = 0.5f;
    for (i = 0; i < 4; i++) {
        f32 *p = uv[i];
        f32 x = p[0];
        f32 y = p[1];
        p[0] = 0.5f + (mtx.m[3][0] + (x * mtx.m[0][0] + y * mtx.m[1][0]));
        p[1] = 0.5f + (mtx.m[3][0] + (x * mtx.m[0][1] + y * mtx.m[1][1]));
    }

    GetViewportRect(&viewportRect);
    BindTexture(fadeState->texEntry->boundIndex);
    SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, FALSE);
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, FALSE);
    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_F32, 0);
    FlushChannelState();

    z = fadeState->level;
    PortDrawFullWidth(TRUE);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(0.0f, 0.0f, z);
    GXTexCoord2f32(uv[0][0], uv[0][1]);
    GXPosition3f32(viewportRect.width, 0.0f, z);
    GXTexCoord2f32(uv[1][0], uv[1][1]);
    GXPosition3f32(viewportRect.width, viewportRect.height, z);
    GXTexCoord2f32(uv[2][0], uv[2][1]);
    GXPosition3f32(0.0f, viewportRect.height, z);
    GXTexCoord2f32(uv[3][0], uv[3][1]);
    GXEnd();
    PortDrawFullWidth(FALSE);
}
