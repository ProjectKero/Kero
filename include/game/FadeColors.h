#ifndef GAME_FADECOLORS_H
#define GAME_FADECOLORS_H

#include "game/Color4f.h"

/* .rodata start/end color constants for g_screenFadeOverlay fades (see
 * game/SetScreenFadeOverlayThresholds.h), all opaque {0,0,0,1} or
 * transparent {0,0,0,0} black. Each screen has its own pair, defined in
 * game/sweep_data/sweep_data_80143640.c.
 *
 * These are MWCC's pooled initializer data for local
 * `Color4f c = {0.0f, 0.0f, 0.0f, 1.0f};` declarations rather than named
 * globals in the original source: RunFrontEndLoadSequence (game/FrontEnd.c)
 * written with local initializers in two inline fade helpers reproduces
 * retail's pool exactly. Other callers still copy from these named symbols
 * because that matches the relocation names in retail's split objects. */
extern Color4f kFadeColorBlackOpaque;

extern Color4f kFadeColorBlackTransparent;

extern Color4f kFadeColorOpaqueBlack;

extern Color4f kFadeColorTransparentBlack;

extern Color4f kFrontEndFadeColorStart;

/* kFrontEndFadeColorEndAndWaits runs past its opaque-black color into the boot load
 * sequence's per-step wait times (RunFrontEndLoadSequence reaches them
 * at +0x10 off the same pooled base), so it's one 0x20-byte object rather
 * than a bare Color4f. */
typedef struct FrontEndFadeColorAndWaits {
    Color4f color;          /* +0x00 - opaque black */
    f32 waitSeconds[3];     /* +0x10 - {5, 5, 5} */
    u8 pad1C[4];            /* +0x1C - zero */
} FrontEndFadeColorAndWaits;

extern FrontEndFadeColorAndWaits kFrontEndFadeColorEndAndWaits;

#endif
