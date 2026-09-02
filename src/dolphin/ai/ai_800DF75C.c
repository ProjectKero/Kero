#include <dolphin/types.h>
#include <dolphin/ai.h>
#include <dolphin/hw_regs.h>

/**
 * @note Address: 0x800DF75C
 * @note Size: 0x18
 */
void AIStartDMA(void) {
    __DSPRegs[DSP_DMA_CONTROL_LEN] |= DSP_DMA_START_FLAG;
}

/**
 * @note Address: 0x800DF774
 * @note Size: 0x1C
 */
u32 AIGetDMAStartAddr(void) {
    const u32 startAddressHigh = (__DSPRegs[DSP_DMA_START_HI] & 0x03FF) << 16;
    const u32 startAddressLow = __DSPRegs[DSP_DMA_START_LO] & 0xFFE0;

    return startAddressHigh | startAddressLow;
}
