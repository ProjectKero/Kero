#ifndef GAME_SCREENFADEOVERLAY_H
#define GAME_SCREENFADEOVERLAY_H

#include <dolphin/types.h>
#include "game/Color4f.h"

/* ScreenFadeOverlay.kind's real values - set by SetScreenFadeOverlayThresholds's
 * own `kind` parameter. VISUAL is by far the more common call-site value
 * (drawn every frame by DrawScreenFadeOverlay); TIMER is used where the
 * overlay is reused purely as a non-visual elapsed/duration completion gate
 * (e.g. game/StartBootFinalLoadFade.c, game/CharacterSelectState.c's own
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

/**
 * Shared full-viewport screen-fade overlay (real backing storage:
 * game/DolphinRuntimeState.c, .bss, 0xA0 = 160 bytes; was an opaque
 * `u8 g_screenFadeOverlay[0xA0]` byte array, and briefly `g_colorFadeWidget`
 * before that). Used both for its visual role (a fullscreen fade-to/from-
 * color quad, see game/DrawScreenFadeOverlay.c) and, project-wide, as a
 * generic non-visual elapsed/duration completion timer ("GrowState" - see
 * game/AdvanceGrowState.c) for unrelated progress gates (e.g. a load-bar
 * fill in game/GameBoot.c). See kero_lbl_80262520_grow_widget_mechanism
 * memory for the full traced SetScreenFadeOverlayThresholds ->
 * DrawScreenFadeOverlay -> LerpScreenFadeOverlay mechanism.
 *
 * Every field below is confirmed via a full project-wide audit (2026-09-12)
 * of every file that reads/writes a `g_screenFadeOverlay` byte offset -
 * no other offset is ever accessed anywhere in the project:
 *  - kind: mode/active-kind byte, real values in ScreenFadeOverlayKind above.
 *    Set by SetScreenFadeOverlayThresholds's own `kind` parameter (stored as
 *    `(s8) kind`); checked via `!= 0` (active) / `== 1` (specific mode) by
 *    nearly every consumer; cleared to 0 by several *StateInit-style reset
 *    functions and by 2 dispatch-table opcode handlers
 *    (game/ActorEventHandlerCluster_80029FFC.c).
 *  - easingType: a ScreenFadeOverlayEasing curve applied to elapsed/duration
 *    in DrawScreenFadeOverlay; set by SetScreenFadeOverlayEasingType
 *    (game/SetScreenFadeOverlayEasingType.c), reset to 0 by
 *    SetScreenFadeOverlayThresholds.
 *  - unk2: always written as the literal 2 by SetScreenFadeOverlayThresholds;
 *    no confirmed read site found anywhere in the project - real purpose
 *    unconfirmed, kept as a plain byte rather than a guessed name/role.
 *  - flags: bit 0 is a "started"/"in-use" flag, OR'd in by nearly every
 *    caller right after setup; reset to 0 by SetScreenFadeOverlayThresholds.
 *  - elapsed/duration: feed `t = elapsed/duration` in DrawScreenFadeOverlay.
 *    elapsed always starts at the confirmed-0.0 global kScreenFadeOverlayZero
 *    (SetScreenFadeOverlayThresholds's own store); duration is the caller-
 *    supplied fade length. These are also the exact fields AdvanceScreenFadeOverlay
 *    (game/AdvanceGrowState.c) grows/clamps every frame while kind is 1 or 2.
 *  - colorStart/colorEnd: the lerped RGBA color's start (t=0) and end (t=1)
 *    endpoints (see Color4f above).
 *  - z: the Z/depth value used for all 4 vertices of DrawScreenFadeOverlay's
 *    full-viewport quad; computed/clamped by SetScreenFadeOverlayThresholds
 *    from its own `f` parameter (clamped up to a small epsilon if <= 0).
 *
 * pad0C/pad30/pad94 are genuinely unconfirmed byte ranges - no consuming
 * file anywhere in the project accesses any offset inside them - kept as
 * plain byte padding rather than invented fields/names, per this project's
 * own standing rule (kero_data_structure_not_just_bytes): don't guess a
 * name/type for bytes with no confirmed access site.
 */
typedef struct ScreenFadeOverlay {
    u8 kind;                            /* +0x00 - stored as `(s8) kind` by SetScreenFadeOverlayThresholds
                                          * (a raw single-byte store, sign-irrelevant), but every READ site
                                          * project-wide compares it as UNSIGNED (`cmplwi`, confirmed via
                                          * objdiff-cli - an `s8` field here made MWCC emit a signed `cmpwi`
                                          * instead, a real regression caught during this struct conversion) -
                                          * kept `u8` to match every real comparison site. */
    u8 easingType;                      /* +0x01 */
    u8 unk2;                            /* +0x02 - always written as 2; no confirmed read site */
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

/* Both defined in game/ScreenFadeOverlay.c (address-contiguous:
 * DrawScreenFadeOverlay 0x8013FD1C-0x8014003C, AdvanceScreenFadeOverlay
 * 0x8014003C-0x80140098 - fused into one file/header for that reason). */

/* Real 1-arg signature - flushes the shared screen-fade overlay
 * (game/HubTransitionUpdate.c/game/LevelStateUpdate.c both call it with
 * their own g_screenFadeOverlay global when its dirty byte at +0 is
 * set - the ONLY confirmed argument at every call site, safe to type as
 * ScreenFadeOverlay*). */
void DrawScreenFadeOverlay(ScreenFadeOverlay *overlay);

/* Grows overlay->elapsed toward overlay->duration by delta while
 * overlay->kind is 1 or 2 - see game/ScreenFadeOverlay.c's own doc
 * comment. Every real call site project-wide passes &g_screenFadeOverlay. */
void AdvanceScreenFadeOverlay(ScreenFadeOverlay *overlay, f32 delta);

#endif
