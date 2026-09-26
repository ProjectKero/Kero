#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/ScreenFadeOverlay.h"
#include "game/Color4f.h"
#include "game/LerpScreenFadeOverlay.h"
#include "game/RenderEngine.h"
#include "game/RenderPipelineState.h"
#include "game/DrawEngineFlush.h"
#include "game/TevStageSetters.h"
#include "game/MessageChannelParams.h"
#include "game/Message.h"
#include "game/game.h"
#include "game/MaybeSetSlotOption.h"

extern f32 g_colorQuantizeScale255[2]; /* {255.0f, 255.0f} - same shared global as game/ActorEventHandlerCluster_8002866C.c's own copy */

/* Real pooled easing-curve constants for the switch below - confirmed via
 * direct DOL float read at their real _SDA2_BASE_-relative addresses
 * (0x802A48A0 confirmed elsewhere, e.g. game/GameBoot.c's own
 * kVsyncTicksPerSecond cross-check). Named for their real role in this
 * easing switch, not their bare value, since plain names like "kTwo"/
 * "kPi" are already claimed by other, differently-addressed .sdata2
 * constants elsewhere in this project.
 * kScreenFadeOverlayEaseSmoothstepThree/Two feed the real
 * `t*t*(kScreenFadeOverlayEaseSmoothstepThree - kScreenFadeOverlayEaseSmoothstepTwo*t)` = `3t^2 - 2t^3` smoothstep curve
 * (case 1); kScreenFadeOverlayEasePi * kScreenFadeOverlayEaseHalfPhase = PI/2 feeds the case-2/case-3
 * helpers' shared phase scale; kScreenFadeOverlayEaseComplementOne (1.0f) is case 3's own
 * `1.0 - helper(...)` complement. */
extern f32 kScreenFadeOverlayEaseSmoothstepThree;
extern f32 kScreenFadeOverlayEaseSmoothstepTwo;
extern f32 kScreenFadeOverlayEasePi;
extern f32 kScreenFadeOverlayEaseHalfPhase;
extern f32 kScreenFadeOverlayEaseComplementOne;
extern f32 kScreenFadeOverlayZero; /* shared with game/SetScreenFadeOverlayThresholds.c; also this function's own vertex 0/3 X/Y origin */

/* Still-unclaimed sibling helpers, real f32(f32) trig-shaped easing curves
 * living directly after SinCosPoly (0x801409B0/0x80140A30) - not
 * independently decompiled, out of scope for this landing. */
#include "game/CosPoly.h"
#include "game/SinPoly.h"

/**
 * @note Address: 0x8013FD1C
 * @note Size: 0x320
 * @note Match: 96.88% (fuzzy)
 *
 * Draws a screen-fade overlay: eases t = elapsed/duration by the
 * overlay's ScreenFadeOverlayEasing curve, lerps colorStart->colorEnd by
 * t, sets an unlit, untextured one-stage TEV state, and draws a
 * full-viewport quad in that color at depth `overlay->z`. Callers only
 * call it while the overlay is active.
 *
 * NonMatching: same instruction count as retail; the remaining diffs are
 * register choice in the two sine-easing multiplies, and retail re-reading
 * kScreenFadeOverlayZero after each GX FIFO write where this compile keeps
 * it in a register.
 */
