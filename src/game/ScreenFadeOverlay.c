#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/ScreenFadeOverlay.h"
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
#include "game/fn_801409B0.h"
#include "game/fn_80140A30.h"

/**
 * @note Address: 0x8013FD1C
 * @note Size: 0x320
 * @note Match: 86.17% (fuzzy)
 *
 * The shared `g_screenFadeOverlay`'s own "flush"/draw - real caller
 * convention (per every already-landed caller's own comment, e.g.
 * game/HubTransitionUpdate.c/game/LevelStateUpdate.c) is "call whenever the
 * overlay's own dirty byte at +0 is set"; that check happens in the caller,
 * not here.
 *
 * Reads the overlay's `+1` easing-type byte and `+4`/`+8` elapsed/duration
 * floats, computes `t = elapsed/duration`, and eases it through a real
 * 4-way switch (case order 2, 0, 1, 3 - reconstructed from the real
 * branch-chain shape, not an independently confirmed source order):
 * case 0/default leave t unchanged; case 1 is a real smoothstep curve
 * (`t*t*(3.0-2.0*t)`); cases 2/3 both scale t by PI/2 first, then call one
 * of 2 different still-unclaimed helper functions (0x80140A30/0x801409B0,
 * both real f32(f32) trig-shaped curves living right after SinCosPoly),
 * with case 3 taking the complement (`1.0 - helper(...)`) of its own call.
 *
 * Calls the newly-landed LerpScreenFadeOverlay(dst, overlay+0x10,
 * overlay+0x20, t) to get a lerped RGBA color (overlay+0x10/+0x20 are the
 * start/end color endpoints - see SetScreenFadeOverlayThresholds.c),
 * and GetViewportRect to get the current viewport rect. Sets a fixed
 * unlit/no-cull/1-stage-TEV render state (BindTextTexture(-1) to unbind
 * any texture, a stray `fn_80130614(0, -1)` whose u16 result is unused,
 * then a long already-named SetRenderOption/MaybeSetSlotOption/
 * SetChannelParams/SetTevOrder/SetTexCoordGenCount/
 * MaybeResetTevStage/MaybeSetTevStageParam/MaybeFlushChannelState chain -
 * every callee here is already independently named/confirmed). Quantizes
 * the lerped color to bytes via this project's own established GQR2/
 * g_colorQuantizeScale255 idiom, then draws one real
 * GXBegin(GX_QUADS,0,4) full-viewport quad via GXPosition3f32/
 * GXColor4u8, with Z taken from overlay+0x90 (a still-not-independently-
 * traced computed float from SetScreenFadeOverlayThresholds's own
 * setup).
 *
 * CORRECTS an earlier same-project memory (kero_lbl_80262520_grow_widget_
 * mechanism) that claimed the quad was outset 15px past its top-left
 * corner: a direct DOL float read of the pooled constant this function's
 * own vertex 0/3 X/Y stores actually use is 0.0, not -15.0 - the real
 * quad is a plain (0,0)-(width,height) full-viewport rect.
 *
 * NonMatching - every call target, global, and branch condition is
 * confirmed instruction-for-instruction against retail (cross-checked the
 * full callee list/argument shapes and every pooled constant via direct
 * DOL reads), but the compiled body only matches retail's real
 * instruction stream for a small fraction of its ~200 instructions
 * (~752 vs retail's 800 bytes; a real structural gap, not just a
 * register tie-break) - most likely retail's real source threads the
 * easing `t`/lerped color/viewport rect through differently (e.g. as
 * named locals with different lifetimes, or a differently-shaped
 * if-chain for the easing switch than the `==2` / `<2` / `<4` chain
 * reconstructed here) in a way this first-pass port doesn't reproduce.
 * Not chased further given the size of the 15-function batch this landed
 * alongside - see configure.py's own comment for the same writeup in
 * brief.
 */
void DrawScreenFadeOverlay(ScreenFadeOverlay *overlay) {
    f32 elapsed = overlay->elapsed;
    f32 duration = overlay->duration;
    u8 easingType = overlay->easingType; 
    f32 t = elapsed / duration;
    f32 lerpedColor[4];
    f32 viewportRect[6];
    u8 quantColor[4];

    if (easingType == 2) { // FIXME: let's make an enum for the different easing types. Also, this looks like it was originally a switch.
        t = fn_80140A30(t * kScreenFadeOverlayEasePi * kScreenFadeOverlayEaseHalfPhase, 0.0f);
    } else if (easingType < 2) {
        if (easingType != 0) {
            t = (kScreenFadeOverlayEaseSmoothstepThree - kScreenFadeOverlayEaseSmoothstepTwo * t) * (t * t);
        }
    } else if (easingType < 4) {
        t = kScreenFadeOverlayEaseComplementOne - fn_801409B0(t * kScreenFadeOverlayEasePi * kScreenFadeOverlayEaseHalfPhase, 0.0f, 0.0f);
    }

    LerpScreenFadeOverlay(lerpedColor, (f32 *) &overlay->colorStart, (f32 *) &overlay->colorEnd, t);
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
        register f32 *colorp = lerpedColor;
        register f32 *scale = g_colorQuantizeScale255;
        register u8 *dst = quantColor;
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

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);

    GXPosition3f32(kScreenFadeOverlayZero, kScreenFadeOverlayZero, overlay->z);
    GXColor4u8(quantColor[0], quantColor[1], quantColor[2], quantColor[3]);

    GXPosition3f32(viewportRect[2], kScreenFadeOverlayZero, overlay->z);
    GXColor4u8(quantColor[0], quantColor[1], quantColor[2], quantColor[3]);

    GXPosition3f32(viewportRect[2], viewportRect[3], overlay->z);
    GXColor4u8(quantColor[0], quantColor[1], quantColor[2], quantColor[3]);

    GXPosition3f32(kScreenFadeOverlayZero, viewportRect[3], overlay->z);
    GXColor4u8(quantColor[0], quantColor[1], quantColor[2], quantColor[3]);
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
