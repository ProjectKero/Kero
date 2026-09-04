#ifndef _GAME_FN_80140A30
#define _GAME_FN_80140A30

#include <dolphin/types.h>

/* Real 2-arg, f32-returning signature confirmed via ground-truth disasm
 * at game/InterpolateEasedValue.c's own call site (matches m2c's
 * translation exactly - f2 loaded once and left untouched while f1 is
 * separately computed, so both survive to the call). Still auto-blob
 * passthrough, not independently landed itself - likely an easing/curve
 * function given the 2-float signature. */
f32 fn_80140A30(f32 a, f32 b);

#endif
