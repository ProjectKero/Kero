#ifndef GAME_SCREENFADEOVERLAY_H
#define GAME_SCREENFADEOVERLAY_H

#include <dolphin/types.h>
#include "game/Color4f.h"

/* ScreenFadeOverlay.kind's real values - set by SetScreenFadeOverlayThresholds's
 * own `kind` parameter. VISUAL is by far the more common call-site value
 * (drawn every frame by DrawScreenFadeOverlay); TIMER is used where the
 * overlay is reused purely as a non-visual elapsed/duration completion gate
 * (e.g. StartBootFinalLoadFade, PlanetSelectState's own
 * comment already names this "kind 2 = non-visual completion" usage). */
typedef enum ScreenFadeOverlayKind {
    SCREEN_FADE_OVERLAY_KIND_INACTIVE = 0,
    SCREEN_FADE_OVERLAY_KIND_VISUAL = 1,
    SCREEN_FADE_OVERLAY_KIND_TIMER = 2
} ScreenFadeOverlayKind;

/* easingType values: the curve DrawScreenFadeOverlay applies to
 * t = elapsed/duration before lerping colorStart->colorEnd. */
typedef enum ScreenFadeOverlayEasing {
    SCREEN_FADE_EASE_LINEAR = 0,     /* t */
    SCREEN_FADE_EASE_SMOOTHSTEP = 1, /* 3t^2 - 2t^3 */
    SCREEN_FADE_EASE_OUT_SINE = 2,   /* sin(t*pi/2) */
    SCREEN_FADE_EASE_IN_SINE = 3     /* 1 - cos(t*pi/2) */
} ScreenFadeOverlayEasing;

/* ScreenFadeOverlay.flags */
#define SCREEN_FADE_FLAG_STARTED 1 /* the fade has started and is in use */

/**
 * Shared full-viewport screen-fade overlay (g_screenFadeOverlay, defined in
 * game/DolphinRuntimeState.c, 0xA0 bytes). Used both for its visual role (a
 * fullscreen fade-to/from-color quad, see DrawScreenFadeOverlay) and as a
 * generic non-visual elapsed/duration completion timer ("GrowState" - see
 * AdvanceScreenFadeOverlay) for unrelated progress gates (e.g. in GameBoot). The mechanism is SetScreenFadeOverlayThresholds ->
 * DrawScreenFadeOverlay -> LerpVec4.
 *
 * Fields:
 *  - kind: mode/active-kind byte, real values in ScreenFadeOverlayKind above.
 *    Set by SetScreenFadeOverlayThresholds's own `kind` parameter (stored as
 *    `(s8) kind`); checked via `!= 0` (active) / `== 1` (specific mode) by
 *    nearly every consumer; cleared to 0 by several *StateInit-style reset
 *    functions and by 2 script natives.
 *  - easingType: a ScreenFadeOverlayEasing curve applied to elapsed/duration
 *    in DrawScreenFadeOverlay; set by SetScreenFadeOverlayEasingType, reset to 0 by
 *    SetScreenFadeOverlayThresholds.
 *  - unused2: always written as the literal 2 by SetScreenFadeOverlayThresholds;
 *    never read.
 *  - flags: bit 0 is a "started"/"in-use" flag, OR'd in by nearly every
 *    caller right after setup; reset to 0 by SetScreenFadeOverlayThresholds.
 *  - elapsed/duration: feed `t = elapsed/duration` in DrawScreenFadeOverlay.
 *    elapsed always starts at kScreenFadeOverlayZero (0.0)
 *    (SetScreenFadeOverlayThresholds's own store); duration is the caller-
 *    supplied fade length. These are also the exact fields AdvanceScreenFadeOverlay
 *    (AdvanceScreenFadeOverlay) grows/clamps every frame while kind is 1 or 2.
 *  - colorStart/colorEnd: the lerped RGBA color's start (t=0) and end (t=1)
 *    endpoints (see Color4f above).
 *  - z: the Z/depth value used for all 4 vertices of DrawScreenFadeOverlay's
 *    full-viewport quad; computed/clamped by SetScreenFadeOverlayThresholds
 *    from its own `f` parameter (clamped up to a small epsilon if <= 0).
 *
 * Nothing reads or writes pad0C/pad30/pad94.
 */
typedef struct ScreenFadeOverlay {
    u8 kind;                            /* +0x00 - a ScreenFadeOverlayKind */
    u8 easingType;                      /* +0x01 */
    u8 unused2;                         /* +0x02 - always written as 2; never read */
    u8 flags;                           /* +0x03 - bit 0 = started/in-use */
    f32 elapsed;                        /* +0x04 */
    f32 duration;                       /* +0x08 */
    u8 pad0C[4];                        /* +0x0C - unconfirmed */
    Color4f colorStart;   /* +0x10 */
    Color4f colorEnd;     /* +0x20 */
    u8 pad30[0x60];                     /* +0x30 - unconfirmed */
    f32 z;                              /* +0x90 */
    u8 pad94[0xC];                      /* +0x94 - unconfirmed */
} ScreenFadeOverlay;

extern ScreenFadeOverlay g_screenFadeOverlay;

#endif
