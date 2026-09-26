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
extern SweepRangeEntry lbl_8019F424[];
extern SweepRangeEntry lbl_8019F584[];
extern SweepRangeEntry lbl_8019F6E4[];
extern SweepRangeEntry lbl_8019F844[];
extern SweepRangeEntry lbl_8019F9A4[];
extern SweepRangeEntry lbl_8019FB5C[];
extern SweepRangeEntry lbl_801A12E8[];
extern SweepRangeEntry lbl_801A1448[];
extern SweepRangeEntry lbl_801A15A8[];
extern SweepRangeEntry lbl_801A1708[];
extern SweepRangeEntry lbl_801A1868[];
extern SweepRangeEntry lbl_801A1A20[];
extern SweepRangeEntry lbl_801A31AC[];
extern SweepRangeEntry lbl_801A330C[];
extern SweepRangeEntry lbl_801A346C[];
extern SweepRangeEntry lbl_801A35CC[];
extern SweepRangeEntry lbl_801A372C[];
extern SweepRangeEntry lbl_801A38B8[];
extern SweepRangeEntry lbl_801A1BAC[];
extern SweepRangeEntry lbl_801A1D38[];
extern SweepRangeEntry lbl_801A1EC4[];
extern SweepRangeEntry lbl_801A2050[];
extern SweepRangeEntry lbl_801A2208[];
extern SweepRangeEntry lbl_801A2394[];
extern SweepRangeEntry lbl_801A2520[];
extern SweepRangeEntry lbl_801A26AC[];
extern SweepRangeEntry lbl_801A2838[];
extern SweepRangeEntry lbl_801A29F0[];
extern SweepRangeEntry lbl_801A2B7C[];
extern SweepRangeEntry lbl_801A2D08[];
extern SweepRangeEntry lbl_801A2E94[];
extern SweepRangeEntry lbl_801A3020[];
extern SweepRangeEntry lbl_8019FCE8[];
extern SweepRangeEntry lbl_8019FE74[];
extern SweepRangeEntry lbl_801A0000[];
extern SweepRangeEntry lbl_801A018C[];
extern SweepRangeEntry lbl_801A0344[];
extern SweepRangeEntry lbl_801A04D0[];
extern SweepRangeEntry lbl_801A065C[];
extern SweepRangeEntry lbl_801A07E8[];
extern SweepRangeEntry lbl_801A0974[];
extern SweepRangeEntry lbl_801A0B2C[];
extern SweepRangeEntry lbl_801A0CB8[];
extern SweepRangeEntry lbl_801A0E44[];
extern SweepRangeEntry lbl_801A0FD0[];
extern SweepRangeEntry lbl_801A115C[];

#endif /* _GAME_SWEEP_DATA_SWEEP_DATA_8019BA38 */
