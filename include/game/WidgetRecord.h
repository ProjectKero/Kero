#ifndef _GAME_WIDGETRECORD
#define _GAME_WIDGETRECORD

#include <dolphin/types.h>

/* One on-screen text/message box: a `cols` x `rows` glyph grid that
 * AdvanceMessageTypewriter fills over time, drawn by
 * DrawActiveWidgetRecords and ticked by UpdateActiveWidgetRecords. All
 * records live in the WidgetRecordManager pool below. */
typedef struct WidgetRecord {
    s16 x;                    /* 0x00 */
    s16 y;                    /* 0x02 */
    s16 boxWidth;              /* 0x04 - rounded-up-to-16 pixel box width */
    s16 boxHeight;               /* 0x06 - rounded-up-to-16 pixel box height */
    f32 pivotX;                    /* 0x08 - scale pivot as a fraction of boxWidth (0.0f default) */
    f32 pivotY;                      /* 0x0C - scale pivot as a fraction of boxHeight (0.0f default) */
    u8 cols;                           /* 0x10 - doubled column count ((cols & 0x7f) << 1) */
    u8 rows;                             /* 0x11 */
    u8 unk12[3];
    u8 slotIndex;                          /* 0x15 - this record's own bit index into the manager's own active-record bitset */
    u8 unk16[2];
    s16 measureCellWidth;                      /* 0x18 - copied from the shared GetFontAtlas(0) context */
    s16 measureCellHeight;                       /* 0x1A */
    u8 unk1C;                                      /* 0x1C - 0x10 default */
    u8 unk1D;                                        /* 0x1D - 0x10 default */
    u8 unk1E;                                          /* 0x1E - 2 default */
    u8 fontId;                                           /* 0x1F - SetFontAtlas id used when drawing the glyphs (0 default) */
    u16 flags;                                             /* 0x20 - 0x2000 default; bits 0x20/0x1000/0x2000/0x3000/0x4000 confirmed read/written across this cluster */
    s16 typewriterDelay;                                     /* 0x22 - per-frame down-counter; once it reaches 0 (and ptr1/ptr2 are set) game/UpdateActiveWidgetRecords.c fires the next AdvanceMessageTypewriter "reveal one more character" step; also reset to 0 whenever the phase-based (0x1000/0x2000 flags) path runs instead */
    void *buffer1;                                                /* 0x24 - GameHeapAlloc(cols*rows*8) glyph-pointer-grid buffer */
    u8 unk28[8];
    void *ptr1;                                                     /* 0x30 - gates whether game/UpdateActiveWidgetRecords.c invokes AdvanceMessageTypewriter at all (non-NULL check, together with ptr2) */
    void *ptr2;                                                       /* 0x34 */
    u32 color;                                                          /* 0x38 - packed RGBA8 text color, fed to TEV_COLOR2 by the glyph draws (0xFFFFFFFF default) */
    u8 unk3C[0x60 - 0x3C];
    f32 phase;                                                            /* 0x60 - 0..1 typewriter-reveal phase, advanced by UpdateActiveWidgetRecords's own `rate * dt` accumulation */
    f32 rate;                                                               /* 0x64 - 2.0f default; per-frame phase-accumulation rate multiplier */
    f32 z;                                                                    /* 0x68 - draw depth (1.0f default) */
    u32 flags2;                                                                 /* 0x6C - bit 0x1 gates freeing `buffer2`, bit 0x8 gates the `tickFn` callback */
    void *buffer2;                                                                /* 0x70 */
    s32 (*tickFn)(void *self, s32 mode, u32 dtBits);                                /* 0x74 - per-record tick callback; 3rd param is `dt` reinterpreted as a raw u32 bit pattern, not a real float */
    u8 unk78[0x7A - 0x78];
    u16 cellCount;                                                                     /* 0x7A - cols*rows */
    u8 unk7C[0xD0 - 0x7C];
} WidgetRecord; /* size 0xD0 */

/* The fixed pool every WidgetRecord comes from (ResetResourceRecordManager
 * allocates it for `count` records). */
typedef struct WidgetRecordManager {
    u8 count;                /* 0x00 */
    u8 activeMask;           /* 0x01 - bit i set while records[i] is in use */
    u8 pad02[2];             /* 0x02 */
    s32 *resourceSlot;       /* 0x04 - fn_800B9B10(0)'s 0xC-byte slot; +4 is -1 until loaded */
    u8 pad08[8];             /* 0x08 */
    WidgetRecord records[1]; /* 0x10 - really `count` records */
} WidgetRecordManager;

#endif
