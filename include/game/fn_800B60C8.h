#ifndef GAME_FN_800B60C8
#define GAME_FN_800B60C8

#include <dolphin/types.h>
#include "game/SweepQuery.h"

/* Fills query->hits with the nodes whose bounds overlap the query box; returns
 * whether there are any. */
s32 fn_800B60C8(SweepQuery *query);

#endif
