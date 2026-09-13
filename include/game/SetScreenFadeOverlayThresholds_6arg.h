#ifndef GAME_FN_801400A0_6ARG
#define GAME_FN_801400A0_6ARG

#include <dolphin/types.h>
#include "game/ScreenFadeOverlay.h"

/* Reduced 6-register call shape of the SAME real function as
 * SetScreenFadeOverlayThresholds.h (0x801400A0) - see that header's own
 * note. `colorStart`/`colorEnd` (previously misnamed thresholdsA/
 * thresholdsB) are RGBA color endpoints, not thresholds/rects - see
 * kero_lbl_80262520_grow_widget_mechanism memory. */
void SetScreenFadeOverlayThresholds_6arg(ScreenFadeOverlay *overlay, s32 kind, void *colorStart, void *colorEnd, f32 e, f32 f);

#endif
