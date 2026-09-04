#ifndef _TRK_MINNOW_DOLPHIN_DISPATCHCOMMANDS
#define _TRK_MINNOW_DOLPHIN_DISPATCHCOMMANDS

#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>

/* MaybeDispatchTable's own command handlers (src/TRK_MINNOW_DOLPHIN/
 * Portable/dispatch.c, .data:0x8025A448), all landed for real in
 * src/TRK_MINNOW_DOLPHIN/Portable/msghndlr.c - see that file's own
 * per-function comments for what's confirmed about each one's real
 * behavior/command mapping (ported from ac-decomp's real msghndlr.c,
 * whose compiled sizes match Kero's exactly for every one of these). */
DSError TRKDoUnsupported(MessageBuffer *msg); /* command 0 / default */
DSError TRKDoConnect(MessageBuffer *msg);     /* command 1 */
DSError TRKDoDisconnect(MessageBuffer *msg);  /* command 2 */
DSError TRKDoReset(MessageBuffer *msg);       /* command 3 */
DSError TRKDoVersions(MessageBuffer *msg);    /* command 4 */
DSError TRKDoSupportMask(MessageBuffer *msg); /* command 5 */
DSError TRKDoCPUType(MessageBuffer *msg);     /* command 6 (real, live in this build - not in the standard DSMSG_ enum) */
DSError TRKDoReadMemory(MessageBuffer *msg);      /* command 16 (0x10) */
DSError TRKDoWriteMemory(MessageBuffer *msg);     /* command 17 (0x11) */
DSError TRKDoReadRegisters(MessageBuffer *msg);   /* command 18 (0x12) */
DSError TRKDoWriteRegisters(MessageBuffer *msg);  /* command 19 (0x13) */
DSError TRKDoFlushCache(MessageBuffer *msg);      /* command 22 (0x16) (real, live in this build - not in the standard DSMSG_ enum) */
DSError TRKDoSetOption(MessageBuffer *msg);       /* command 23 (0x17) */
DSError TRKDoContinue(MessageBuffer *msg);        /* command 24 (0x18) */
DSError TRKDoStep(MessageBuffer *msg);            /* command 25 (0x19) */
DSError TRKDoStop(MessageBuffer *msg);            /* command 26 (0x1A) */

#endif
