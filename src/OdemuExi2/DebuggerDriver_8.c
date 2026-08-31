#include <dolphin/types.h>
#include <dolphin/os.h>

extern void (*DBGCallback)(s16 a, OSContext *b);
extern void DBGHandler(s16 a, OSContext *b);
extern void MWCallback(s16 a, OSContext *b);

/* DBGHandler/MWCallback (0x800FEE4C/0x800FEE8C) are referenced by real
 * address only here, not landed - this project's earlier notes on a real
 * DBGHandler/MWCallback address ambiguity were about a DIFFERENT,
 * previously-unresolved call site; DBInitInterrupts's own real addresses
 * are unambiguous, confirmed via m2c before writing (not hand-disasm).
 * Own file (not appended to DebuggerDriver_5.c, despite being exactly
 * contiguous with it): appending it there measurably regressed
 * DBQueryData's own codegen (a real, confirmed -O4 whole-file-scope
 * sensitivity, not a reordering issue this time - DBQueryData's own body
 * didn't move) - same class of risk as OS.c's __OSSetExceptionHandler
 * regression earlier this session, worked around the same way: keep the
 * new function out of the affected file entirely. */
void DBInitInterrupts(void) {
    __OSMaskInterrupts(0x18000);
    __OSMaskInterrupts(0x40);
    DBGCallback = MWCallback;
    __OSSetInterruptHandler(0x19, DBGHandler);
    __OSUnmaskInterrupts(0x40);
}
