#ifndef _GAME_SWEEP_DATA_SWEEP_DATA_801DB6D0
#define _GAME_SWEEP_DATA_SWEEP_DATA_801DB6D0

#include <dolphin/types.h>

typedef struct RangeEntry {
    f32 rangeLo;
    f32 rangeHi;
    u8 reserved0[16];
    u32 value;
    u32 flag;
    u8 reserved1[12];
} RangeEntry; /* sizeof == 44, confirmed against every blob size in this file */

extern RangeEntry lbl_801E7C34[];

#endif /* _GAME_SWEEP_DATA_SWEEP_DATA_801DB6D0 */
