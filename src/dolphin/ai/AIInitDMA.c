#include <dolphin/types.h>
#include <dolphin/ai.h>
#include <dolphin/hw_regs.h>

/* Declared locally rather than pulling in <dolphin/os.h> - that header's
 * own OSInterrupt.h re-declares __PIRegs (already declared by this
 * file's own <dolphin/hw_regs.h>) with a 2nd AT_ADDRESS attribute,
 * which MWCC rejects with a cryptic parse error rather than a clear
 * redeclaration diagnostic. */
extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL enable);

/**
 * @note Address: 0x800DF6D4
 * @note Size: 0x88
 *
 * Real Dolphin SDK function `AIInitDMA` (dolphin/ai/ai.c). Ported
 * directly from pikmin2's identically-built src/Dolphin/ai/ai.c -
 * confirmed via its own real DSP_DMA_START_HI/LO/CONTROL_LEN register
 * offsets (0xCC005030/0x5032/0x5036), matching this address's own
 * disasm exactly.
 */
void AIInitDMA(u32 address, u32 length) {
    s32 previousInterruptState;

    previousInterruptState = OSDisableInterrupts();

    __DSPRegs[DSP_DMA_START_HI] = (u16) ((__DSPRegs[DSP_DMA_START_HI] & ~0x3FF) | (address >> 16));
    __DSPRegs[DSP_DMA_START_LO] = (u16) ((__DSPRegs[DSP_DMA_START_LO] & ~0xFFE0) | (address & 0xFFFF));
    __DSPRegs[DSP_DMA_CONTROL_LEN] = (u16) ((__DSPRegs[DSP_DMA_CONTROL_LEN] & ~0x7FFF) | ((length >> 5) & 0xFFFF));

    OSRestoreInterrupts(previousInterruptState);
}
