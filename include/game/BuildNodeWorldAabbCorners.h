#ifndef _GAME_BUILDNODEWORLDAABBCORNERS
#define _GAME_BUILDNODEWORLDAABBCORNERS

#include <dolphin/types.h>

/* Produces the 8 world-space corners of a CollisionNode's own local AABB -
 * see game/BuildNodeWorldAabbCorners.c's own doc comment. Shared by 2 real
 * callers that used to each hand-copy their own separate extern for it. */
void BuildNodeWorldAabbCorners(void *out, void *node, void *scratch);

#endif
