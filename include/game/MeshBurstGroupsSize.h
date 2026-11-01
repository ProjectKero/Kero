#ifndef GAME_MESHBURSTGROUPSSIZE_H
#define GAME_MESHBURSTGROUPSSIZE_H

#include <dolphin/types.h>
#include "game/Actor.h"

struct Actor;

/* The bytes of MeshBurstGroups a mesh burst of `source`'s shape needs. */
s32 MeshBurstGroupsSize(struct Actor *source);

#endif
