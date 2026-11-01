#ifndef _GAME_WIDGETRECORD
#define _GAME_WIDGETRECORD

#include <dolphin/types.h>
#include "game/Font.h"
#include "game/RenderPipeline.h"
#include "game/TextureCacheEntry.h"
#include "game/TexBindingCache.h"

/* One argument for a %-code in a widget's text. */
typedef union WidgetFormatArg {
    s32 i;
    u32 u;
    f32 f;
    char *str;
} WidgetFormatArg;

/* WidgetRecord.flags */
#define WIDGET_FLAG_SHADOW 1         /* draw the glyphs' drop shadow */
#define WIDGET_FLAG_HOLD 2           /* the page-break button is held: the text keeps advancing */
#define WIDGET_FLAG_HIDDEN 4         /* not drawn */
#define WIDGET_FLAG_CLOSE_AT_ONCE 0x20 /* closing frees the record at once, with no closing animation */
#define WIDGET_FLAG_TINTED 0x80      /* the glyph colour is multiplied by `tint` */
#define WIDGET_FLAG_NEW_LINE 0x200   /* a line break is pending */
#define WIDGET_FLAG_REVEAL_ALL 0x400 /* show the rest of the text at once */
#define WIDGET_FLAG_NO_BOX 0x800     /* skip the 9-slice box */
#define WIDGET_FLAG_CLOSING 0x1000   /* the box is closing; its buffers are freed when phase reaches 1 */
#define WIDGET_FLAG_OPENING 0x2000   /* the box is opening (the default) */
#define WIDGET_FLAG_WAITING 0x4000   /* the text waits for the page-break input */
#define WIDGET_FLAG_NO_WAIT 0x8000   /* the end of the text does not wait for input */

/* WidgetRecord.flags2, as passed to SetWidgetRecordTick */
#define WIDGET_TICK_OWNS_BUFFER 0x1  /* the record owns buffer2 and frees it */
#define WIDGET_TICK_ALLOC_BUFFER 0x2 /* `buffer` is a size: allocate buffer2 */
#define WIDGET_TICK_UPDATE 0x8       /* tickFn(record, 2, dt bits) may take over the update */
#define WIDGET_TICK_DRAW 0x10        /* tickFn(record, 3, 0) may draw the record */

/* One on-screen text/message box: a `cols` x `rows` glyph grid that
 * AdvanceMessageTypewriter fills over time, drawn by
 * DrawActiveWidgetRecords and ticked by UpdateActiveWidgetRecords. All
 * records live in the WidgetRecordManager pool below. */
typedef struct WidgetRecord {
    s16 x;                      /* 0x00 */
    s16 y;                      /* 0x02 */
    s16 boxWidth;               /* 0x04 - rounded up to 16 pixels */
    s16 boxHeight;              /* 0x06 - rounded up to 16 pixels */
    f32 pivotX;                 /* 0x08 - open/close scale pivot, as a fraction of boxWidth */
    f32 pivotY;                 /* 0x0C - open/close scale pivot, as a fraction of boxHeight */
    u8 cols;                    /* 0x10 - glyph grid width (twice the requested column count) */
    u8 rows;                    /* 0x11 - glyph grid height */
    u8 col;                     /* 0x12 - typewriter cursor column */
    u8 row;                     /* 0x13 - typewriter cursor row */
    u8 indentCol;               /* 0x14 - column each new line starts at (control code 0x0E sets/clears it) */
    u8 slotIndex;               /* 0x15 - this record's bit in the manager's activeMask */
    u8 pad16[2];
    s16 measureCellWidth;       /* 0x18 - copied from GetFontAtlas(0) */
    s16 measureCellHeight;      /* 0x1A */
    s8 textOffsetX;             /* 0x1C - glyph grid origin inside the box (0x10 default) */
    s8 textOffsetY;             /* 0x1D */
    u8 charsPerTick;            /* 0x1E - characters revealed per typewriter step (2 default) */
    u8 fontId;                  /* 0x1F - SetFontAtlas id for the glyphs */
    u16 flags;                  /* 0x20 - 0x2000 default */
    s16 typewriterDelay;        /* 0x22 - frames until the next typewriter step */
    GlyphTableEntry **glyphs;   /* 0x24 - rows x cols revealed glyphs, row-major */
    WidgetFormatArg *formatArgs; /* 0x28 - arguments consumed by the text's %d/%u/%c/%f/%s/%S codes */
    u16 textPos;                /* 0x2C - read position in `text` */
    u16 savedTextPos;           /* 0x2E - read position in `savedText` */
    char *text;                 /* 0x30 - text being revealed */
    char *savedText;            /* 0x34 - text to resume once `text` ends */
    u32 color;                  /* 0x38 - packed RGBA8 text color (0xFFFFFFFF default) */
    u8 pad3C[0x50 - 0x3C];
    f32 tint[4];                /* 0x50 - RGBA multiplier on `color` when flags bit 0x80 is set */
    f32 phase;                  /* 0x60 - 0..1 open/close animation progress */
    f32 rate;                   /* 0x64 - open/close speed (2.0f default) */
    f32 z;                      /* 0x68 - draw depth (1.0f default) */
    u32 flags2;                 /* 0x6C - bit 0x1: record owns buffer2; 0x8/0x10: tickFn hooks update/draw */
    void *buffer2;              /* 0x70 */
    s32 (*tickFn)(void *self, s32 mode, u32 dtBits); /* 0x74 - `dt` passed as its raw bit pattern */
    u16 charDelay;              /* 0x78 - typewriterDelay reload value after each step */
    u16 cellCount;              /* 0x7A - cols * rows */
    u32 shadowColor;            /* 0x7C - packed RGBA8 color of the glyph drop shadow (flags bit 0x1) */
    u8 pad80[2];
    u16 lineWidth;              /* 0x82 - pixel width of the current line so far */
    char formatBuf[0xD0 - 0x84]; /* 0x84 - sprintf output for the numeric/char format codes */
} WidgetRecord; /* size 0xD0 */

/* Places the widget's glyph grid at (x, y) inside its box. */
static inline void SetWidgetTextOrigin(WidgetRecord *widget, s32 x, s32 y) {
    widget->textOffsetX = x;
    widget->textOffsetY = y;
}

/* The fixed pool every WidgetRecord comes from (ResetResourceRecordManager
 * allocates it for `count` records). */
typedef struct WidgetRecordManager {
    u8 count;                /* 0x00 */
    u8 activeMask;           /* 0x01 - bit i set while records[i] is in use */
    TextureCacheEntry *resourceSlot; /* 0x04 - resource slot 0, the widget box texture */
    u8 pad08[8];             /* 0x08 */
    WidgetRecord records[1]; /* 0x10 - really `count` records */
} WidgetRecordManager;

/* Draws a record's glyphs; DrawActiveWidgetRecords picks one of
 * g_widgetGlyphDrawFns by flags bits 3-4. */
typedef void (*WidgetGlyphDrawFn)(WidgetRecord *record, FontAtlasContext *atlas);

extern WidgetGlyphDrawFn g_widgetGlyphDrawFns[4];

/* One cell of the widget box's 9-slice texture: its texel origin. */
typedef struct BoxMeshTileUV {
    s16 u;
    s16 v;
} BoxMeshTileUV;

/* The 9-slice cells, left/middle/right x top/middle/bottom. */
extern BoxMeshTileUV g_widgetBoxMeshTiles[9];

#endif
