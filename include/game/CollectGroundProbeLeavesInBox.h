#ifndef _GAME_COLLECTGROUNDPROBELEAVESINBOX
#define _GAME_COLLECTGROUNDPROBELEAVESINBOX

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/GroundProbeTreeNode.h"

void CollectGroundProbeLeavesInBox(GroundProbeTreeNode **children, Vec *box, GroundProbeTreeNode **listHead);

#endif
