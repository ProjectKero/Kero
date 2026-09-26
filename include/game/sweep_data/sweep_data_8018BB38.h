#ifndef _GAME_SWEEP_DATA_SWEEP_DATA_8018BB38
#define _GAME_SWEEP_DATA_SWEEP_DATA_8018BB38

#include <dolphin/types.h>

typedef struct {
    f32 valueA;
    f32 valueB;
    u8 reserved0[16];
    u32 key;
    u32 flag;
    u8 reserved1[12];
} SweepRecord44; /* 44 bytes; see file header comment for the evidence */

extern SweepRecord44 lbl_8019A6CC[];

#endif /* _GAME_SWEEP_DATA_SWEEP_DATA_8018BB38 */
