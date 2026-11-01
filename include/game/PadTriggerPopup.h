#ifndef GAME_PADTRIGGERPOPUP_H
#define GAME_PADTRIGGERPOPUP_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Quads.h"
#include "game/TextureCacheEntry.h"
#include "game/TexBindingCache.h"
#include "game/Font.h"
#include "game/RenderPipeline.h"

/* PadTriggerPopupItem.flags */
#define PAD_TRIGGER_POPUP_ITEM_DISABLED    0x1 /* drawn in disabledColor, skipped by the cursor */

#define PAD_TRIGGER_POPUP_ITEM_UNUSED_2    0x2 /* set and cleared by the item's flag bits, never read */

#define PAD_TRIGGER_POPUP_ITEM_HIDDEN      0x4 /* not drawn or counted in visibleCount, skipped by the cursor */

#define PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED 0x8 /* the cursor's item */
/* SetPadTriggerPopupItemFlags `flagBits`: the low bits set the item flag of the same value. */
#define PAD_TRIGGER_POPUP_ITEM_SET_DISABLED               0x1
#define PAD_TRIGGER_POPUP_ITEM_SET_UNUSED_2               0x2
#define PAD_TRIGGER_POPUP_ITEM_SET_HIDDEN                 0x4
#define PAD_TRIGGER_POPUP_ITEM_SET_HIGHLIGHTED            0x8
#define PAD_TRIGGER_POPUP_ITEM_CLEAR_DISABLED_AND_HIDDEN  0x20000000
#define PAD_TRIGGER_POPUP_ITEM_CLEAR_HIGHLIGHTED          0x40000000
#define PAD_TRIGGER_POPUP_ITEM_CLEAR_UNUSED_2             0x80000000

/* PadTriggerPopupRecord.flags */
#define PAD_TRIGGER_POPUP_OPENING            0x1    /* openness rising toward 1 */
#define PAD_TRIGGER_POPUP_CLOSING            0x2    /* openness falling toward 0; the manager slot stays held */
#define PAD_TRIGGER_POPUP_SLIDE_OPENING      0x4    /* opening, drawn sliding in from slidePos */
#define PAD_TRIGGER_POPUP_SLIDE_CLOSING      0x8    /* closing, drawn sliding back to slidePos */
#define PAD_TRIGGER_POPUP_CLOSED             0x10   /* fully closed; the manager frees it */
#define PAD_TRIGGER_POPUP_UNUSED_1000        0x1000 /* never set; the cursor input below is skipped while it or ANSWERED is */
#define PAD_TRIGGER_POPUP_CANCELLABLE        0x2000 /* the cancel button answers it with -1 */
#define PAD_TRIGGER_POPUP_CLOSE_WHEN_ANSWERED 0x4000 /* closes once answered */
#define PAD_TRIGGER_POPUP_ANSWERED           0x8000 /* `result` holds the answer */

/* PadTriggerPopupRecord.flags2 */
#define PAD_TRIGGER_POPUP_OWNS_DATA          0x1  /* `data` is a heap block to free on release */
#define PAD_TRIGGER_POPUP_ALLOC_DATA         0x2  /* InitPadTriggerPopupRecord allocates `data` */
#define PAD_TRIGGER_POPUP_CALL_RELEASE       0x4  /* call `callback` with op 1 on release */
#define PAD_TRIGGER_POPUP_CALL_INPUT         0x8  /* call `callback` with op 2 before handling input */
#define PAD_TRIGGER_POPUP_CALL_DRAW          0x10 /* call `callback` with op 3 instead of the kind's draw */

/* One selectable item of a popup. */
typedef struct PadTriggerPopupItem {
    s32 unused;         /* 0x0: zeroed when added, never read */
    u8 flags;           /* 0x4: PAD_TRIGGER_POPUP_ITEM_* */
    u8 icon;            /* 0x5: 1-based icon drawn beside the row by the help popup, 0 for none */
    u16 id;             /* 0x6: reported in `result` when confirmed */
    char *text;         /* 0x8 */
} PadTriggerPopupItem; /* size 0xC */

struct PadTriggerPopupRecord;

/* A popup's owner hook. op 1: the popup is being released (flags2 0x4).
 * op 2: before it handles `arg` (pad buttons); nonzero skips the input
 * (flags2 0x8). op 3: instead of the kind's draw function, `arg` being the
 * texture from resourceSlot; nonzero means drawn (flags2 0x10). */
typedef s32 (*PadTriggerPopupCallback)(struct PadTriggerPopupRecord *record, s32 op, s32 arg);

/* One pad-trigger popup: a small menu that opens, lets the pad move a
 * highlight over its items, and reports the confirmed item's id. */
