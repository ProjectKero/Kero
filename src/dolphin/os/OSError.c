#include <dolphin/types.h>
#include <dolphin/os.h>
#include <stdio.h>
#include <stdarg.h>

/* real SDK register arrays/offsets, verbatim (projectPiki/pikmin2 include/Dolphin/hw_regs.h)
 * - deliberately NOT static, see kero_sweep_cleanup_passes memory (rule 13) */
vu32 __DIRegs[16] AT_ADDRESS(0xCC006000);
#define DI_DMA_MEM_ADDR (5)

vu16 __DSPRegs[32] AT_ADDRESS(0xCC005000);
#define DSP_ARAM_DMA_MM_HI (16)
#define DSP_ARAM_DMA_MM_LO (17)
#define DSP_DMA_START_HI (24)
#define DSP_DMA_START_LO (25)

#define OSActiveThreadQueueHead (*(OSThread**) 0x800000DC) /* same address as OSThread.c's own private copy of this macro */

/* already provided by a dtk-auto-generated bss passthrough object elsewhere
 * (not claimed by this file's own splits.txt range) - extern only, see
 * kero_sweep_cleanup_passes memory (rule 15) */
extern volatile OSTime __OSLastInterruptTime;
extern volatile __OSInterrupt __OSLastInterrupt;
extern vu32 __OSLastInterruptSrr0;

/* __OSErrorTable itself is NOT defined here in retail Kero (unlike
 * pikmin2's OSError.c) - its real 0x44-byte backing storage lives in
 * game/DolphinRuntimeState.c's recovered .bss range; this TU only
 * references it via the header's extern declaration
 * (include/dolphin/os/OSError.h). */
#define FPSCR_ENABLE 0xF8
u32 __OSFpscrEnableBits = FPSCR_ENABLE;

void OSPanic(char* file, int line, char* msg, ...)
{
    va_list marker;
    u32 i;
    u32* p;

    OSDisableInterrupts();
    va_start(marker, msg);
    vprintf(msg, marker);
    OSReport(" in \"%s\" on line %d.\n", file, line);

    OSReport("\nAddress:      Back Chain    LR Save\n");
    for (i = 0, p = (u32*) OSGetStackPointer(); p && (u32) p != 0xffffffff && i++ < 16; p = (u32*) *p) {
        OSReport("0x%08x:   0x%08x    0x%08x\n", p, p[0], p[1]);
    }

    PPCHalt();
}

/* real SDK name/body, verbatim (pikmin2 OSError.c) */
OSErrorHandler OSSetErrorHandler(OSError error, OSErrorHandler handler) {
    OSErrorHandler oldHandler;
    BOOL enabled;

    enabled = OSDisableInterrupts();
    oldHandler = __OSErrorTable[error];
    __OSErrorTable[error] = handler;

    if (error == OS_ERROR_MAX) {
        u32 msr;
        u32 fpscr;
        OSThread* thread;

        msr = PPCMfmsr();
        PPCMtmsr(msr | 0x2000);
        fpscr = PPCMffpscr();
        if (handler) {
            for (thread = OSActiveThreadQueueHead; thread; thread = thread->linkActive.next) {
                thread->context.srr1 |= 0x900;
                if ((thread->context.state & OS_CONTEXT_STATE_FPSAVED) == 0) {
                    int i;

                    thread->context.state |= OS_CONTEXT_STATE_FPSAVED;
                    for (i = 0; i < 32; ++i) {
                        *(u64*) &thread->context.fpr[i] = (u64) 0xffffffffffffffffLL;
                        *(u64*) &thread->context.ps[i] = (u64) 0xffffffffffffffffLL;
                    }
                    thread->context.fpscr = 4;
                }
                thread->context.fpscr |= __OSFpscrEnableBits & FPSCR_ENABLE;
                thread->context.fpscr &= 0x6005F8FF;
            }
            fpscr |= __OSFpscrEnableBits & FPSCR_ENABLE;
            msr |= 0x900;
        } else {
            for (thread = OSActiveThreadQueueHead; thread; thread = thread->linkActive.next) {
                thread->context.srr1 &= ~(0x900);
                thread->context.fpscr &= ~FPSCR_ENABLE;
                thread->context.fpscr &= 0x6005F8FF;
            }
            fpscr &= ~FPSCR_ENABLE;
            msr &= ~0x900;
        }

        fpscr &= 0x6005F8FF;

        PPCMtfpscr(fpscr);
        PPCMtmsr(msr);
    }

    OSRestoreInterrupts(enabled);
    return oldHandler;
}

/* errorTable caches &__OSErrorTable in a register for the whole function
 * (retail keeps it resident in r30 throughout) - referencing the extern
 * global directly by name at each of its 3 use sites made MWCC recompute
 * its address inline every time instead of hoisting it once, growing this
 * function by 16 bytes (760 vs retail's 744); this local reproduces
 * retail's real register allocation with no behavior change. */
