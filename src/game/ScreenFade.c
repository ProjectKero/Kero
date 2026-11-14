#include <dolphin/types.h>

#include "game/ScreenFadeOverlay.h"
#include "game/ScreenFade.h"
#include "game/Color4f.h"
#include "game/Vec3Math.h"
#include "game/RenderEngine.h"
#include "game/RenderPipeline.h"
#include "game/RenderPipelineState.h"
#include "game/TevSlotOption.h"
#include <dolphin/gx/GXEnum.h>
#include <dolphin/gx/GXGeometry.h>
#include <dolphin/gx/GXStruct.h>
#include <dolphin/gx/GXVert.h>

#include "game/TrigPoly.h"
#include "game/PsVec.h"
#include "game/MathConstants.h"
#include "game/AlphaBlend.h"
#include "game/PortHooks.h"

/**
 * @note Address: 0x801400A0
 * @note Size: 0x80
 *
 * Arms the screen-fade overlay: stores `kind`, the start/end RGBA colors,
 * the fade `duration`, and the quad depth `z` (clamped up to a small
 * epsilon when <= 0), and resets elapsed/easingType/flags.
 */
void SetScreenFadeOverlayThresholds(ScreenFadeOverlay *overlay, s32 kind, Color4f *colorStart, Color4f *colorEnd, f32 duration, f32 z) {
    overlay->kind = kind;
    overlay->unused2 = 2;
    overlay->easingType = 0;
    overlay->duration = duration;
    overlay->elapsed = 0.0f;

    overlay->colorStart = *colorStart;
    overlay->colorEnd = *colorEnd;

    if (z <= 0.0f) {
        z = 0.001f;
    }
    overlay->z = z;
    overlay->flags = 0;
}

/**
 * @note Address: 0x80140098
 * @note Size: 0x8
 *
 * Sets the overlay's `easingType` byte, selecting which of the 4 easing
 * curves DrawScreenFadeOverlay applies to the fade's `elapsed/duration`
 * ratio before lerping between the overlay's start/end colors.
 */
void SetScreenFadeOverlayEasingType(ScreenFadeOverlay *overlay, s32 easingType) {
    overlay->easingType = easingType;
}

/**
 * @note Address: 0x8014003C
 * @note Size: 0x5C
 *
 * Grows `overlay->elapsed` toward `overlay->duration` by `delta` while
 * `overlay->kind` is 1 or 2, clamping at the target; once it reaches the
 * target, if `overlay->flags` bit 0 is set, resets `kind` back to 0.
 * Every caller passes `&g_screenFadeOverlay` (see
 * include/game/ScreenFadeOverlay.h).
 */
void AdvanceScreenFadeOverlay(ScreenFadeOverlay *overlay, f32 delta) {
    /* kind is SCREEN_FADE_OVERLAY_KIND_VISUAL or _TIMER */
    if ((s32) overlay->kind < 3 && (s32) overlay->kind >= 1) {
        if (overlay->elapsed < overlay->duration) {
            KERO_TWEEN(&overlay->elapsed);
            overlay->elapsed += delta;
            if (overlay->elapsed > overlay->duration) {
                overlay->elapsed = overlay->duration;
            }
        } else if (overlay->flags & SCREEN_FADE_FLAG_STARTED) {
            overlay->kind = SCREEN_FADE_OVERLAY_KIND_INACTIVE;
        }
    }
}

/**
 * @note Address: 0x8013FD1C
 * @note Size: 0x320
 *
 * Draws a screen-fade overlay: eases t = elapsed/duration by the
 * overlay's ScreenFadeOverlayEasing curve, lerps colorStart->colorEnd by
 * t, sets an unlit, untextured one-stage TEV state, and draws a
 * full-viewport quad in that color at depth `overlay->z`. Callers only
 * call it while the overlay is active.
 */
void DrawScreenFadeOverlay(ScreenFadeOverlay *overlay) {
    f32 elapsed = overlay->elapsed;
    f32 duration = overlay->duration;
    u8 easingType = overlay->easingType; 
    f32 t = elapsed / duration;
    AlignedColor4f lerpedColor;
    ViewportRect viewportRect;
    GXColor color;
    GXColor quantColor;

    switch (easingType) {
    case SCREEN_FADE_EASE_LINEAR:
        break;
    case SCREEN_FADE_EASE_SMOOTHSTEP:
        t = (3.0f - 2.0f * t) * (t * t);
        break;
    case SCREEN_FADE_EASE_OUT_SINE:
        t = SinPoly(PI_F * t / 2.0f);
        break;
    case SCREEN_FADE_EASE_IN_SINE:
        t = 1.0f - CosPoly(PI_F * t / 2.0f);
        break;
    }

    LerpVec4((f32 *) &lerpedColor, (f32 *) &overlay->colorStart, (f32 *) &overlay->colorEnd, t);
    GetViewportRect(&viewportRect);

    BindTexture(NO_TEXTURE);
    (void) SetTexObjByIndex(0, -1);

    SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, FALSE);
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, FALSE);

    SetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 2);
    SetSlotOption(0, SLOT_OPTION_REMAP_COLOR_TEXC_TEXA, 0);
    SetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 2);
    SetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_TEXA, 0);
    SetSlotOption(1, SLOT_OPTION_COLOR_PRESET, 1);
    SetSlotOption(1, SLOT_OPTION_ALPHA_PRESET, 1);

    SetChannelParams(0, CHANNEL_FIELD_ENABLE | CHANNEL_FIELD_AMB_SRC | CHANNEL_FIELD_AMB_COLOR | CHANNEL_FIELD_MAT_SRC, 0, GX_SRC_REG, 0, GX_SRC_VTX);
    SetChannelParams(2, CHANNEL_FIELD_ENABLE | CHANNEL_FIELD_AMB_SRC | CHANNEL_FIELD_AMB_COLOR | CHANNEL_FIELD_MAT_SRC, 0, GX_SRC_REG, 0, GX_SRC_VTX);

    SetTevOrder(0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    SetTexCoordGenCount(0);

    EnableAlphaBlend();
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, FALSE);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, FALSE);

    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);

    FlushChannelState();

    QuantizeColor4f(&quantColor, &lerpedColor.c.r);

    color = quantColor;

    PortDrawFullWidth(TRUE);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);

    GXPosition3f32(0.0f, 0.0f, overlay->z);
    GXColor4u8(color.r, color.g, color.b, color.a);

    GXPosition3f32(viewportRect.width, 0.0f, overlay->z);
    GXColor4u8(color.r, color.g, color.b, color.a);

    GXPosition3f32(viewportRect.width, viewportRect.height, overlay->z);
    GXColor4u8(color.r, color.g, color.b, color.a);

    GXPosition3f32(0.0f, viewportRect.height, overlay->z);
    GXColor4u8(color.r, color.g, color.b, color.a);
    GXEnd();
    PortDrawFullWidth(FALSE);
}
