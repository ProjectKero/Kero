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
extern RangeEntry lbl_801E7D94[];
extern RangeEntry lbl_801E7EF4[];
extern RangeEntry lbl_801E8028[];
extern RangeEntry lbl_801E8188[];
extern RangeEntry lbl_801E82BC[];
extern RangeEntry lbl_801E841C[];
extern RangeEntry lbl_801E857C[];
extern RangeEntry lbl_801E86B0[];
extern RangeEntry lbl_801E8810[];
extern RangeEntry lbl_801E8944[];
extern RangeEntry lbl_801E8AA4[];
extern RangeEntry lbl_801E8C04[];
extern RangeEntry lbl_801E8D38[];
extern RangeEntry lbl_801E8E98[];
extern RangeEntry lbl_801E8FCC[];
extern RangeEntry lbl_801E9100[];
extern RangeEntry lbl_801E9234[];
extern RangeEntry lbl_801E9368[];
extern RangeEntry lbl_801E949C[];
extern RangeEntry lbl_801E95D0[];

#endif /* _GAME_SWEEP_DATA_SWEEP_DATA_801DB6D0 */
