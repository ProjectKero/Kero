#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/si.h>
#include <dolphin/pad.h>

extern u32 Initialized;
extern const char *__PADVersion;
extern u32 __PADSpec;
extern u32 RecalibrateBits;
extern u32 Type[SI_MAX_CHAN];
extern OSResetFunctionInfo ResetFunctionInfo;
extern u16 __OSWirelessPadFixMode AT_ADDRESS(0x800030E0);

/* real Kero disasm: CmdProbeDevice (a separate static array in pikmin2's
 * literal source) is NOT independently relocated here - it's addressed as
 * Type's base + a compile-time 0x40 offset, confirmed via disasm before
 * writing (not guessed) - matches the real static layout of the
 * Type/Origin/CmdProbeDevice block pikmin2 declares consecutively. */
#define CmdProbeDevice ((u32 *)((u8 *)Type + 0x40))

BOOL PADInit(void) {
    s32 chan;
    if (Initialized) {
        return TRUE;
    }

    OSRegisterVersion(__PADVersion);

    if (__PADSpec) {
        PADSetSpec(__PADSpec);
    }

    Initialized = TRUE;

    if (__PADFixBits != 0) {
        OSTime time = OSGetTime();
        __OSWirelessPadFixMode
            = (u16)((((time) & 0xffff) + ((time >> 16) & 0xffff) + ((time >> 32) & 0xffff) + ((time >> 48) & 0xffff)) & 0x3fffu);
        RecalibrateBits = PAD_CHAN0_BIT | PAD_CHAN1_BIT | PAD_CHAN2_BIT | PAD_CHAN3_BIT;
    }

    for (chan = 0; chan < SI_MAX_CHAN; ++chan) {
        CmdProbeDevice[chan] = (0x4D << 24) | (chan << 22) | ((__OSWirelessPadFixMode & 0x3fffu) << 8);
    }

    SIRefreshSamplingRate();
    OSRegisterResetFunction(&ResetFunctionInfo);
    return PADReset(PAD_CHAN0_BIT | PAD_CHAN1_BIT | PAD_CHAN2_BIT | PAD_CHAN3_BIT);
}
