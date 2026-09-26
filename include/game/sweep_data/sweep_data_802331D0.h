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

#endif /* _GAME_SWEEP_DATA_SWEEP_DATA_802331D0 */
