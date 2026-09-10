#ifndef _GAME_FN_80109248
#define _GAME_FN_80109248

#include <dolphin/types.h>

/* Real 0-arg signature confirmed via game/UnlinkDebugMarkerEventNode.c's
 * own TRUE 100% call site (fn_80109248() with zero args, right after a
 * `*(n+0x3C) != -1` guard test - not a register-residency coincidence,
 * since this whole caller is independently byte-exact). dsp/fn_80104F48.c/
 * dsp/fn_80105FEC.c/dsp/fn_8011A770.c all pass an extra dead s32 argument
 * at their own call sites instead - a real historical arg-count mismatch
 * from separate compilation (same class as Nop_800AA830/fn_80086658's
 * already-documented extra-dead-arg cases elsewhere in this project), not
 * yet independently decompiled to confirm the callee body. */
void fn_80109248(void);

#endif
