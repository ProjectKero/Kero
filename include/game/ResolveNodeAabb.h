#ifndef GAME_RESOLVENODEAABB_H
#define GAME_RESOLVENODEAABB_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

struct Actor;

void ResolveNodeAabb(struct Actor *node, Vec *outMin, Vec *outMax);

#endif
