#ifndef GAME_PADTRIGGERPOPUPMANAGER_H
#define GAME_PADTRIGGERPOPUPMANAGER_H

#include <dolphin/types.h>

/* One pad-trigger/popup record; game/fn_800BC168.c documents the rest of
 * the layout. */
typedef struct PadTriggerPopupRecord {
    u8 unk00[0xC];
    u8 itemCount;       /* 0x0C */
    u8 unk0D[2];
    u8 kind;            /* 0x0F: index into the popup draw-function table */
    u32 colors[2];      /* 0x10: packed RGBA */
    s32 unk18;          /* 0x18: -1 when allocated */
    s32 unk1C;          /* 0x1C: -1 when allocated */
    f32 openness;       /* 0x20: 0 closed .. 1 fully open */
    f32 openRate;       /* 0x24: openness change per second, halved */
    u16 flags;          /* 0x28: 0x1/0x4 opening, 0x2/0x8 closing, 0x10 closed */
    u8 unk2A[0x34 - 0x2A];
    u16 unk34;          /* 0x34: 0x28 in Stroke Play, else 0x20 */
    u16 unk36;          /* 0x36 */
    u8 unk38[0x40 - 0x38];
    u8 *resourceSlot;   /* 0x40: fn_800B9B10(0)'s slot */
    u8 unk44[0x104 - 0x44];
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
