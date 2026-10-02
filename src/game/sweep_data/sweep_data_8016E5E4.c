/* The jump tables of 0x8016E5E4-0x8016E728 (SetupStrokePlayAimTurnState, SetupStrokePlayTurnState), split out of sweep_data_8016C628.c
   when the stroke play aim reaction and power phase jump tables
   (0x8016E510-0x8016E5E4) moved into their functions. Same mechanical
   claim as that file: bytes verbatim from the retail DOL, pointers
   confirmed by relocation. */

#include <dolphin/types.h>
#include "game/SetupStrokePlayTurnState.h"

extern void SetupStrokePlayAimTurnState(void);

#pragma force_active on

struct {
    void* p1;
    void* p2;
    void* p3;
    void* p4;
    void* p5;
    void* p6;
    void* p7;
    void* p8;
    void* p9;
    void* p10;
    void* p11;
    void* p12;
    void* p13;
    void* p14;
    void* p15;
    void* p16;
} jumptable_8016E5E4 = {
    (void*)((u8*)SetupStrokePlayAimTurnState + 0x308),
    (void*)((u8*)SetupStrokePlayAimTurnState + 0x384),
    (void*)((u8*)SetupStrokePlayAimTurnState + 0x4B0),
    (void*)((u8*)SetupStrokePlayAimTurnState + 0x65C),
    (void*)((u8*)SetupStrokePlayAimTurnState + 0x65C),
    (void*)((u8*)SetupStrokePlayAimTurnState + 0x65C),
    (void*)((u8*)SetupStrokePlayAimTurnState + 0x65C),
    (void*)((u8*)SetupStrokePlayAimTurnState + 0x4E4),
    (void*)((u8*)SetupStrokePlayAimTurnState + 0x530),
    (void*)((u8*)SetupStrokePlayAimTurnState + 0x57C),
    (void*)((u8*)SetupStrokePlayAimTurnState + 0x614),
    (void*)((u8*)SetupStrokePlayAimTurnState + 0x65C),
    (void*)((u8*)SetupStrokePlayAimTurnState + 0x65C),
    (void*)((u8*)SetupStrokePlayAimTurnState + 0x65C),
    (void*)((u8*)SetupStrokePlayAimTurnState + 0x65C),
    (void*)((u8*)SetupStrokePlayAimTurnState + 0x5C8)
};

struct {
    void* p1;
    void* p2;
    void* p3;
    void* p4;
    void* p5;
    void* p6;
    void* p7;
    void* p8;
    void* p9;
    void* p10;
    void* p11;
    void* p12;
    void* p13;
    void* p14;
    void* p15;
    void* p16;
    void* p17;
    void* p18;
    void* p19;
    void* p20;
    void* p21;
    void* p22;
} jumptable_8016E624 = {
    (void*)((u8*)SetupStrokePlayAimTurnState + 0x260),
    (void*)((u8*)SetupStrokePlayAimTurnState + 0x294),
    (void*)((u8*)SetupStrokePlayAimTurnState + 0x2E0),
    (void*)((u8*)SetupStrokePlayAimTurnState + 0x2E0),
    (void*)((u8*)SetupStrokePlayAimTurnState + 0x2E0),
    (void*)((u8*)SetupStrokePlayAimTurnState + 0x2E0),
    (void*)((u8*)SetupStrokePlayAimTurnState + 0x294),
    (void*)((u8*)SetupStrokePlayAimTurnState + 0x294),
    (void*)((u8*)SetupStrokePlayAimTurnState + 0x2E0),
    (void*)((u8*)SetupStrokePlayAimTurnState + 0x2E0),
    (void*)((u8*)SetupStrokePlayAimTurnState + 0x2E0),
    (void*)((u8*)SetupStrokePlayAimTurnState + 0x2E0),
    (void*)((u8*)SetupStrokePlayAimTurnState + 0x2E0),
    (void*)((u8*)SetupStrokePlayAimTurnState + 0x2E0),
    (void*)((u8*)SetupStrokePlayAimTurnState + 0x2C0),
    (void*)((u8*)SetupStrokePlayAimTurnState + 0x2E0),
    (void*)((u8*)SetupStrokePlayAimTurnState + 0x2E0),
    (void*)((u8*)SetupStrokePlayAimTurnState + 0x2D0),
    (void*)((u8*)SetupStrokePlayAimTurnState + 0x2E0),
    (void*)((u8*)SetupStrokePlayAimTurnState + 0x294),
    (void*)((u8*)SetupStrokePlayAimTurnState + 0x294),
    (void*)((u8*)SetupStrokePlayAimTurnState + 0x294)
};

