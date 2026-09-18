#ifndef _GAME_SETSCREENFADEOVERLAYTHRESHOLDS
#define _GAME_SETSCREENFADEOVERLAYTHRESHOLDS

#include <dolphin/types.h>
#include "game/ScreenFadeOverlay.h"

/* Real 10-arg signature, confirmed by 3 independently-agreeing call
 * sites (game/HubTransitionAwaitSaveSlotSelectLoad.c, game/
 * OptionsLanguageSetting.c, game/LevelState.c - all via direct disasm).
 * 8th param kept void* (matching 2 of the 3 real callers verbatim; the
 * 3rd, game/LevelState.c, casts its own s32* array through it - same
 * bit pattern either way on this platform). `overlay` is always the
 * shared g_screenFadeOverlay global at every confirmed call site - safe
 * to type as ScreenFadeOverlay* (see game/ScreenFadeOverlay.h).
 * `colorStart`/`colorEnd` (previously misnamed thresholdsA/thresholdsB)
 * are RGBA color endpoints, not thresholds/rects - see
 * kero_lbl_80262520_grow_widget_mechanism memory.
 *
 * game/LevelStateUpdate.c has a 4th real call site that only sets up 6
 * of these registers (r3/r4/r5/r6/f1/f2, confirmed via ground-truth
 * disasm - no r7/r8/f3/f4 setup at all) for a `mode`(kind)=2 call, the
 * SAME mode value 2 of the 10-arg callers here use - genuinely fewer
 * real args at that one call site (separate-compilation historical
 * prototype mismatch, not a bug: kept as its own local 6-arg extern,
 * not reconciled onto this header). */
void SetScreenFadeOverlayThresholds(ScreenFadeOverlay *overlay, s32 kind, s32 *colorStart, s32 *colorEnd, s32 a, s32 b, s32 c, void *d, f32 e, f32 f);

#endif
