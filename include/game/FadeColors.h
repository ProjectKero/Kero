#ifndef GAME_FADECOLORS_H
#define GAME_FADECOLORS_H

#include "game/Color4f.h"

/* .rodata start/end color constants for g_screenFadeOverlay fades (see
 * game/SetScreenFadeOverlayThresholds.h), all opaque {0,0,0,1} or
 * transparent {0,0,0,0} black. Each screen has its own pair, defined in
 * game/sweep_data/sweep_data_80143640.c.
 *
 * These are almost certainly MWCC's pooled initializer data for local
 * `Color4f c = {0.0f, 0.0f, 0.0f, 1.0f};` declarations rather than named
 * globals in the original source: game/MaybeRunHubTransitionLoadSequence.c
 * written with local initializers reproduces retail's single pooled-.rodata
 * base register and exact stack frame. Callers still copy from these named
 * symbols because that matches the relocation names in retail's split
 * objects. */
extern Color4f kFadeColorBlackOpaque;
extern Color4f kFadeColorBlackTransparent;
extern Color4f kFadeColorOpaqueBlack;
extern Color4f kFadeColorTransparentBlack;
extern Color4f lbl_801436A0;

/* lbl_801436B0 runs past its opaque-black color into the hub load
 * sequence's per-step wait times (game/MaybeRunHubTransitionLoadSequence.c
 * reaches them at +0x10 off the same pooled base), so it's one 0x20-byte
 * object rather than a bare Color4f. */
typedef struct HubFadeColorAndWaits {
    Color4f color;          /* +0x00 - opaque black */
    f32 waitSeconds[3];     /* +0x10 - {5, 5, 5} */
    u8 pad1C[4];            /* +0x1C - zero */
} HubFadeColorAndWaits;

extern HubFadeColorAndWaits lbl_801436B0;
extern Color4f lbl_80149EE0;
extern Color4f lbl_80149EF0;
extern Color4f lbl_8014A290;
extern Color4f lbl_8014A2A0;
extern Color4f kFadeColorBlackOpaqueScorecard;
extern Color4f kFadeColorBlackTransparentScorecard;
extern Color4f lbl_8014A9A0;
extern Color4f lbl_8014A9B0;
extern Color4f lbl_8014A9C0;
extern Color4f lbl_8014A9D0;
extern Color4f lbl_8014A9E0;
extern Color4f lbl_8014A9F0;
extern Color4f kFadeColorBlackOpaqueStrokePlay;
extern Color4f kFadeColorBlackTransparentStrokePlay;
extern Color4f kFadeColorBlackOpaqueAttractMode;
extern Color4f kFadeColorBlackTransparentAttractMode;
extern Color4f lbl_8014C840;
extern Color4f lbl_8014C850;
extern Color4f kSaveScreenFadeInColorStart;
extern Color4f kSaveScreenFadeInColorEnd;
extern Color4f kSaveScreenFadeColorStart;
extern Color4f kSaveScreenFadeColorEnd;
extern Color4f kFadeColorBlackOpaqueVsArena;
extern Color4f kFadeColorBlackTransparentVsArena;

/* Champion mode's fade colors (.data, game/sweep_data/sweep_data_80164714.c):
 * {0,0,0,0.3} fading to transparent black. */
extern Color4f lbl_80164850;
extern Color4f lbl_80164860;

#endif
