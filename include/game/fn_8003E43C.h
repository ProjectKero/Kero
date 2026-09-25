#ifndef GAME_FN_8003E43C_H
#define GAME_FN_8003E43C_H

#include <dolphin/types.h>

/* 2nd param is a real, confirmed DEAD argument - ground-truth disasm
 * shows the real function body never reads r4 at all. Kept in the
 * signature to match every real call site project-wide without an
 * unrelated caller-side change; see this function's own .c file for
 * the full writeup. */
s32 fn_8003E43C(void *ctx, void *unused);

#endif
