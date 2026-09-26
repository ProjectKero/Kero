#ifndef _GAME_ALLOCWIDGETRECORD
#define _GAME_ALLOCWIDGETRECORD

#include <dolphin/types.h>
#include "game/WidgetRecord.h"

/* Real signature confirmed via ground-truth disasm - real return type is
 * a pointer (the new record), and all 4 params are read/used as full s32
 * (only `cols` is internally truncated, and only for one derived byte
 * field) - see game/AllocWidgetRecord.c's own doc comment. */
WidgetRecord *AllocWidgetRecord(s32 x, s32 y, s32 cols, s32 rows);

/* The shared resource-load-record manager: a `u8 count` header (own +0),
 * an active-record bitset byte at +1, a cached pointer at +4, and `count`
 * fixed-stride 0xD0-byte records starting at +0x10. Each record's own
 * +0x25 byte holds its bit index into the bitset. */
extern u8 *lbl_8029C188;

#endif
