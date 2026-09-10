#ifndef _DOLPHIN_DVDLOW_H
#define _DOLPHIN_DVDLOW_H

#include <dolphin/types.h>
#include <dolphin/os/OSInterrupt.h>
#include <dolphin/os/OSContext.h>
#include <dolphin/dvd.h>

/* real hardware register array, verbatim (pikmin2 Dolphin/hw_regs.h) */
extern vu32 __DIRegs[16] AT_ADDRESS(0xCC006000);

typedef void (*DVDLowCallback)(u32 intType);

/* real struct per the reference decomp's dvdlow.c (size 0x14, matches
 * CommandList's real 0x3C = 3 * 0x14) */
typedef struct DVDCommand {
    s32 cmd;
    void *addr;
    u32 length;
    u32 offset;
    DVDLowCallback callback;
} DVDCommand;

void DVDLowReset(void);
void __DVDInitWA(void);
void __DVDLowSetWAType(u32 type, u32 unused);
void __DVDInterruptHandler(__OSInterrupt interrupt, OSContext* context);
BOOL DVDLowStopMotor(DVDLowCallback callback);
BOOL DVDLowWaitCoverClose(DVDLowCallback callback);
BOOL DVDLowBreak(void);
DVDLowCallback DVDLowClearCallback(void);
BOOL DVDLowSeek(u32 offset, DVDLowCallback callback);
BOOL DVDLowReadDiskID(DVDDiskID *diskID, DVDLowCallback callback);
BOOL DVDLowRequestError(DVDLowCallback callback);
BOOL DVDLowInquiry(DVDDriveInfo *info, DVDLowCallback callback);
BOOL DVDLowAudioStream(u32 subcmd, u32 length, u32 offset, DVDLowCallback callback);
BOOL DVDLowRequestAudioStatus(u32 subcmd, DVDLowCallback callback);
BOOL DVDLowAudioBufferConfig(BOOL enable, u32 size, DVDLowCallback callback);

/* Almost certainly DVDLowRead by call shape/position (both real callers'
 * own comments already call it that) - not renamed since its own body
 * isn't independently landed/confirmed yet, only inferred from callers. */
BOOL fn_800D75CC(void *addr, u32 length, u32 offset, DVDLowCallback callback);

/* Higher-level DVD API (not DVDLow*), real names per
 * src/dolphin/os/OSReboot.c's own comment (its sole real caller) - none
 * independently landed/confirmed yet. DVDResume (was fn_800DAAEC) landed in
 * dolphin/dvd/dvd_1.c - real prototype now lives in dolphin/dvd.h. */
BOOL fn_800DA414(DVDCommandBlock *block, void *addr, s32 length, s32 offset, DVDCBCallback callback, s32 prio); /* DVDReadAbsAsyncPrio, 0xDC */
BOOL fn_800DAE90(void); /* DVDCheckDisk, 0xF8 */
void fn_800DAF88(DVDCBCallback callback); /* __DVDPrepareResetAsync, 0x11C */

/* ProcessNextCommand()'s two dispatch targets (src/dolphin/dvd/dvdlow_6.c) -
 * real address confirmed (Read()/DVDLowSeek() call sites), not yet
 * independently landed/named. */
void fn_800D743C(void *addr, u32 length, u32 offset, DVDLowCallback callback);

/* Not yet independently landed - assigned to DVDLastState, same
 * DVDStateFunc-compatible-signature convention as dvd_7.c's own
 * stateCheckID2a/stateCheckID3 (dead-but-real ctx parameter). */
void fn_800D88F8(DVDCommandBlock *cmdBlock);
/* Not yet independently landed - fn_800D75CC/DVDLowRead's callback. */
void fn_800D898C(u32 intType);

/* Real memcmp - unclaimed real address (0x800F9B30, immediately before
 * MSL/mem.c's own claimed range at 0x800F9B7C) rather than the plain
 * library call, matching this project's convention for a
 * confirmed-but-not-yet-claimed real function (see OSReboot.c's own
 * comment for the same pattern with DVDResume etc.). */
s32 fn_800F9B30(const void *lhs, const void *rhs, u32 count);

#endif
