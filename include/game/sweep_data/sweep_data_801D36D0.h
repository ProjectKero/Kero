#ifndef _GAME_SWEEP_DATA_SWEEP_DATA_801D36D0
#define _GAME_SWEEP_DATA_SWEEP_DATA_801D36D0

#include <dolphin/types.h>

struct SweepCurveRecord {
    f32 value;
    f32 weight;
    u8 reserved0[16];
    u32 key;
    u32 flag;
    u8 reserved1[12];
};

extern struct SweepCurveRecord lbl_801D64D4[];

#endif /* _GAME_SWEEP_DATA_SWEEP_DATA_801D36D0 */
