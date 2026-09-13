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
void ProcessNextCommand(void);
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

/* Real body landed in dolphin/dvd/dvdlow.c (was fn_800D75CC) - confirmed
 * via disasm cross-check against pikmin2's own dvdlow.c DVDLowRead. */
BOOL DVDLowRead(void *addr, u32 length, u32 offset, DVDLowCallback callback);

/* Higher-level DVD API (not DVDLow*), real names per
 * src/dolphin/os/OSReboot.c's own comment (its sole real caller). DVDResume
 * (was fn_800DAAEC) landed in dolphin/dvd/dvd_1.c, DVDReadAbsAsyncPrio (was
 * fn_800DA414) landed in dolphin/dvd/dvd_5.c, DVDCheckDisk (was
 * fn_800DAE90) and __DVDPrepareResetAsync (was fn_800DAF88) landed in
 * dolphin/dvd/dvd_10.c - real prototypes now live in dolphin/dvd.h. */

/* ProcessNextCommand()'s "Read" dispatch target (pikmin2's own dvdlow.c
 * calls this static Read() - renamed IssueRead here since a bare "Read"
 * is dangerously generic for a real global symbol). Real body landed in
 * dolphin/dvd/dvdlow.c (was fn_800D743C) - confirmed via disasm
 * cross-check (both __DVDInterruptHandler's own inlined copy and
 * ProcessNextCommand's own real call site, both now in the same fused
 * file). */
void IssueRead(void *addr, u32 length, u32 offset, DVDLowCallback callback);

BOOL __DVDLowTestAlarm(struct OSAlarm *alarm);

#endif
