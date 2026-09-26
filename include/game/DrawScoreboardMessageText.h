#ifndef _GAME_DRAWSCOREBOARDMESSAGETEXT
#define _GAME_DRAWSCOREBOARDMESSAGETEXT

#include <dolphin/types.h>

/* One 0xC-byte row of the record's widget entry array (base +0x44, 0xC stride,
 * up to 16 entries - AppendWidgetEntry's own proven layout: `addi r7, r7, 0x44`
 * after `base + count * 0xC`). Field offsets/types from DrawScoreboardMessageText's
 * retail disasm: all three of its entry-walk loops start at the record base and
 * load +0x48/+0x49/+0x4A/+0x4C, i.e. entry +0x04/+0x05/+0x06/+0x08. */
typedef struct WidgetEntry {
    u8  pad00[4]; /* +0x00 - zeroed as one s32 on append (AppendWidgetEntry) */
    u8  flags;    /* +0x04 - bit 0: text-color select, bit 3: record row index */
    u8  kind;     /* +0x05 - 1-based row index; 0 = no quad row */
    u16 bitIndex; /* +0x06 - highlight-row bit (lhz) */
    char *text;   /* +0x08 - passed to DrawTextGlyphs */
} WidgetEntry; /* 0x0C */

/* The pad-trigger popup record DrawScoreboardMessageText draws (fn_800BF0A8
 * forwards its own arg0 here; SetupHubTransitionHintWidget installs
 * fn_800BF0A8 via InitPadTriggerPopupRecord on the same node). Offsets/types
 * from DrawScoreboardMessageText's retail disasm; cross-evidence from
 * SetupHubTransitionHintWidget's own writes noted in the pads. */
typedef struct PadTriggerPopupRecord {
    s16 posX;                       /* +0x00 - channel-matrix translation (lha) */
    s16 posY;                       /* +0x02 */
    u8  pad04[8];                   /* +0x04 */
    u8  entryCount;                 /* +0x0C - current entry count, max 16 */
    u8  flaggedCount;               /* +0x0D - entries appended with a flag (AppendWidgetEntry) */
    u8  screenKind;                 /* +0x0E - 0-11 caption selector */
    u8  pad0F;                      /* +0x0F */
    u8  pad10[4];                   /* +0x10 - setup writes -1 here */
    s32 colorA;                     /* +0x14 - 0x9DBDC1FF at setup */
    u8  pad18[4];                   /* +0x18 - setup writes -1 here */
    s32 colorB;                     /* +0x1C - 0x1E6173FF at setup */
    u8  pad20[0x24];                /* +0x20 - 0x28 u16 flags / 0x34 s16 / 0x40 u32 per SetupHubTransitionHintWidget */
    WidgetEntry entries[16];        /* +0x44 - 0xC stride */
} PadTriggerPopupRecord; /* 0xD4 */

s32 DrawScoreboardMessageText(PadTriggerPopupRecord *arg0, s32 arg1);

#endif
