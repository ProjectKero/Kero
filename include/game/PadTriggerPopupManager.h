#ifndef GAME_PADTRIGGERPOPUPMANAGER_H
#define GAME_PADTRIGGERPOPUPMANAGER_H

#include <dolphin/types.h>

/* One selectable item of a popup. */
typedef struct PadTriggerPopupItem {
    u8 unk0[4];
    u8 flags;           /* 0x4: 0x1/0x4 disabled, 0x8 highlighted */
    u8 unk5;
    u16 id;             /* 0x6: reported in `result` when confirmed */
    u8 unk8[4];
} PadTriggerPopupItem; /* size 0xC */

struct PadTriggerPopupRecord;

/* Called with op 2 before a popup handles input; nonzero skips it. */
typedef s32 (*PadTriggerPopupCallback)(struct PadTriggerPopupRecord *record, s32 op, s32 buttons);

/* One pad-trigger popup: a small menu that opens, lets the pad move a
 * highlight over its items, and reports the confirmed item's id. */
typedef struct PadTriggerPopupRecord {
    u8 unk00[0xC];
    u8 itemCount;       /* 0x0C */
    u8 unk0D[2];
    u8 kind;            /* 0x0F: index into the popup draw-function table */
    u32 colors[2];      /* 0x10: packed RGBA */
    s32 unk18;          /* 0x18: -1 when allocated */
    s32 unk1C;          /* 0x1C: -1 when allocated */
    f32 openness;       /* 0x20: 0 closed .. 1 fully open */
    f32 openRate;       /* 0x24: openness change per second, applied doubled */
    u16 flags;          /* 0x28: 0x1/0x4 opening, 0x2/0x8 closing, 0x10 closed,
                         * 0x2000 cancellable, 0x8000 answered */
    u16 flags2;         /* 0x2A: 0x8 calls `callback` */
    u8 unk2C[4];
    PadTriggerPopupCallback callback; /* 0x30 */
    u16 unk34;          /* 0x34: 0x28 in Stroke Play, else 0x20 */
    u16 unk36;          /* 0x36 */
    s16 result;         /* 0x38: the confirmed item's id, -1 if cancelled */
    u8 unk3A[2];
    f32 elapsed;        /* 0x3C: seconds since allocation */
    u8 *resourceSlot;   /* 0x40: fn_800B9B10(0)'s slot */
    PadTriggerPopupItem items[16]; /* 0x44: `itemCount` used */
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
