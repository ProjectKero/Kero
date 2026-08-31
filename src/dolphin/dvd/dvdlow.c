#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>

/* DI (DVD interface) hardware registers - real SDK layout, verified against
 * projectPiki/pikmin2 include/Dolphin/hw_regs.h (exact SDK build match, see
 * kero_pikmin2_sdk_match memory). Declared locally as in src/dolphin/vi/vi.c's
 * __VIRegs, since Kero has no shared hw_regs.h yet. */
#define __DIRegs ((vu32*)0xCC006000)

/* Real storage for these two - this file's .sbss claim in splits.txt covers
 * their exact address range (0x8029C2B8-0x8029C2C4). dvdlow_6.c references
 * them via its own `extern` declarations. */
volatile OSTime LastResetEnd;
vu32 ResetOccurred;

/**
 * @note Address: 0x800D7D3C
 * @note Size: 0xBC
 *
 * Real logic verbatim matches pikmin2, confirmed via disasm before writing
 * (including the compile-time-folded OSMicrosecondsToTicks(12) constant and
 * the 64-bit OSTime subtraction codegen). __PIRegs[9]'s bits aren't named in
 * either reference decomp (pikmin2 uses the bare index too).
 */
void DVDLowReset(void) {
    u32 reg;
    OSTime resetStart;

    __DIRegs[1] = 2;
    reg = __PIRegs[9];
    __PIRegs[9] = (reg & ~4) | 1;

    resetStart = __OSGetSystemTime();
    while ((__OSGetSystemTime() - resetStart) < OSMicrosecondsToTicks(12))
        ;

    __PIRegs[9] = reg | 5;
    ResetOccurred = TRUE;
    LastResetEnd = __OSGetSystemTime();
}
