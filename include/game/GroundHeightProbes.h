#ifndef GAME_GROUNDHEIGHTPROBES_H
#define GAME_GROUNDHEIGHTPROBES_H

#include <dolphin/types.h>
#include "game/GroundProbe.h"
#include "game/Actor.h"

s32 ProbeNodeGroundHeight(GroundProbe *probe);

/* Probes for the first surface under or over `probe->pos`; returns a bit
 * mask of what was found (1 = floor, 2 = ceiling) and fills the matching
 * field. */
s32 FindFirstGroundHit(GroundProbe *probe);

s32 FindSurfacesAboveAndBelow(GroundProbe *probe);
s32 GetNodePrimitiveTextureId(Actor *node, s32 index);

#endif
