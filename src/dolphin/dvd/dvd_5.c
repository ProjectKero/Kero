#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include <dolphin/dvd/dvdlow.h>
#include <dolphin/dvd/dvdqueue.h>
#include "dolphin/dvd/dvdstate.h"
#include "dolphin/dvd/cbForStateMotorStopped.h"

/* Fused 2026-09-12 from 4 address-contiguous split files (this file's own
 * former content, dvd_6.c, dvd_1.c, dvd_7.c) spanning
 * 0x800DA414-0x800DAE88 - all real verbatim pikmin2/ac-decomp/tww dvd.c
 * ports. Each piece's own "not address-contiguous with the other" comment
 * was stale (splits.txt shows all 4 directly contiguous) - only dvd_2.c
 * has a genuine cyclic-link-order reason to stay separate (see
 * kero_dvd_recovery memory), and it isn't part of this contiguous run.
 * The 3 separate `static BOOL issueCommand(...)` copies dvd_5.c/dvd_6.c/
 * dvd_1.c each carried (a project-caused duplication so each split file's
 * own callers still got it inlined) are now ONE real shared static,
 * matching retail's actual single-TU structure - re-verified
 * raw_bytes_match-identical at every call site after consolidating. */

extern DVDCommandBlock *executing;
extern volatile BOOL autoInvalidation;
extern BOOL PauseFlag;
extern BOOL PausingFlag;
extern BOOL FatalErrorFlag;

/* issueCommand (pikmin2/ac-decomp, Address: N/A) has no real address of
 * its own - retail's -O4/-inline auto fully inlines it at every call site
 * in this real TU (confirmed via disasm: each caller repeats the full
 * autoInvalidation-check + push + stateReady body verbatim, not a real
 * `bl`). */
static BOOL issueCommand(s32 prio, DVDCommandBlock *block) {
    BOOL level;
    BOOL result;

    if (autoInvalidation && (block->command == 1 || block->command == 4 || block->command == 5 || block->command == 14)) {
        DCInvalidateRange(block->buffer, block->length);
    }

    level = OSDisableInterrupts();

    block->state = 2;
    result = __DVDPushWaitingQueue(prio, (DVDQueue*)block);

    if ((executing == NULL) && (PauseFlag == FALSE)) {
        stateReady();
    }

    OSRestoreInterrupts(level);

    return result;
}

/**
 * @note Address: 0x800DA414
 * @note Size: 0xDC
 * @note Match: 100% (fuzzy)
 *
 * First-time decompile of a previously fully-unclaimed gap
 * (0x800DA414-0x800DA4F0), byte-contiguous immediately before this
 * file's own existing range - already flagged via an
 * include/dolphin/dvd/dvdlow.h extern placeholder
 * (`fn_800DA414(DVDCommandBlock*, void*, s32, s32, DVDCBCallback, s32)`)
 * and confirmed here as pikmin2's real DVDReadAbsAsyncPrio (exact
 * 0xDC-byte size match, same shape/issueCommand call as this file's own
 * DVDReadAbsAsyncForBS/DVDReadDiskID siblings).
 */
BOOL DVDReadAbsAsyncPrio(DVDCommandBlock *block, void *addr, s32 length, s32 offset, DVDCBCallback callback, s32 prio) {
    BOOL idle;

    block->command = 1;
    block->buffer = addr;
    block->length = length;
    block->offset = offset;
    block->transferred_size = 0;
    block->callback = callback;

    idle = issueCommand(prio, block);
    return idle;
}

/**
 * @note Address: 0x800DA4F0 (fn_800DA4F0 - bonus find, renamed via exact
 * size match against pikmin2's DVDReadAbsAsyncForBS)
 * @note Size: 0xD0
 * @note Match: 100% (fuzzy)
 */
BOOL DVDReadAbsAsyncForBS(DVDCommandBlock *block, void *addr, s32 length, s32 offset, DVDCBCallback callback) {
    BOOL idle;

    block->command = 4;
    block->buffer = addr;
    block->length = length;
    block->offset = offset;
    block->transferred_size = 0;
    block->callback = callback;

    idle = issueCommand(2, block);
    return idle;
}

/**
 * @note Address: 0x800DA5C0
 * @note Size: 0xD4
 * @note Match: 100% (fuzzy)
 */
BOOL DVDReadDiskID(DVDCommandBlock *block, DVDDiskID *diskID, DVDCBCallback callback) {
    BOOL idle;

    block->command = 5;
    block->buffer = diskID;
    block->length = sizeof(DVDDiskID);
    block->offset = 0;
    block->transferred_size = 0;
    block->callback = callback;

    idle = issueCommand(2, block);
    return idle;
}

