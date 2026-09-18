#ifndef _GAME_FN_800BEC88
#define _GAME_FN_800BEC88

#include <dolphin/types.h>

/* Real 1-arg signature confirmed via its own landed body (game/sweep/
 * sweep_800BEC88.c - reads/writes several fields of arg0) and via
 * ground-truth disasm at every real caller (each loads a context
 * pointer into r3 for its own preceding NULL-gate check, then leaves
 * it resident for this exact `bl` rather than reloading it) - this
 * header's previous 0-arg declaration was stale/wrong and every real
 * caller using it was silently dropping the argument. */
void fn_800BEC88(void *arg0);

#endif