void DrawScreenFadeOverlay(ScreenFadeOverlay *overlay) {
    f32 elapsed = overlay->elapsed;
    f32 duration = overlay->duration;
    u8 easingType = overlay->easingType; 
    f32 t = elapsed / duration;
    AlignedColor4f lerpedColor;
    f32 viewportRect[6];
    GXColor color;
    GXColor quantColor;

    switch (easingType) {
    case SCREEN_FADE_EASE_LINEAR:
        break;
    case SCREEN_FADE_EASE_SMOOTHSTEP:
        t = (kScreenFadeOverlayEaseSmoothstepThree - kScreenFadeOverlayEaseSmoothstepTwo * t) * (t * t);
        break;
    case SCREEN_FADE_EASE_OUT_SINE: {
        f32 angle = kScreenFadeOverlayEasePi * t;

        t = SinPoly(angle * kScreenFadeOverlayEaseHalfPhase);
        break;
    }
    case SCREEN_FADE_EASE_IN_SINE: {
        f32 angle = kScreenFadeOverlayEasePi * t;

        t = kScreenFadeOverlayEaseComplementOne - CosPoly(angle * kScreenFadeOverlayEaseHalfPhase);
        break;
    }
    }

    LerpScreenFadeOverlay((f32 *) &lerpedColor, (f32 *) &overlay->colorStart, (f32 *) &overlay->colorEnd, t);
    GetViewportRect(viewportRect);

    BindTextTexture(-1);
    (void) fn_80130614(0, -1);

    SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 0);
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0);

    MaybeSetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 2);
    MaybeSetSlotOption(0, SLOT_OPTION_REMAP_COLOR_TEXC_TEXA, 0);
    MaybeSetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 2);
    MaybeSetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_TEXA, 0);
    MaybeSetSlotOption(1, SLOT_OPTION_COLOR_PRESET, 1);
    MaybeSetSlotOption(1, SLOT_OPTION_ALPHA_PRESET, 1);

    SetChannelParams(0, 0xf, 0, 0, 0, 1);
    SetChannelParams(2, 0xf, 0, 0, 0, 1);

    SetTevOrder(0, 0xff, 0xff, 4);
    SetTexCoordGenCount(0);

    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 0);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 0);

    MaybeResetTevStage(0);
    MaybeSetTevStageParam(0, 9, 1, 1, 4, 0);
    MaybeSetTevStageParam(0, 0xb, 1, 1, 5, 0);

    MaybeFlushChannelState();

    /* Quantize lerpedColor*{255,255} to bytes via GQR2 - same established
     * idiom as game/DrawChampionAimRibbon.c/game/ActorEventHandlerCluster_8002866C.c. */
    {
        register f32 ps0, ps1, ps2;
        register f32 *colorp = (f32 *) &lerpedColor;
        register f32 *scale = g_colorQuantizeScale255;
        register u8 *dst = (u8 *) &quantColor;
        asm {
            psq_l ps2, 0(colorp), 0, 0
            psq_l ps0, 0(scale), 0, 0
            psq_l ps1, 8(colorp), 0, 0
            ps_mul ps2, ps2, ps0
            ps_mul ps1, ps1, ps0
            psq_st ps2, 0(dst), 0, 2
            psq_st ps1, 2(dst), 0, 2
        }
    }

    color = quantColor;

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);

    GXPosition3f32(kScreenFadeOverlayZero, kScreenFadeOverlayZero, overlay->z);
    GXColor4u8(color.r, color.g, color.b, color.a);

    GXPosition3f32(viewportRect[2], kScreenFadeOverlayZero, overlay->z);
    GXColor4u8(color.r, color.g, color.b, color.a);

    GXPosition3f32(viewportRect[2], viewportRect[3], overlay->z);
    GXColor4u8(color.r, color.g, color.b, color.a);

    GXPosition3f32(kScreenFadeOverlayZero, viewportRect[3], overlay->z);
    GXColor4u8(color.r, color.g, color.b, color.a);
    GXEnd();
}

/**
 * @note Address: 0x8014003C
 * @note Size: 0x5C
 * @note Match: 100% (fuzzy)
 *
 * Grows `overlay->elapsed` toward `overlay->duration` by `delta` while
 * `overlay->kind` is 1 or 2, clamping at the target; once it reaches the
 * target, if `overlay->flags` bit 0 is set, resets `kind` back to 0.
 * Every real call site project-wide (18 of them) passes
 * `&g_screenFadeOverlay` - see include/game/ScreenFadeOverlay.h for the
 * full struct.
 */
void AdvanceScreenFadeOverlay(ScreenFadeOverlay *overlay, f32 delta) {
    /* < 3 && >= 1 is retail's own real shape for "kind is SCREEN_FADE_OVERLAY_KIND_VISUAL
     * or _TIMER" - kept as a literal range check, not `== VISUAL || == TIMER`,
     * since this function is TRUE 100% and the range-check C shape is what
     * reproduces that exactly. */
    if ((s32) overlay->kind < 3 && (s32) overlay->kind >= 1) {
        if (overlay->elapsed < overlay->duration) {
            overlay->elapsed += delta;
            if (overlay->elapsed > overlay->duration) {
                overlay->elapsed = overlay->duration;
            }
        } else if (overlay->flags & 1) {
            overlay->kind = SCREEN_FADE_OVERLAY_KIND_INACTIVE;
        }
    }
}
