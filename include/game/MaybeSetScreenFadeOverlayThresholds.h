#ifndef _GAME_FN_801400A0
#define _GAME_FN_801400A0

#include <dolphin/types.h>

/* Real 10-arg signature, confirmed by 3 independently-agreeing call
 * sites (game/HubTransitionAwaitSaveSlotSelectLoad.c, game/
 * OptionsLanguageSetting.c, game/LevelState.c - all via direct disasm).
 * 8th param kept void* (matching 2 of the 3 real callers verbatim; the
 * 3rd, game/LevelState.c, casts its own s32* array through it - same
 * bit pattern either way on this platform).
 *
 * game/LevelStateUpdate.c has a 4th real call site that only sets up 6
 * of these registers (r3/r4/r5/r6/f1/f2, confirmed via ground-truth
 * disasm - no r7/r8/f3/f4 setup at all) for a `mode`(kind)=2 call, the
 * SAME mode value 2 of the 10-arg callers here use - genuinely fewer
 * real args at that one call site (separate-compilation historical
 * prototype mismatch, not a bug: kept as its own local 6-arg extern,
 * not reconciled onto this header). */
void MaybeSetScreenFadeOverlayThresholds(void *overlay, s32 kind, s32 *thresholdsA, s32 *thresholdsB, s32 a, s32 b, s32 c, void *d, f32 e, f32 f);

#endif
