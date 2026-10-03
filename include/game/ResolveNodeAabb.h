#ifndef _GAME_FN_8012C5C4
#define _GAME_FN_8012C5C4

#include <dolphin/types.h>
#include <dolphin/mtx.h>

struct Actor;

void ResolveNodeAabb(struct Actor *node, Vec *outMin, Vec *outMax);

#endif
