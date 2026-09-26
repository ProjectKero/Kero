#ifndef GAME_PADTRIGGERPOPUPMANAGER_H
#define GAME_PADTRIGGERPOPUPMANAGER_H

#include <dolphin/types.h>

/* The pad-trigger/popup record manager: a 4-byte header (record count byte
 * at +0, active-slot bitmask byte at +1) followed by up to 8 fixed-stride
 * 0x104-byte records, the first at +4. Allocated and replaced by
 * ResetPadTriggerRecordManager; game/fn_800BC168.c documents the record
 * layout. */
extern void *g_padTriggerPopupManager;

void DrawActivePadTriggerPopupRecords(void);

#endif
