#include <dolphin/types.h>
#include <dolphin/os.h>

extern u32 retraceCount;
extern OSThreadQueue retraceQueue;

void WaitForResetQueue(void) {
    BOOL enabled = OSDisableInterrupts();
    u32 reset = retraceCount;
    do {
        OSSleepThread(&retraceQueue);
    } while (reset == retraceCount);
    OSRestoreInterrupts(enabled);
}
