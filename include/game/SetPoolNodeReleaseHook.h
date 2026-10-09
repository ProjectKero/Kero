#ifndef _GAME_SETPOOLNODERELEASEHOOK
#define _GAME_SETPOOLNODERELEASEHOOK

#include <dolphin/types.h>

/* Called with each pool node ReleasePoolNode or ReleaseAllPoolNodesInArray
 * frees, before the free. */
typedef void (*PoolNodeReleaseFunc)(void *node);

extern PoolNodeReleaseFunc g_poolNodeReleaseHook;

void SetPoolNodeReleaseHook(PoolNodeReleaseFunc hook);

#endif
