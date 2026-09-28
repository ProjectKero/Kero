/*
 * MemoryCardConfigContext - the shared context object passed as arg0 to the
 * Memory Card Manager widget's config-handler table entries (the 13-entry
 * .data:0x8016F000 table, dispatched by the 18-phase widget fn_8009A02C).
 *
 * One object is shared by all of the table's handler functions:
 *   fn_8009B51C fn_8009B638 fn_8009B8C4 fn_8009BC80 fn_8009BF64 fn_8009C1A4
 *   fn_8009C48C  (and the others in the table).
 *
 * Layout is the union of every raw byte offset those handlers read/write
 * (verified against each handler's retail disasm load/store widths). Fields
 * are named only where the handlers' own code/comments give evidence; the
 * rest keep their offset in the name. The whole object is the 0x2E39E0-byte
 * save-screen blob InitSaveScreenState allocates; it ends with the image of
 * the Memory Card save file (cardFile).
 */
#ifndef GAME_MEMORYCARD_CONFIG_CONTEXT_H
#define GAME_MEMORYCARD_CONFIG_CONTEXT_H

#include <dolphin/types.h>
#include "game/PadTriggerPopup.h"
#include "game/WidgetRecord.h"
#include <dolphin/card.h>

/* The Memory Card save file as written to the card: CARDStat.commentAddr is
 * 0 and iconAddr SAVE_CARD_FILE_ICON_ADDR (see PrepareSaveCardFile), and the
 * whole image is MemoryCardConfigContext.fileLength (0x4000) bytes. */
#define SAVE_CARD_FILE_ICON_ADDR 0x40 /* file offset of bannerIcons */

typedef struct SaveCardFile {
    char comment[0x40];      /* +0x0000 - game name + file comment, per language */
    u8 bannerIcons[0x3800];  /* +0x0040 - banner and icon images */
    u8 saveData[0x418];      /* +0x3840 - checksummed copy of g_saveDataBuffer */
    u8 pad3C58[0x4000 - 0x3C58];
} SaveCardFile;

typedef struct MemoryCardConfigContext {
    u8  pad0;              /* +0x00 */
    u8  unk01;             /* +0x01 */
    u8  unk02;             /* +0x02 - incremented once, == 0 guards first run */
    u8  selectedSlot;      /* +0x03 - 0-3 slot cursor, cycled by the d-pad */
    s32 flags;             /* +0x04 - bit flags (0xB/4/0x10000/0x40000/0x80000/0x100000) */
    u8  pad08[8];          /* +0x08..0x0F */
    WidgetRecord *widget;  /* +0x10 - the shared message box */
    PadTriggerPopupRecord *popup; /* +0x14 */
    u8  pad18[0x48];       /* +0x18..0x5F */
    u8  unk60;             /* +0x60 - "slot already initialized" guard */
    u8  pad61[2];          /* +0x61..0x62 */
    s8  unk63;             /* +0x63 - busy/cancel status, set to 1/0 */
    u8  pad64[4];          /* +0x64..0x67 */
    u8  mode;              /* +0x68 - 1/2/3 mode byte */
    u8  pad69;             /* +0x69 */
    u8  firstTouch;        /* +0x6A - "first time any slot is touched" flag */
    u8  unk6B;             /* +0x6B */
    u8  pad6C;             /* +0x6C */
    s8  unk6D;             /* +0x6D */
    s8  unk6E;             /* +0x6E */
    s8  unk6F;             /* +0x6F */
    u8  unk70;             /* +0x70 - pending config-write flag */
    s8  unk71;             /* +0x71 - card write outcome: 1 done, 2 failed */
    s16 subState;          /* +0x72 - 1/4/5/6/7 sub-state, switched on */
    s32 fileLength;        /* +0x74 - save file size (0x4000), CARDStat.length */
    s32 unk78;             /* +0x78 */
    s32 unk7C;             /* +0x7C - CARDProbeEx out[0] */
    u8  pad80[4];          /* +0x80..0x83 */
    s32 unk84;             /* +0x84 - CARDProbeEx out[1] */
    u8  pad88[4];          /* +0x88..0x8B */
    u32 crcTable[256];     /* +0x8C - CRC-32 table built by MakeCrc32Table */
    u8  pad48C[0x14];      /* +0x48C..0x49F */
    CARDStat cardStat;     /* +0x4A0 - the save file's card status */
    u8  pad50C[0x2DF9E0 - 0x50C]; /* ends with the card worker thread's 0x1000-byte
                                   * stack, which grows down from cardFile
                                   * (StartCardWorkerThread) */
    SaveCardFile cardFile; /* +0x2DF9E0 */
} MemoryCardConfigContext; /* 0x2E39E0 bytes */

#endif
