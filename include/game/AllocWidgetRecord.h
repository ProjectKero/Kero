#ifndef _GAME_ALLOCWIDGETRECORD
#define _GAME_ALLOCWIDGETRECORD

#include <dolphin/types.h>
#include "game/WidgetRecord.h"

/* Real signature confirmed via ground-truth disasm - real return type is
 * a pointer (the new record), and all 4 params are read/used as full s32
 * (only `cols` is internally truncated, and only for one derived byte
 * field) - see game/AllocWidgetRecord.c's own doc comment. */
WidgetRecord *AllocWidgetRecord(s32 x, s32 y, s32 cols, s32 rows);

extern WidgetRecordManager *g_widgetRecordManager;

#endif
