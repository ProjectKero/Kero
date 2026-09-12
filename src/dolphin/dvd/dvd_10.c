#include <dolphin/types.h>
#include <dolphin/dvd.h>
#include <dolphin/dvd/dvdlow.h>
#include <dolphin/dvd/dvdstate.h>
#include <dolphin/dvd/dvdqueue.h>
#include <dolphin/os.h>

extern volatile BOOL PauseFlag;
extern volatile BOOL PausingFlag;
extern volatile BOOL FatalErrorFlag;

/**
 * @note Address: 0x800DAE90
 * @note Size: 0xF8
 *
 * Real verbatim port of pikmin2's own DVDCheckDisk (exact 0xF8-byte
 * size match, same jump-table dispatch on state+1 and the same
 * __DIRegs[1] cover-register bit tests). Landed as a dependency of
 * __OSReboot.
 */
BOOL DVDCheckDisk(void) {
    BOOL enabled;
    s32 result;
    s32 state;
    u32 coverReg;

    enabled = OSDisableInterrupts();

    if (FatalErrorFlag) {
        state = -1;
    } else if (PausingFlag) {
        state = 8;
    } else if (executing == NULL) {
        state = 0;
    } else if (executing == &DummyCommandBlock) {
        state = 0;
    } else {
        state = executing->state;
    }

    switch (state) {
    case 1:
    case 9:
    case 10:
    case 2:
        result = TRUE;
        break;

    case -1:
    case 11:
    case 7:
    case 3:
    case 4:
    case 5:
    case 6:
        result = FALSE;
        break;

    case 0:
    case 8:
        coverReg = __DIRegs[1];
        if (((coverReg >> 2) & 1) || (coverReg & 1)) {
            result = FALSE;
        } else if (ResumeFromHere != 0) {
            result = FALSE;
        } else {
            result = TRUE;
        }
    }

    OSRestoreInterrupts(enabled);

    return result;
}

/**
 * @note Address: N/A (pikmin2)
 * @note Size: 0x24
 *
 * Real Dolphin SDK static helper, inlined below into
 * DVDCancelAllAsync's own single call site (no standalone address in
 * pikmin2 either).
 */
static void DVDPause(void) {
    BOOL level;

    level = OSDisableInterrupts();
    PauseFlag = TRUE;
    if (executing == NULL) {
        PausingFlag = TRUE;
    }
    OSRestoreInterrupts(level);
}

/**
 * @note Address: N/A (pikmin2)
 * @note Size: 0x2C
 *
 * Real Dolphin SDK function (dolphin/dvd/dvd.c). Has its own separate,
 * real, non-static address elsewhere (already landed verbatim as
 * DVDResume in dolphin/dvd/dvd_1.c) - but -inline auto ALSO inlines it
 * here at this one call site inside DVDCancelAllAsync (confirmed via
 * disasm cross-check: no `bl DVDResume` appears in
 * __DVDPrepareResetAsync's compiled body, just the same
 * OSDisableInterrupts/PauseFlag/PausingFlag/stateReady/
 * OSRestoreInterrupts sequence as the real DVDResume source). Named
 * distinctly here (not `DVDResume`) to avoid a multiply-defined-symbol
 * link error against the already-landed real global of the same name.
 */
static void DVDResumeHelper(void) {
    BOOL level;

    level = OSDisableInterrupts();
    PauseFlag = FALSE;
    if (PausingFlag) {
        PausingFlag = FALSE;
        stateReady();
    }
    OSRestoreInterrupts(level);
}

/**
 * @note Address: N/A (pikmin2)
 * @note Size: 0x74
 *
 * Real Dolphin SDK static helper, inlined below into
 * __DVDPrepareResetAsync's own single call site (no standalone address
 * in pikmin2 either).
 */
static BOOL DVDCancelAllAsync(DVDCBCallback callback) {
    BOOL enabled;
    DVDCommandBlock* p;
    BOOL retVal;

    enabled = OSDisableInterrupts();
    DVDPause();

    while ((p = (DVDCommandBlock*)__DVDPopWaitingQueue()) != NULL) {
        DVDCancelAsync(p, NULL);
    }

    if (executing) {
        retVal = DVDCancelAsync(executing, callback);
    } else {
        retVal = TRUE;
        if (callback) {
            (*callback)(0, NULL);
        }
    }

    DVDResumeHelper();
    OSRestoreInterrupts(enabled);
    return retVal;
}

/**
 * @note Address: 0x800DAF88
 * @note Size: 0x11C
 *
 * Real verbatim port of pikmin2's own __DVDPrepareResetAsync (exact
 * 0x11C-byte size match). Landed as a dependency of __OSReboot.
 */
void __DVDPrepareResetAsync(DVDCBCallback callback) {
    BOOL enabled;

    enabled = OSDisableInterrupts();

    __DVDClearWaitingQueue();

    if (Canceling) {
        CancelCallback = callback;
    } else {
        if (executing) {
            executing->callback = NULL;
        }

        DVDCancelAllAsync(callback);
    }

    OSRestoreInterrupts(enabled);
}
