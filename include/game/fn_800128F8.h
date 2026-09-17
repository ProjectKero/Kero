#ifndef _GAME_FN_800128F8
#define _GAME_FN_800128F8

#include <dolphin/types.h>

/* Confirmed via ground-truth disasm: 2 args (actor,obj), no meaningful
 * return - every real call site (5 across this ground/ledge-probe
 * cluster) discards the result and the body never sets r3/f1 for a
 * return before any of its `blr` paths. */
void fn_800128F8(void *actor, void *obj);

#endif
