#include <dolphin/types.h>

/* real SDK global, verbatim (pikmin2 Dolphin/hw_regs.h) - matches this
 * project's established per-TU AT_ADDRESS pattern for DSP registers (see
 * OSAudioSystem.c/OSError.c/OSInterrupt.c). */
vu16 __DSPRegs[32] AT_ADDRESS(0xCC005000);

#define DSP_MAILBOX_IN_HI (0)
#define DSP_MAILBOX_OUT_HI (2)

/**
 * @note Address: 0x800DACB0 (pikmin2)
 * @note Size: 0x10
 */
u32 DSPCheckMailToDSP(void) {
    return __DSPRegs[DSP_MAILBOX_IN_HI] >> 0xF & 1;
}

/**
 * @note Address: 0x800DACC0 (pikmin2)
 * @note Size: 0x10
 */
u32 DSPCheckMailFromDSP(void) {
    return __DSPRegs[DSP_MAILBOX_OUT_HI] >> 0xF & 1;
}
