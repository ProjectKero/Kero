#ifndef _GAME_SWEEP_DATA_SWEEP_DATA_8019BA38
#define _GAME_SWEEP_DATA_SWEEP_DATA_8019BA38

#include <dolphin/types.h>

typedef struct {
    f32 rangeLo;     /* 0x00 */
    f32 rangeHi;     /* 0x04 */
    u8  unk08[0x10]; /* 0x08 - byte-for-byte zero in every record of every table in this file (verified, no exceptions) */
    s32 recordId;    /* 0x18 - always one of exactly {0,5,10,18,22,30,35,40,60,65} project-wide, strictly non-decreasing within a table */
    s32 enabled;     /* 0x1C - always 0 or 1 */
    u8  unk20[0xC];  /* 0x20 - byte-for-byte zero in every record of every table in this file (verified, no exceptions) */
} SweepRangeEntry; /* sizeof == 0x2C (44); every blob below is an exact multiple of this size (7, 8, 9, or 10 records), no leftover bytes, ever */

extern SweepRangeEntry lbl_8019F298[];

#endif /* _GAME_SWEEP_DATA_SWEEP_DATA_8019BA38 */