void __OSUnhandledException(__OSException exception, OSContext* context, u32 dsisr, u32 dar) {
    OSTime now;
    OSErrorHandler* errorTable = __OSErrorTable;

    now = OSGetTime();

    if (!(context->srr1 & 2)) {
        OSReport("Non-recoverable Exception %d", exception);

    } else {
        if (exception == __OS_EXCEPTION_PROGRAM && (context->srr1 & (0x80000000 >> 11)) && errorTable[OS_ERROR_MAX] != 0) {
            u32 fpscr;
            u32 msr;

            exception = OS_ERROR_MAX;

            msr = PPCMfmsr();
            PPCMtmsr(msr | 0x2000);

            if (OS_CURRENT_FPU_CONTEXT) {
                OSSaveFPUContext((OSContext*) OS_CURRENT_FPU_CONTEXT);
            }

            fpscr = PPCMffpscr();
            fpscr &= ~(FPSCR_VXVC | FPSCR_VXIMZ | FPSCR_VXZDZ | FPSCR_VXIDI | FPSCR_VXISI | FPSCR_VXSNAN | FPSCR_VXSOFT
                       | FPSCR_VXSQRT | FPSCR_VXCVI | FPSCR_XX | FPSCR_ZX | FPSCR_UX | FPSCR_OX | FPSCR_FX | FPSCR_FI);
            PPCMtfpscr(fpscr);

            PPCMtmsr(msr);

            if (OS_CURRENT_FPU_CONTEXT == context) {
                OSDisableScheduler();
                errorTable[exception](exception, context, dsisr, dar);
                context->srr1 &= ~0x2000;
                OS_CURRENT_FPU_CONTEXT = 0;

                context->fpscr &= ~(FPSCR_VXVC | FPSCR_VXIMZ | FPSCR_VXZDZ | FPSCR_VXIDI | FPSCR_VXISI | FPSCR_VXSNAN | FPSCR_VXSOFT
                                    | FPSCR_VXSQRT | FPSCR_VXCVI | FPSCR_XX | FPSCR_ZX | FPSCR_UX | FPSCR_OX | FPSCR_FX | FPSCR_FI);
                OSEnableScheduler();
                __OSReschedule();
            } else {
                context->srr1 &= ~0x2000;
                OS_CURRENT_FPU_CONTEXT = 0;
            }

            OSLoadContext(context);
        }

        if (errorTable[exception]) {
            OSDisableScheduler();
            errorTable[exception](exception, context, dsisr, dar);
            OSEnableScheduler();
            __OSReschedule();
            OSLoadContext(context);
        }

        if (exception == OS_ERROR_DECREMENTER) {
            OSLoadContext(context);
        }

        OSReport("Unhandled Exception %d", exception);
    }

    OSReport("\n");
    OSDumpContext(context);
    OSReport("\nDSISR = 0x%08x                   DAR  = 0x%08x\n", dsisr, dar);
    OSReport("TB = 0x%016llx\n", now);

    switch (exception) {
    case __OS_EXCEPTION_DSI:
        OSReport("\nInstruction at 0x%x (read from SRR0) attempted to access "
                 "invalid address 0x%x (read from DAR)\n",
                 context->srr0, dar);
        break;
    case __OS_EXCEPTION_ISI:
        OSReport("\nAttempted to fetch instruction from invalid address 0x%x "
                 "(read from SRR0)\n",
                 context->srr0);
        break;
    case __OS_EXCEPTION_ALIGNMENT:
        OSReport("\nInstruction at 0x%x (read from SRR0) attempted to access "
                 "unaligned address 0x%x (read from DAR)\n",
                 context->srr0, dar);
        break;
    case __OS_EXCEPTION_PROGRAM:
        OSReport("\nProgram exception : Possible illegal instruction/operation "
                 "at or around 0x%x (read from SRR0)\n",
                 context->srr0, dar);
        break;
    case OS_ERROR_MEMORY_PROTECTION:
        OSReport("\n");
        OSReport("AI DMA Address =   0x%04x%04x\n", __DSPRegs[DSP_DMA_START_HI], __DSPRegs[DSP_DMA_START_LO]);
        OSReport("ARAM DMA Address = 0x%04x%04x\n", __DSPRegs[DSP_ARAM_DMA_MM_HI], __DSPRegs[DSP_ARAM_DMA_MM_LO]);
        OSReport("DI DMA Address =   0x%08x\n", __DIRegs[DI_DMA_MEM_ADDR]);
        break;
    }

    OSReport("\nLast interrupt (%d): SRR0 = 0x%08x  TB = 0x%016llx\n", __OSLastInterrupt, __OSLastInterruptSrr0, __OSLastInterruptTime);

    PPCHalt();
}
