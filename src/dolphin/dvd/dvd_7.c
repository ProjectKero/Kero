#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include <dolphin/dvd/dvdlow.h>
#include <dolphin/dvd/dvdqueue.h>
#include "dolphin/dvd/dvdstate.h"
#include "dolphin/dvd/cbForStateMotorStopped.h"

/* Own file, address-contiguous with dvd_1.c's own end (DVDResume ends at
 * 0x800DAB3C, exactly where this file's DVDCancelAsync begins - see that
 * file's own comment) and with dvd_9.c's own start (this file's own end,
 * 0x800DAE88, is exactly DVDGetCurrentDiskID's start). Real names/bodies
 * confirmed via exact-size match against pikmin2/ac-decomp/tww's real
 * dvd.c (DVDCancelAsync 0x27C - was already real-named/scope:global in
 * symbols.txt, just unclaimed; DVDCancel 0xAC, cbForCancelSync 0x24 -
 * formerly the MaybeWaitForDvdCommand/fn_800DAE64 placeholders, size and
 * control-flow both an exact match, including the `state <= 0 ||
 * state==DVD_STATE_CANCELED` / `state==DVD_STATE_COVER_CLOSED &&
 * command in {4,5,13,15}` wait-loop exit conditions read directly off
 * disasm). __DVDDequeueWaitingQueue is still an unconfirmed placeholder
 * (dolphin/sweep/sweep_800DB274.c) - called here via its existing
 * `void *arg0` signature rather than renamed/retyped, out of this file's
 * scope. */

/* real signature unconfirmed (still unclaimed, dolphin/sweep/sweep_800DB274.c) -
 * called here via its existing `void *arg0` shape rather than
 * renamed/retyped, out of this file's scope. */
extern s32 __DVDDequeueWaitingQueue(void *arg0);

extern OSThreadQueue __DVDThreadQueue;

/**
 * @note Address: 0x800DAB3C
 * @note Size: 0x27C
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
        __DVDDequeueWaitingQueue(block);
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
 */
static void cbForCancelSync(s32 result, DVDCommandBlock *block) {
    OSWakeupThread(&__DVDThreadQueue);
}
