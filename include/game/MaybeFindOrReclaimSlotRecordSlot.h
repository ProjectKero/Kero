#ifndef GAME_MAYBEFINDORRECLAIMSLOTRECORDSLOT
#define GAME_MAYBEFINDORRECLAIMSLOTRECORDSLOT

#include <dolphin/types.h>

/* Still unclaimed (no .c definition yet). Confirmed 4-arg via game/
 * AllocAndInitSlotRecord.c's own disasm (0x80111810-0x8011184c): r3/r4/r5 freshly
 * set, r6 a boolean-normalized ((arg4 & 0x80) != 0) flag (the standard
 * `neg|or,srwi` 0/1-normalize idiom used project-wide). Return
 * sentinel-checked as a 16-bit -1. */
s32 MaybeFindOrReclaimSlotRecordSlot(u8 arg0, s32 arg1, s16 arg2, s32 arg3);

#endif
