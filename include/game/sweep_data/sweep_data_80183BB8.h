#ifndef _GAME_SWEEP_DATA_SWEEP_DATA_80183BB8
#define _GAME_SWEEP_DATA_SWEEP_DATA_80183BB8

#include <dolphin/types.h>

typedef struct {
    f32 valueA;
    f32 valueB;
    f32 valueC;
    u8 pad0[0xC];
    s32 frame;
    s32 flag;
    u8 pad1[0xC];
} AnimCurveKeyF32;

extern AnimCurveKeyF32 lbl_8018AF88[];

#endif /* _GAME_SWEEP_DATA_SWEEP_DATA_80183BB8 */
