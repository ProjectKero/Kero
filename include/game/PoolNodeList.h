#ifndef GAME_POOLNODELIST_H
#define GAME_POOLNODELIST_H

#include <dolphin/types.h>

void MaybeUnlinkPoolNode(void *node);
void LinkPoolNode(void *owner, void *node);

#endif
