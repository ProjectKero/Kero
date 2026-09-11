#include <dolphin/types.h>
#include <dolphin/os.h>
#include "OdemuExi2/DebuggerDriver.h"
#include "OdemuExi2/_DBGReadStatus.h"

/* _DBGReadStatus here refers to DebuggerDriver_3.c's real, non-static
 * cross-file instance - deliberately NOT in the shared header, since
 * DebuggerDriver.c has its own separate `static` per-TU copy of the
 * same name (see that file's own comment) that a shared declaration
 * would collide with. */
/* CheckMailBox (pikmin2, Address: N/A) has no real address of its own -
 * retail's -O4/-inline auto fully inlines it here, confirmed via disasm
 * before writing. */
static void CheckMailBox(void) {
    u32 v;
    _DBGReadStatus(&v);
    if (v & 1) {
        DBGReadMailbox(&v);
        v &= 0x1fffffff;

        if ((v & 0x1f000000) == 0x1f000000) {
            SendMailData = v;
            RecvDataLeng = v & 0x7fff;
            EXIInputFlag = 1;
        }
    }
}

u32 DBQueryData(void) {
    EXIInputFlag = 0;
    if (!RecvDataLeng) {
        BOOL interrupts = OSDisableInterrupts();
        CheckMailBox();
        OSRestoreInterrupts(interrupts);
    }
    return RecvDataLeng;
}