/**
 * @note Address: 0x800DA694
 * @note Size: 0xC4
 * @note Match: 100% (fuzzy)
 *
 * Real names/bodies confirmed via exact-size match against ac-decomp/
 * tww's real dvd.c (DVDPrepareStreamAbsAsync 0xC4, DVDCancelStreamAsync
 * 0xBC - was already real-named/scope:global in symbols.txt, just
 * unclaimed - DVDStopStreamAtEndAsync 0xBC) and identical command
 * constants (6/7/8) stored at the same DVDCommandBlock offsets already
 * established elsewhere in this cluster.
 */
BOOL DVDPrepareStreamAbsAsync(DVDCommandBlock *block, u32 length, u32 offset, DVDCBCallback callback) {
    BOOL idle;

    block->command = 6;
    block->length = length;
    block->offset = offset;
    block->callback = callback;

    idle = issueCommand(1, block);
    return idle;
}

/**
 * @note Address: 0x800DA758
 * @note Size: 0xBC
 * @note Match: 100% (fuzzy)
 */
BOOL DVDCancelStreamAsync(DVDCommandBlock *block, DVDCBCallback callback) {
    BOOL idle;

    block->command = 7;
    block->callback = callback;

    idle = issueCommand(1, block);
    return idle;
}

/**
 * @note Address: 0x800DA814
 * @note Size: 0xBC
 * @note Match: 100% (fuzzy)
 *
 * DVDStopStreamAtEndAsync is NOT static (unlike pikmin2's own copy) -
 * confirmed by the linker itself: a real caller (game/fn_800CDD30.c)
 * needs external linkage to it, matching ac-decomp/tww's own non-static
 * declaration instead. symbols.txt updated to scope:global accordingly.
 */
BOOL DVDStopStreamAtEndAsync(DVDCommandBlock *block, DVDCBCallback callback) {
    BOOL idle;

    block->command = 8;
    block->callback = callback;

    idle = issueCommand(1, block);
    return idle;
}

#define DI_STATUS 0
#define DI_COVER_STATUS 1

/* left extern (not claimed via splits.txt) - not contiguous with each other
 * (0x8029C338/0x8029C348, other not-yet-confirmed globals sit between them),
 * same safe fallback as CommandList/NextCommandNumber in dvdlow_1.c. */
extern u32 ResetRequired;

void DVDReset(void) {
    DVDLowReset();
    __DIRegs[DI_STATUS] = 42;
    __DIRegs[DI_COVER_STATUS] = __DIRegs[DI_COVER_STATUS];
    ResetRequired = FALSE;
    ResumeFromHere = 0;
}

long DVDGetCommandBlockStatus(const DVDCommandBlock* block)
{
    BOOL enabled = OSDisableInterrupts();
    long result;

    if (block->state == DVD_STATE_COVER_CLOSED) {
        result = DVD_STATE_BUSY;
    } else {
        result = block->state;
    }

    OSRestoreInterrupts(enabled);
    return result;
}

extern DVDCommandBlock DummyCommandBlock;

s32 DVDGetDriveStatus(void) {
    BOOL enabled = OSDisableInterrupts();
    s32 result;

    if (FatalErrorFlag != FALSE) {
        result = DVD_STATE_FATAL_ERROR;
    } else if (PausingFlag != FALSE) {
        result = DVD_STATE_PAUSING;
    } else if (executing == NULL) {
        result = DVD_STATE_END;
    } else if (executing == &DummyCommandBlock) {
        result = DVD_STATE_END;
    } else {
        result = DVDGetCommandBlockStatus(executing);
    }

    OSRestoreInterrupts(enabled);
    return result;
}

BOOL DVDInquiryAsync(DVDCommandBlock *block, DVDDriveInfo *info, DVDCBCallback callback) {
    BOOL idle;

    block->command = 14;
    block->buffer = (void *)info;
    block->length = sizeof(DVDDriveInfo);
    block->transferred_size = 0;
    block->callback = callback;

    idle = issueCommand(2, block);
    return idle;
}

s32 DVDSetAutoInvalidation(s32 newValue) {
    s32 old = autoInvalidation;

    autoInvalidation = newValue;

    return old;
}

/**
 * @note Address: 0x800DAAEC
 * @note Size: 0x50
 * @note Match: 87.00% (fuzzy)
 *
 * Confirmed real name/behavior via m2c against pikmin2's real dvd.c
 * DVDResume (exact 0x50-byte size match) - already flagged by real name in
 * this project's own dolphin/dvd/dvdlow.h comment (formerly declared there
 * as fn_800DAAEC) and referenced from dolphin/os/OSReboot.c's own comment,
 * just not independently landed until now. Clears PauseFlag and, if a pause was pending
 * (PausingFlag), resumes the state machine via stateReady().
 *
 * NonMatching (4/20 raw_bytes_match words differ - see this file's own
 * Object() comment in configure.py): real logic 100% confirmed, genuine
 * -O4 instruction-scheduling tie in which order the PauseFlag store vs
 * the PausingFlag load happen, not source-fixable so far.
 */
