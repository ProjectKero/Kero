#ifndef _GAME_FN_800851E0
#define _GAME_FN_800851E0

#include <dolphin/types.h>

/* Still fully unclaimed - real signature inferred from its 2 call sites
 * (game/fn_800530D8.c/game/fn_80053310.c, both agree): a per-table-entry
 * setter taking the owning record, the table entry pointer (from
 * g_scene's own +0x4c array, indexed by the record's own +0x14 * 8),
 * and a plain float value; return value unused at both sites. */
void fn_800851E0(void *record, void *tableEntry, f32 value);

#endif
