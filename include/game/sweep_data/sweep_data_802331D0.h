#ifndef _GAME_SWEEP_DATA_SWEEP_DATA_802331D0
#define _GAME_SWEEP_DATA_SWEEP_DATA_802331D0

#include <dolphin/types.h>

typedef struct {
    f32 valueA;
    f32 valueB;
    f32 valueC; /* almost always 0.0f - see file header comment above */
    u8 reserved0[12];
    u32 key;
    u32 flags; /* observed values in this file: 0, 1 */
    u8 reserved1[12];
} RangeTripleEntry; /* sizeof == 44, confirmed against every blob size in this file */

extern RangeTripleEntry lbl_802379FC[];
extern RangeTripleEntry lbl_80239D28[];
extern RangeTripleEntry lbl_80239D54[];
extern RangeTripleEntry lbl_80239E04[];
extern RangeTripleEntry lbl_80239EB4[];
extern RangeTripleEntry lbl_80239F64[];
extern RangeTripleEntry lbl_8023A014[];
extern RangeTripleEntry lbl_8023A8D8[];
extern RangeTripleEntry lbl_8023A904[];
extern RangeTripleEntry lbl_8023A9B4[];
extern RangeTripleEntry lbl_8023AA64[];
extern RangeTripleEntry lbl_8023AB14[];
extern RangeTripleEntry lbl_8023ABC4[];
extern RangeTripleEntry lbl_8023ABF0[];
extern RangeTripleEntry lbl_8023ACA0[];
extern RangeTripleEntry lbl_8023AD50[];
extern RangeTripleEntry lbl_8023AE00[];
extern RangeTripleEntry lbl_8023AEB0[];
extern RangeTripleEntry lbl_8023AEDC[];
extern RangeTripleEntry lbl_8023AF8C[];
extern RangeTripleEntry lbl_8023B03C[];
extern RangeTripleEntry lbl_8023B0EC[];
extern RangeTripleEntry lbl_8023B19C[];
extern RangeTripleEntry lbl_8023A040[];
extern RangeTripleEntry lbl_8023A0F0[];
extern RangeTripleEntry lbl_8023A1A0[];
extern RangeTripleEntry lbl_8023A250[];
extern RangeTripleEntry lbl_8023A300[];
extern RangeTripleEntry lbl_8023A32C[];
extern RangeTripleEntry lbl_8023A3DC[];
extern RangeTripleEntry lbl_8023A48C[];
extern RangeTripleEntry lbl_8023A53C[];
extern RangeTripleEntry lbl_8023A5EC[];
extern RangeTripleEntry lbl_8023A618[];
extern RangeTripleEntry lbl_8023A6C8[];
extern RangeTripleEntry lbl_8023A778[];
extern RangeTripleEntry lbl_8023A828[];

#endif /* _GAME_SWEEP_DATA_SWEEP_DATA_802331D0 */
