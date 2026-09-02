#ifndef _DOLPHIN_DVDSTATE_H
#define _DOLPHIN_DVDSTATE_H

#include <dolphin/types.h>
#include <dolphin/dvd.h>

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

#endif
