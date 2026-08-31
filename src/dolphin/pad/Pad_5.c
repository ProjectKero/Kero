#include <dolphin/types.h>
#include <dolphin/pad.h>

extern u32 __PADSpec;
extern u32 Spec;
extern void (*MakeStatus)(s32, PADStatus *, u32[2]);
extern void SPEC0_MakeStatus(s32 chan, PADStatus *status, u32 data[2]);
extern void SPEC1_MakeStatus(s32 chan, PADStatus *status, u32 data[2]);
extern void SPEC2_MakeStatus(s32 chan, PADStatus *status, u32 data[2]);

void PADSetSpec(u32 spec) {
    __PADSpec = 0;
    switch (spec) {
    case PAD_SPEC_0:
        MakeStatus = SPEC0_MakeStatus;
        break;
    case PAD_SPEC_1:
        MakeStatus = SPEC1_MakeStatus;
        break;
    case PAD_SPEC_2:
    case PAD_SPEC_3:
    case PAD_SPEC_4:
    case PAD_SPEC_5:
        MakeStatus = SPEC2_MakeStatus;
        break;
    }
    Spec = spec;
}
