#include <dolphin/types.h>
#include <dolphin/os.h>
#include "OdemuExi2/DebuggerDriver.h"

typedef void (*MTRCallbackType)(int, OSContext *);

extern void (*DBGCallback)(s32 a, OSContext *b);
extern MTRCallbackType MTRCallback;

/* Fills the real 0x800FEE4C-0x800FEEC8 gap between DebuggerDriver_2.c and
 * DebuggerDriver_3.c - DBGHandler/MWCallback were previously only referenced
 * by real address from DebuggerDriver_8.c's own DBInitInterrupts (see that
 * file's comment), not independently landed. DBGHandler's own parameter is
 * s16 (matching DebuggerDriver_8.c's extern for it), but disasm shows an
 * explicit `extsh r3,r3` at the DBGCallback call site - DBGCallback's real
 * first param is wider (s32/__OSInterrupt), forcing the implicit widen; a
 * same-width local extern silently drops that instruction. Both functions
 * simply forward `context` through in r4 without ever touching it directly
 * (matches ac-decomp's DebuggerDriver.c: `(*DBGCallback)(interrupt,
 * context)` / `(*MTRCallback)(0, context)`). */
void DBGHandler(s16 interrupt, OSContext *context) {
    __PIRegs[0] = 0x1000;
    if (DBGCallback) {
        DBGCallback(interrupt, context);
    }
}

void MWCallback(s16 interrupt, OSContext *context) {
    EXIInputFlag = 1;
    if (MTRCallback) {
        MTRCallback(0, context);
    }
}
