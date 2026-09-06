#ifndef _GAME_BUILDNODELOCALTOWORLDMTX
#define _GAME_BUILDNODELOCALTOWORLDMTX

#include <dolphin/types.h>

/* Builds a CollisionNode's own local-to-world (forward) transform Mtx44 -
 * see game/BuildNodeLocalToWorldMtx.c's own doc comment. Shared by 4 real
 * callers that used to each hand-copy their own separate extern for it. */
void BuildNodeLocalToWorldMtx(void *outMtx, void *node);

#endif
