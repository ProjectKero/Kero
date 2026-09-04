#ifndef _GAME_FN_8012A03C
#define _GAME_FN_8012A03C

#include <dolphin/types.h>

/* Builds a matrix (outMtx) from a node/point (a) - not yet independently
 * decompiled; shared by 8 real callers that used to each hand-copy their
 * own separate extern for it. */
void fn_8012A03C(void *outMtx, void *a);

#endif
