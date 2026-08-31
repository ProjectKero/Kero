#include <dolphin/types.h>
#include <dolphin/os.h>

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/* real SDK name/body, verbatim (projectPiki/pikmin2 src/Dolphin/os/OSTime.c) */
ASM OSTime OSGetTime(void) {
#ifdef __MWERKS__ // clang-format off
    nofralloc

    mftbu r3
    mftb r4

    mftbu r5
    cmpw r3, r5
    bne OSGetTime

    blr
#endif // clang-format on
}

ASM u32 OSGetTick(void) {
#ifdef __MWERKS__ // clang-format off
    nofralloc

    mftb r3
    blr
#endif // clang-format on
}

OSTime __OSGetSystemTime(void) {
    BOOL enabled;
    OSTime* timeAdjustAddr = (OSTime*) (OSPhysicalToCached(0x30D8));
    OSTime result;

    enabled = OSDisableInterrupts();
    result = *timeAdjustAddr + OSGetTime();
    OSRestoreInterrupts(enabled);

    return result;
}
