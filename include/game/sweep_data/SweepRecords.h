#ifndef GAME_SWEEP_DATA_SWEEPRECORDS_H
#define GAME_SWEEP_DATA_SWEEPRECORDS_H

#include <dolphin/types.h>

/* 44-byte records shared by the course/scene sweep_data tables. The two
 * are almost certainly one real type: SweepCurveSample's step/flag bytes
 * are the low bytes of SweepPairKeyEntry's big-endian key/flags words. */
typedef struct SweepPairKeyEntry {
    f32 valueA;
    f32 valueB;
    f32 valueC;      /* 0.0f in all but a handful of records */
    u8 reserved0[12];
    u32 key;
    u32 flags;
    u8 reserved1[12];
} SweepPairKeyEntry;

typedef struct SweepCurveSample {
    f32 rangeStart;
    f32 rangeEnd;
    u8 reserved0[19];  /* offset 8-26 */
    u8 step;           /* offset 27 */
    u8 reserved1[3];   /* offset 28-30 */
    u8 flag;           /* offset 31 */
    u8 reserved2[12];  /* offset 32-43 */
} SweepCurveSample;

#endif
