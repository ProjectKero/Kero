#ifndef _GAME_BUILDNODEWORLDAABBCORNERS
#define _GAME_BUILDNODEWORLDAABBCORNERS

#include <dolphin/types.h>
#include <dolphin/mtx.h>

struct Actor;

/* Produces the 8 world-space corners of a Actor's own local AABB -
 * see game/BuildNodeWorldAabbCorners.c's own doc comment. Shared by 2 real
 * callers that used to each hand-copy their own separate extern for it. */
void BuildNodeWorldAabbCorners(Vec *out, struct Actor *node, void *scratch);

#endif
