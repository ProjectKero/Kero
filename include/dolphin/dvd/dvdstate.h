#ifndef _DOLPHIN_DVDSTATE_H
#define _DOLPHIN_DVDSTATE_H

#include <dolphin/types.h>
#include <dolphin/dvd.h>
#include <dolphin/os/OSAlarm.h>
#include <dolphin/os/OSContext.h>

/* Shared globals/prototypes for dvd.c's own DVDChangeDisk() disc-swap
 * verification/error-retry state machine (dvd.c itself, plus dvd_2.c for
 * a handful of the same globals - see kero_undecompiled_leads memory).
 * Every one of these `extern`s used to be hand-copied verbatim into each
 * of the several files this state machine was split across before a
 * 2026-09-02 file-fusion pass merged all but dvd_2.c back into one dvd.c
 * (now address-contiguous) - consolidated here instead of re-duplicating.
 * A given .c file only needs a subset of these; leaving the rest as
 * unused externs is harmless (matches the project's existing per-file
 * `extern` convention, just de-duplicated). Types/const-qualifiers here
 * (vu32 vs u32, etc.) were cross-checked against every file's own
 * pre-existing declaration before consolidating - none of them
 * disagreed. The DVD_FATAL_RESET_CHECK/DVD_CANCEL_RESUME_CHECK macros
 * that used to live here moved into dvd.c itself once the fusion pass
 * left them with only one real user - see that file's own comment. */
extern DVDCommandBlock *executing;
extern DVDCommandBlock DummyCommandBlock;
extern vu32 Canceling;
extern DVDCBCallback CancelCallback;
extern vu32 ResumeFromHere;
extern vs32 NumInternalRetry;

typedef void (*DVDStateFunc)(DVDCommandBlock *block);
extern DVDStateFunc DVDLastState;

extern void cbForStateError(u32 intType);
extern void stateReady(void);
extern void stateMotorStopped(void);
extern void stateBusy(DVDCommandBlock *block);
extern void cbForStateBusy(u32 p1);
extern void cbForStateCheckID1(u32 intType);
extern void cbForStateCheckID2(u32 intType);
extern void cbForStateCheckID2a(u32 intType);
extern void cbForStateCheckID3(u32 intType);
extern void cbForStateGettingError(u32 intType);
extern void cbForStateGoToRetry(u32 intType);
extern void cbForStateReadingFST(u32 intType);
extern void cbForUnrecoveredError(u32 intType);
extern void cbForUnrecoveredErrorRetry(u32 intType);
extern void stateCheckID2(DVDCommandBlock *cmdBlock);
extern void stateCheckID2a(DVDCommandBlock *cmdBlock);
extern void stateCheckID3(DVDCommandBlock *cmdBlock);
extern void stateCoverClosed(void);
extern void stateCoverClosed_CMD(DVDCommandBlock *cmdBlock);
extern void stateGettingError(void);
extern void stateGoToRetry(void);
extern void stateReadingFST(DVDCommandBlock *cmdBlock);
extern void stateTimeout(void);
extern void AlarmHandler(OSAlarm *alarm, OSContext *context);
extern void AlarmHandlerForTimeout(OSAlarm *alarm, OSContext *context);

/* Not part of the state machine itself, but same file/subsystem -
 * consolidated here rather than a separate one-off header. */
extern void __fstLoad(void);

/* real name unconfirmed - a simple "call through a global function
 * pointer if non-null" hook, called right before FatalErrorFlag is set.
 * Matches the shape/position of pikmin2's __DVDPrintFatalMessage() call,
 * but that function isn't defined anywhere in pikmin2's own dvd.c (likely
 * a separate debug-only translation unit there), so this is confirmed by
 * address/size/call-site only, not by a byte-for-byte reference body. */
extern void Maybe__DVDPrintFatalMessage(void);

#endif