struct {
    void* p1;
    void* p2;
    void* p3;
    void* p4;
    void* p5;
    void* p6;
    void* p7;
    void* p8;
    void* p9;
    void* p10;
    void* p11;
    void* p12;
    void* p13;
    void* p14;
    void* p15;
    void* p16;
    void* p17;
    void* p18;
    void* p19;
    void* p20;
    void* p21;
} jumptable_8016E67C = {
    (void*)((u8*)SetupStrokePlayTurnState + 0xAC8),
    (void*)((u8*)SetupStrokePlayTurnState + 0xA90),
    (void*)((u8*)SetupStrokePlayTurnState + 0xA9C),
    (void*)((u8*)SetupStrokePlayTurnState + 0xAC8),
    (void*)((u8*)SetupStrokePlayTurnState + 0xAC8),
    (void*)((u8*)SetupStrokePlayTurnState + 0xAC8),
    (void*)((u8*)SetupStrokePlayTurnState + 0xAC8),
    (void*)((u8*)SetupStrokePlayTurnState + 0xAC8),
    (void*)((u8*)SetupStrokePlayTurnState + 0xAC8),
    (void*)((u8*)SetupStrokePlayTurnState + 0xAA8),
    (void*)((u8*)SetupStrokePlayTurnState + 0xAC8),
    (void*)((u8*)SetupStrokePlayTurnState + 0xAC8),
    (void*)((u8*)SetupStrokePlayTurnState + 0xAC8),
    (void*)((u8*)SetupStrokePlayTurnState + 0xAC8),
    (void*)((u8*)SetupStrokePlayTurnState + 0xAC8),
    (void*)((u8*)SetupStrokePlayTurnState + 0xAC8),
    (void*)((u8*)SetupStrokePlayTurnState + 0xAC8),
    (void*)((u8*)SetupStrokePlayTurnState + 0xAC8),
    (void*)((u8*)SetupStrokePlayTurnState + 0xAC8),
    (void*)((u8*)SetupStrokePlayTurnState + 0xAB4),
    (void*)((u8*)SetupStrokePlayTurnState + 0xAC0)
};

struct {
    void* p1;
    void* p2;
    void* p3;
    void* p4;
    void* p5;
    void* p6;
    void* p7;
    void* p8;
    void* p9;
    void* p10;
    void* p11;
    void* p12;
    void* p13;
    void* p14;
    void* p15;
    void* p16;
    void* p17;
    void* p18;
    void* p19;
    void* p20;
    void* p21;
} jumptable_8016E6D0 = {
    (void*)((u8*)SetupStrokePlayTurnState + 0x9B4),
    (void*)((u8*)SetupStrokePlayTurnState + 0x724),
    (void*)((u8*)SetupStrokePlayTurnState + 0x7A8),
    (void*)((u8*)SetupStrokePlayTurnState + 0x9B4),
    (void*)((u8*)SetupStrokePlayTurnState + 0x9B4),
    (void*)((u8*)SetupStrokePlayTurnState + 0x9B4),
    (void*)((u8*)SetupStrokePlayTurnState + 0x9B4),
    (void*)((u8*)SetupStrokePlayTurnState + 0x9B4),
    (void*)((u8*)SetupStrokePlayTurnState + 0x9B4),
    (void*)((u8*)SetupStrokePlayTurnState + 0x82C),
    (void*)((u8*)SetupStrokePlayTurnState + 0x9B4),
    (void*)((u8*)SetupStrokePlayTurnState + 0x9B4),
    (void*)((u8*)SetupStrokePlayTurnState + 0x9B4),
    (void*)((u8*)SetupStrokePlayTurnState + 0x9B4),
    (void*)((u8*)SetupStrokePlayTurnState + 0x9B4),
    (void*)((u8*)SetupStrokePlayTurnState + 0x9B4),
    (void*)((u8*)SetupStrokePlayTurnState + 0x9B4),
    (void*)((u8*)SetupStrokePlayTurnState + 0x9B4),
    (void*)((u8*)SetupStrokePlayTurnState + 0x9B4),
    (void*)((u8*)SetupStrokePlayTurnState + 0x8B0),
    (void*)((u8*)SetupStrokePlayTurnState + 0x934)
};

u8 gap_05_8016E724_data[0x4] = {
    0x00,0x00,0x00,0x00,
};