void DVDResume(void) {
    BOOL enabled;

    enabled = OSDisableInterrupts();
    PauseFlag = FALSE;
    if (PausingFlag != FALSE) {
        PausingFlag = FALSE;
        stateReady();
    }
    OSRestoreInterrupts(enabled);
}

extern OSThreadQueue __DVDThreadQueue;

/**
 * @note Address: 0x800DAB3C
 * @note Size: 0x27C
 * @note Match: 100.00% (fuzzy)
 *
 * Real names/bodies confirmed via exact-size match against pikmin2/
 * ac-decomp/tww's real dvd.c (DVDCancelAsync 0x27C - was already
 * real-named/scope:global in symbols.txt, just unclaimed; DVDCancel
 * 0xAC, cbForCancelSync 0x24 - formerly the MaybeWaitForDvdCommand/
 * fn_800DAE64 placeholders, size and control-flow both an exact match,
 * including the `state <= 0 || state==DVD_STATE_CANCELED` /
 * `state==DVD_STATE_COVER_CLOSED && command in {4,5,13,15}` wait-loop
 * exit conditions read directly off disasm). __DVDDequeueWaitingQueue
 * (dolphin/dvd/dvdqueue.c) takes a real `DVDQueue*`, matching the same
 * `(DVDQueue *)block` cast convention __DVDPushWaitingQueue's own real
 * callers already use elsewhere in this cluster.
 */
BOOL DVDCancelAsync(DVDCommandBlock *block, DVDCBCallback callback) {
    BOOL enabled;
    DVDLowCallback old;
    DVDCommandBlock *finished;

    enabled = OSDisableInterrupts();

    switch (block->state) {
    case -1:
    case 0:
    case 10:
        if (callback) {
            (*callback)(0, block);
        }
        break;

    case 1:
        if (Canceling) {
            OSRestoreInterrupts(enabled);
            return FALSE;
        }

        Canceling = TRUE;
        CancelCallback = callback;
        if (block->command == 4 || block->command == 1) {
            DVDLowBreak();
        }
        break;

    case 2:
        __DVDDequeueWaitingQueue((DVDQueue *)block);
        block->state = 10;
        if (block->callback) {
            (block->callback)(-3, block);
        }
        if (callback) {
            (*callback)(0, block);
        }
        break;

    case 3:
        switch (block->command) {
        case 5:
        case 4:
        case 13:
        case 15:
            if (callback) {
                (*callback)(0, block);
            }
            break;

        default:
            if (Canceling) {
                OSRestoreInterrupts(enabled);
                return FALSE;
            }
            Canceling = TRUE;
            CancelCallback = callback;
            break;
        }
        break;

    case 4:
    case 5:
    case 6:
    case 7:
    case 11:
        old = DVDLowClearCallback();
        if (old != cbForStateMotorStopped) {
            OSRestoreInterrupts(enabled);
            return FALSE;
        }

        if (block->state == 4) {
            ResumeFromHere = 3;
        }
        if (block->state == 5) {
            ResumeFromHere = 4;
        }
        if (block->state == 6) {
            ResumeFromHere = 1;
        }
        if (block->state == 11) {
            ResumeFromHere = 2;
        }
        if (block->state == 7) {
            ResumeFromHere = 7;
        }

        executing = &DummyCommandBlock;
        block->state = 10;
        if (block->callback) {
            (block->callback)(-3, block);
        }
        if (callback) {
            (callback)(0, block);
        }
        stateReady();
        break;
    }

    OSRestoreInterrupts(enabled);
    return TRUE;
}

static void cbForCancelSync(s32 result, DVDCommandBlock *block);

/**
 * @note Address: 0x800DADB8
 * @note Size: 0xAC
 * @note Match: 100% (fuzzy)
 */
s32 DVDCancel(DVDCommandBlock *block) {
    BOOL result;
    s32 state;
    u32 command;
    BOOL enabled;

    result = DVDCancelAsync(block, cbForCancelSync);
    if (result == FALSE) {
        return -1;
    }

    enabled = OSDisableInterrupts();

    for (;;) {
        state = ((volatile DVDCommandBlock *)block)->state;

        if (state == DVD_STATE_END || state == DVD_STATE_FATAL_ERROR || state == DVD_STATE_CANCELED) {
            break;
        }

        if (state == DVD_STATE_COVER_CLOSED) {
            command = ((volatile DVDCommandBlock *)block)->command;

            if (command == 4 || command == 5 || command == 13 || command == 15) {
                break;
            }
        }

        OSSleepThread(&__DVDThreadQueue);
    }

    OSRestoreInterrupts(enabled);
    return 0;
}

/**
 * @note Address: 0x800DAE64
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 */
static void cbForCancelSync(s32 result, DVDCommandBlock *block) {
    OSWakeupThread(&__DVDThreadQueue);
}
