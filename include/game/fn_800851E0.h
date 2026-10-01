#ifndef _GAME_FN_800851E0
#define _GAME_FN_800851E0

#include <dolphin/types.h>

/* A per-table-entry setter taking the owning record, the table entry
 * pointer (from g_scene's own +0x4c array, indexed by the record's own
 * +0x14 * 8), the record's own +0x54 index (both callers load it) and a
 * plain float value; return value unused at both sites. Still unclaimed. */
void fn_800851E0(void *record, void *tableEntry, s32 index, f32 value);

#endif
