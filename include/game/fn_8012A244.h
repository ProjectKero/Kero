#ifndef _GAME_FN_8012A244
#define _GAME_FN_8012A244

#include <dolphin/types.h>

/* Re-derives a node's transform matrix (outMtx) - not yet independently
 * decompiled; shared by 4 real callers that used to each hand-copy their
 * own separate extern for it. */
void fn_8012A244(void *outMtx, void *node);

#endif
