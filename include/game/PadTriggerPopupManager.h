#ifndef GAME_PADTRIGGERPOPUPMANAGER_H
#define GAME_PADTRIGGERPOPUPMANAGER_H

#include <dolphin/types.h>

/* One pad-trigger/popup record; game/fn_800BC168.c documents the rest of
 * the layout. */
typedef struct PadTriggerPopupRecord {
    u8 unk00[0xF];
    u8 kind;        /* 0x0F: index into the popup draw-function table */
    u8 unk10[0x20 - 0x10];
    f32 openness;   /* 0x20: 0 closed .. 1 fully open */
    u8 unk24[0x104 - 0x24];
} PadTriggerPopupRecord; /* size 0x104 */

/* The pad-trigger/popup record manager, allocated and replaced by
 * ResetPadTriggerRecordManager. */
typedef struct PadTriggerPopupManager {
    u8 count;                           /* 0x00 */
    u8 activeMask;                      /* 0x01: bit i set while records[i] is in use */
    u8 pad02[2];
    PadTriggerPopupRecord records[1];   /* 0x04: really `count` records */
} PadTriggerPopupManager;

extern PadTriggerPopupManager *g_padTriggerPopupManager;

void DrawActivePadTriggerPopupRecords(void);

#endif
