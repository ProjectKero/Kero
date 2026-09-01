#include <dolphin/types.h>
#include <dolphin/os/OSThread.h>
#include <dolphin/os/OSInterrupt.h>
#include <dolphin/gx/GXInit.h>
#include <dolphin/gx/GXFifo.h>
#include <dolphin/gx/GXMisc.h>

/* real names/sizes confirmed via disasm + exact size match against the
 * reference decomp (0x800EC14C/0x88, 0x800EC218/0x80) - not ported, only
 * referenced by address for __OSSetInterruptHandler's function pointer. */

/* real Kero name is DrawDoneQueue, not pikmin2's FinishQueue (confirmed via
 * diff_symbol - a genuine naming difference, not a mistake); already a
 * known symbol (0x8029C504) from earlier project work, left unclaimed here
 * so it keeps resolving via the retail passthrough blob. */
extern OSThreadQueue DrawDoneQueue;

void __GXPEInit(void) {
    u32 reg;

    __OSSetInterruptHandler(__OS_INTERRUPT_PI_PE_TOKEN, GXTokenInterruptHandler);
    __OSSetInterruptHandler(__OS_INTERRUPT_PI_PE_FINISH, GXFinishInterruptHandler);

    OSInitThreadQueue(&DrawDoneQueue);

    __OSUnmaskInterrupts(OS_INTERRUPTMASK_PI_PE_TOKEN);
    __OSUnmaskInterrupts(OS_INTERRUPTMASK_PI_PE_FINISH);

    reg = GX_GET_PE_REG(5);
    GX_SET_REG(reg, 1, 29, 29);
    GX_SET_REG(reg, 1, 28, 28);
    GX_SET_REG(reg, 1, 31, 31);
    GX_SET_REG(reg, 1, 30, 30);
    GX_SET_PE_REG(5, reg);
}
