#ifndef _GAME_FN_800AFFB4
#define _GAME_FN_800AFFB4

#include <dolphin/types.h>
#include "game/GroundProbe.h"

/* Probes the surfaces above and below `probe->pos`; returns a bit mask of
 * which were found (1 = floor, 2 = ceiling) and fills the matching fields.
 * (Retail's call sites also load a couple of leftover registers before the
 * call - they are copies of `pos` into the probe, not arguments.) */
s32 FindFirstGroundHit(GroundProbe *probe);

#endif
