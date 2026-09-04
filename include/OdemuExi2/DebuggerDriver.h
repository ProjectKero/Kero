#ifndef _ODEMUEXI2_DEBUGGERDRIVER
#define _ODEMUEXI2_DEBUGGERDRIVER

#include <dolphin/types.h>

/* Shared globals/prototypes for the TRK/MW debugger EXI2 driver
 * (src/OdemuExi2/DebuggerDriver*.c) - retail's own single translation
 * unit (pikmin2's src/Dolphin/OdemuExi2/DebuggerDriver.c) got split
 * across several address-contiguous files here, each of which used to
 * hand-copy the same `extern` declarations verbatim rather than share
 * one header. NOT everything in this cluster belongs here: some names
 * (_DBGReadStatus, EXIInputFlag/pEXIInputFlag in DebuggerDriver_2.c,
 * DBGHandler/MWCallback/DBGCallback in DebuggerDriver_8.c) are
 * DELIBERATELY separate per-TU `static` copies or otherwise-ambiguous
 * single-caller cases documented in their own files - see each file's
 * own comment before "helpfully" consolidating those too; doing so
 * would change real linkage/duplication behavior, not just declaration
 * style. */
extern BOOL DBGEXIImm(void *buffer, s32 bytecounter, u32 write); /* real address, defined in DebuggerDriver_4.c */
extern BOOL DBGReadMailbox(u32 *p1);                             /* defined in DebuggerDriver_4.c */
extern BOOL DBGRead(u32 count, u32 *buffer, s32 param3);         /* defined in DebuggerDriver_6.c */
extern BOOL fn_800FEF74(u32 count, void *buffer, s32 param3);    /* likely DBGWrite by layout/call-shape - see DebuggerDriver.c's own comment; not independently landed */

extern u32 SendMailData;
extern s32 RecvDataLeng;
extern u8 EXIInputFlag;

#endif
