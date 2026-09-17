#ifndef GAME_FN_80113148
#define GAME_FN_80113148

#include <dolphin/types.h>

/* Real return type confirmed via this function's OWN disasm (ground truth,
 * not just the caller side): its epilogue does a real `mr r3, r5` before
 * `blr`, so it genuinely returns a value (0 if the per-node cleanup
 * callback fired at least once while draining the chain, else -1) - not
 * `void` as an earlier caller-side-only guess (src/dsp/
 * MaybeDeactivateSoundObject.c's own local extern, now fixed to use this
 * header) had assumed. Every known caller currently discards the result,
 * which compiles identically either way. */
s32 fn_80113148(s32 arg0);

#endif
