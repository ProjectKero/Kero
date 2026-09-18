#include <dolphin/types.h>
#include <dolphin/os/OSCache.h>
#include <string.h>
#include "dolphin/os/__OSSystemCallVectorEnd.h"
#include "dolphin/os/__OSSystemCallVectorStart.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

#define OS_SYS_CALL_HANDLER ((void *)0x80000C00)
#define OS_HANDLER_SLOT_SIZE 0x100

/**
 * @note Address: 0x800D5B48
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Real Dolphin SDK exception-vector template, byte-copied into the
 * live system-call handler slot by __OSInitSystemCall below (same
 * real mechanism as pikmin2's own identically-shaped
 * SystemCallVector).
 */
ASM static void SystemCallVector(void) {
#ifdef __MWERKS__ // clang-format off
    nofralloc

    entry __OSSystemCallVectorStart
    mfspr r9, HID0
    ori r10, r9, 8
    mtspr HID0, r10
    isync
    sync
    mtspr HID0, r9
    rfi

    entry __OSSystemCallVectorEnd
    nop
#endif // clang-format on
}

void __OSInitSystemCall(void) {
    void *handler = OS_SYS_CALL_HANDLER;
    memcpy(handler, __OSSystemCallVectorStart, (u32)__OSSystemCallVectorEnd - (u32)__OSSystemCallVectorStart);

    DCFlushRangeNoSync(handler, OS_HANDLER_SLOT_SIZE);
    asm {
        sync
    }
    ICInvalidateRange(handler, OS_HANDLER_SLOT_SIZE);
}
