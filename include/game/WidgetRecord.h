#ifndef _GAME_WIDGETRECORD
#define _GAME_WIDGETRECORD

#include <dolphin/types.h>

/* The shared resource-load-record manager's own 0xD0-byte per-slot
 * record (see game/ResetResourceRecordManager.c's own extern comment for
 * the manager layout: `u8 count` header at +0, an active-record bitset
 * byte at +1, a cached resource-slot pointer at +4, `count` records
 * starting at +0x10). game/fn_800BB594.c's own per-frame driver walks
 * this same struct with a 0x10-LOWER framing (its own `record + 0xNN`
 * is this struct's own `+ (0xNN - 0x10)`) - field names below were
 * cross-confirmed against its own offsets, but its body is deliberately
 * kept on raw `u8*`+offset casts rather than this struct: converting it
 * to real `record->field` access measurably regressed its own match
 * (88->97 real word diffs against retail, same root residual, wider
 * cascade) - a real, measured codegen-shape cost of struct-field access
 * on this specific function, not just unconverted debt. Field names/
 * purposes beyond what's cross-confirmed across
 * game/AllocWidgetRecord.c/game/FreeRecordHeapBuffers.c/
 * game/ToggleRecordFlagAndTeardown.c/game/fn_800BB594.c are still
 * unconfirmed - kept as `unkNN` padding. game/AdvanceMessageTypewriter.c's
 * own `arg0` is numerically this same struct's base pointer (per
 * game/fn_800BB594.c's own `record + 0x10` call, using ITS OWN
 * 0x10-lower framing), but that function's doc comment explicitly
 * describes its own offsets as a private, unrelated sub-block - left
 * untouched/unconverted here, not proven safe to merge with this
 * struct's own field meanings. */
typedef struct WidgetRecord {
    s16 x;                    /* 0x00 */
    s16 y;                    /* 0x02 */
    u16 boxWidth;              /* 0x04 - rounded-up-to-16 pixel box width */
    u16 boxHeight;               /* 0x06 - rounded-up-to-16 pixel box height */
    f32 unk08;                     /* 0x08 - 0.0f default */
    f32 unk0C;                       /* 0x0C - 0.0f default */
    u8 cols;                           /* 0x10 - doubled column count ((cols & 0x7f) << 1) */
    u8 rows;                             /* 0x11 */
    u8 unk12[3];
    u8 slotIndex;                          /* 0x15 - this record's own bit index into the manager's own active-record bitset */
    u8 unk16[2];
    u16 measureCellWidth;                      /* 0x18 - copied from the shared GetFontAtlas(0) context */
    u16 measureCellHeight;                       /* 0x1A */
    u8 unk1C;                                      /* 0x1C - 0x10 default */
    u8 unk1D;                                        /* 0x1D - 0x10 default */
    u8 unk1E;                                          /* 0x1E - 2 default */
    u8 unk1F;                                            /* 0x1F - 0 default */
    u16 flags;                                             /* 0x20 - 0x2000 default; bits 0x20/0x1000/0x2000/0x3000/0x4000 confirmed read/written across this cluster */
    s16 typewriterDelay;                                     /* 0x22 - per-frame down-counter; once it reaches 0 (and ptr1/ptr2 are set) game/fn_800BB594.c fires the next AdvanceMessageTypewriter "reveal one more character" step; also reset to 0 whenever the phase-based (0x1000/0x2000 flags) path runs instead */
    void *buffer1;                                                /* 0x24 - GameHeapAlloc(cols*rows*8) glyph-pointer-grid buffer */
    u8 unk28[8];
    void *ptr1;                                                     /* 0x30 - gates whether game/fn_800BB594.c invokes AdvanceMessageTypewriter at all (non-NULL check, together with ptr2) */
    void *ptr2;                                                       /* 0x34 */
    s32 textureIndex;                                                   /* 0x38 - -1 sentinel ("no texture/index allocated yet") */
    u8 unk3C[0x60 - 0x3C];
    f32 phase;                                                            /* 0x60 - 0..1 typewriter-reveal phase, advanced by fn_800BB594's own `rate * dt` accumulation */
    f32 rate;                                                               /* 0x64 - 2.0f default; per-frame phase-accumulation rate multiplier */
    f32 unk68;                                                                /* 0x68 - 1.0f default */
    u32 flags2;                                                                 /* 0x6C - bit 0x1 gates freeing `buffer2`, bit 0x8 gates the `tickFn` callback */
    void *buffer2;                                                                /* 0x70 */
    s32 (*tickFn)(void *self, s32 mode, u32 dtBits);                                /* 0x74 - per-record tick callback; 3rd param is `dt` reinterpreted as a raw u32 bit pattern, not a real float */
    u8 unk78[0x7A - 0x78];
    u16 cellCount;                                                                     /* 0x7A - cols*rows */
    u8 unk7C[0xD0 - 0x7C];
} WidgetRecord; /* size 0xD0 */

#endif
