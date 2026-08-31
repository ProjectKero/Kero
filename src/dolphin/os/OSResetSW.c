#include <dolphin/types.h>
#include <dolphin/os/OSInterrupt.h>
#include <dolphin/os/OSTime.h>
#include <dolphin/os/OSContext.h>

typedef void (*OSResetCallback)(void);

OSResetCallback ResetCallback;
BOOL Down;
BOOL LastState;
extern OSTime HoldDown; /* real storage still in the unclaimed retail passthrough blob - not defined here, matching __piReg/__cpReg (see GXFifo.c) */

void __OSResetSWInterruptHandler(__OSInterrupt interrupt, OSContext *context) {
    OSResetCallback callback;

    HoldDown = __OSGetSystemTime();
    while (__OSGetSystemTime() - HoldDown < OSMicrosecondsToTicks(100) && !(__PIRegs[PI_INTRPT_SRC] & PI_INTRPT_RSWST)) {
        ;
    }
    if (!(__PIRegs[PI_INTRPT_SRC] & PI_INTRPT_RSWST)) {
        LastState = Down = TRUE;
        __OSMaskInterrupts(OS_INTERRUPTMASK_PI_RSW);
        if (ResetCallback) {
            callback = ResetCallback;
            ResetCallback = NULL;
            callback();
        }
    }
    __PIRegs[PI_INTRPT_SRC] = 2;
}
