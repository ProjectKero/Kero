#ifndef GAME_GROUNDHEIGHTPROBES_H
#define GAME_GROUNDHEIGHTPROBES_H

#include <dolphin/types.h>
#include "game/GroundProbe.h"
#include "game/Actor.h"

s32 ProbeNodeGroundHeight(GroundProbe *probe);

/* Probes the surfaces above and below `probe->pos`; returns a bit mask of
 * which were found (1 = floor, 2 = ceiling) and fills the matching fields.
 * (Retail's call sites also load a couple of leftover registers before the
 * call - they are copies of `pos` into the probe, not arguments.) */
s32 FindFirstGroundHit(GroundProbe *probe);

s32 FindSurfacesAboveAndBelow(GroundProbe *probe);
s32 GetNodePrimitiveTextureId(Actor *node, s32 index);

#endif