typedef struct PadTriggerPopupRecord {
    S16Vec pos;         /* 0x00: where it is drawn */
    S16Vec slidePos;    /* 0x06: during a sliding open/close (flags 0x4/0x8) it is
                         * drawn at pos + (slidePos - pos) * openness */
    u8 itemCount;       /* 0x0C */
    u8 visibleCount;    /* 0x0D: items without PAD_TRIGGER_POPUP_ITEM_HIDDEN */
    u8 style;           /* 0x0E: frame layout index */
    u8 kind;            /* 0x0F: index into the popup draw-function table */
    u32 itemColor;      /* 0x10: packed RGBA */
    u32 disabledColor;  /* 0x14 */
    u32 highlightColor; /* 0x18 */
    u32 textColor;      /* 0x1C */
    f32 openness;       /* 0x20: 0 closed .. 1 fully open */
    f32 openRate;       /* 0x24: openness change per second, applied doubled */
    u16 flags;          /* 0x28: 0x1/0x4 opening (0x4 sliding), 0x2/0x8 closing
                         * (0x8 sliding), 0x10 closed, 0x2000 cancellable,
                         * 0x4000 closes once answered, 0x8000 answered */
    u16 flags2;         /* 0x2A: 0x1 owns `data`, 0x2 allocate `data`; 0x4/0x8/0x10
                         * call `callback` with op 1/2/3 */
    void *data;         /* 0x2C: the callback's data */
    PadTriggerPopupCallback callback; /* 0x30 */
    u16 lineHeight;     /* 0x34: 0x28 in Stroke Play, else 0x20 */
    u16 font;           /* 0x36: font atlas */
    s16 result;         /* 0x38: the confirmed item's id, -1 if cancelled */
    f32 elapsed;        /* 0x3C: seconds since allocation */
    TextureCacheEntry *resourceSlot; /* 0x40: its texture, resource slot 0 by default */
    PadTriggerPopupItem items[16]; /* 0x44: `itemCount` used */
} PadTriggerPopupRecord; /* size 0x104 */

/* The popup record manager, allocated and replaced by
 * ResetPadTriggerRecordManager. */
typedef struct PadTriggerPopupManager {
    u8 count;                           /* 0x00 */
    u8 activeMask;                      /* 0x01: bit i set while records[i] is in use */
    PadTriggerPopupRecord records[1];   /* 0x04: really `count` records */
} PadTriggerPopupManager;

extern PadTriggerPopupManager *g_padTriggerPopupManager;

/* A popup style's row frame (indexed by PadTriggerPopupRecord.style): the
 * row's size and the texture rectangle drawn behind each item's text. */
typedef struct PadTriggerPopupFrame {
    f32 width;  /* 0x0 */
    f32 height; /* 0x4 */
    s16 u0;     /* 0x8 */
    s16 v0;     /* 0xA */
    s16 u1;     /* 0xC */
    s16 v1;     /* 0xE */
} PadTriggerPopupFrame;

extern PadTriggerPopupFrame g_padTriggerPopupFrames[1];

BOOL GetPadTriggerPopupResult(PadTriggerPopupRecord *record, s32 *result);

void SetPadTriggerPopupSlidePos(PadTriggerPopupRecord *record, s32 x, s32 y, s32 z);

void SetPadTriggerPopupPos(PadTriggerPopupRecord *record, s32 x, s32 y, s32 z);

void UpdatePadTriggerPopupRecord(PadTriggerPopupRecord *record, s32 buttons, f32 dt);

BOOL SetPadTriggerPopupItemFlags(PadTriggerPopupRecord *record, s32 index, u32 flagBits);

s32 AddPadTriggerPopupItem(PadTriggerPopupRecord *record, s32 id, char *text, s32 flags);

void InitPadTriggerPopupRecord(PadTriggerPopupRecord *record, PadTriggerPopupCallback callback, s32 flags2, s32 dataSize);

void ReleasePadTriggerPopupRecord(PadTriggerPopupRecord *record);

PadTriggerPopupRecord *AllocPadTriggerPopupRecord(void);

void ReleaseAllPadTriggerPopupRecords(void);

void DrawActivePadTriggerPopupRecords(void);

void UpdateActivePadTriggerPopupRecords(f32 dt, s32 buttons);

PadTriggerPopupManager *ResetPadTriggerRecordManager(s32 count);

void DrawPadTriggerPopup(PadTriggerPopupRecord *record, s32 texture, f32 openness);

void DrawTextCenteredInBox(u32 colorInt, f32 x, f32 y, f32 depth, char *text, s32 boxWidth, s32 boxHeight, s32 unused);

void DrawTextGlyphs(f32 x, f32 y, f32 scale, u32 colorInt, char *text, s32 styleId);

void DrawGlyphQuadsForAtlas(FontAtlasContext *atlas, DrawGlyphParams *params, s32 colorInt, GlyphMetric *glyphs, s32 count, f32 x, f32 y, f32 depth);

/* Entry 1 of g_padTriggerPopupDrawFns: draws nothing. */
void DrawPadTriggerPopupNone(PadTriggerPopupRecord *record, s32 texture, f32 openness);

#endif
