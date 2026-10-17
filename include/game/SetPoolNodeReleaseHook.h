#ifndef _GAME_SETPOOLNODERELEASEHOOK
#define _GAME_SETPOOLNODERELEASEHOOK

/* Called with each pool node ReleaseActor or ReleaseAllPoolNodesInArray
 * frees, before the free. */
typedef void (*PoolNodeReleaseFunc)(void *node);

extern PoolNodeReleaseFunc g_poolNodeReleaseHook;

void SetPoolNodeReleaseHook(PoolNodeReleaseFunc hook);

#endif
