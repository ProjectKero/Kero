#include <dolphin/types.h>
#include <dolphin/dvd.h>
#include <dolphin/dvd/dvdlow.h>
#include <dolphin/dvd/dvdstate.h>
#include <dolphin/dvd/dvdqueue.h>
#include <dolphin/os.h>
#include <dolphin/os/OSAlarm.h>

extern volatile BOOL PauseFlag;
extern volatile BOOL PausingFlag;
extern volatile BOOL FatalErrorFlag;
extern OSAlarm ResetAlarm; /* see dolphin/dvd/DvdRuntimeState.c's own real storage definition */

/* Fused 2026-09-12 from 3 address-contiguous split files (this file's own
 * former content, dvd_10.c, DVDTestAlarm.c) spanning 0x800DAE88-0x800DB0DC
 * - all real verbatim pikmin2 dvd.c ports, each landed as an __OSReboot
 * dependency. Each piece's own "own file, not contiguous with any claimed
 * sibling" comment was true only relative to dvd_5.c/dvd_1.c specifically,
 * not to each other - they were always directly address-contiguous. */

/**
 * @note Address: 0x800DAE88
 * @note Size: 0x8
 * @note Match: 100% (fuzzy)
 *
 * Matches pikmin2's real DVDGetCurrentDiskID (`return
 * (DVDDiskID*)OSPhysicalToCached(0);`); the constant 0x80000000 folded
 * in below is that macro's compile-time result.
 */
DVDDiskID* DVDGetCurrentDiskID(void) {
    return (DVDDiskID*)OSPhysicalToCached(0);
}

/**
 * @note Address: 0x800DAE90
 * @note Size: 0xF8
 * @note Match: 85.35% (fuzzy)
 *
 * Real verbatim port of pikmin2's own DVDCheckDisk (exact 0xF8-byte
 * size match, same jump-table dispatch on state+1 and the same
 * __DIRegs[1] cover-register bit tests). Re-examined during this fusion
 * via raw_bytes_match (not just the old "TRUE 100%" claim) - actually
 * NonMatching: our compile is 244 bytes vs retail's 248, diverging from
 * the very first instruction, with a real relocation-position swap on
 * `ResumeFromHere`. Real logic/control-flow/switch-case values all
 * confirmed correct against pikmin2 - a genuine pre-existing gap this
 * cluster's old comment overclaimed, not introduced or worsened by this
 * fusion (carried over byte-identical to the pre-fusion baseline). Not
 * chased further this pass.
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
 * @note Match: 87.03% (fuzzy)
 *
 * Real verbatim port of pikmin2's own __DVDPrepareResetAsync (exact
 * 0x11C-byte size match). RE-EXAMINED (the file's earlier "just a
 * PauseFlag relocation swap" framing undersold this - 12 real word
 * diffs, not 1): (1) prologue order - retail computes `mflr r0` and
 * spills it to `0x4(r1)` BEFORE `stwu r1,-0x20(r1)` moves the stack;
 * this compile does the `stwu` first, `mflr`/spill after (mirrored in
 * the epilogue's restore order too); (2) the inlined
 * `DVDCancelAllAsync`'s `(*callback)(0, NULL)` indirect call compiles
 * via `mtlr r12`/`blrl` in retail vs this compile's `mtctr r12`/`bctrl`
 * - a different indirect-call-instruction selection for the exact same
 * C-level function-pointer call; (3) the inlined `DVDResumeHelper`
 * schedules its `PauseFlag = FALSE` store before vs after saving
 * `OSDisableInterrupts()`'s return value into its saved register. All
 * 3 are MWCC -O4 scheduling/instruction-selection choices across 2
 * inlined `static` helpers, not a logic difference (every branch
 * target and callee already confirmed correct) - not chased further
 * this pass; the prologue-order and blrl-vs-bctrl differences in
 * particular look like genuine compiler heuristics tied to this
 * specific inlining shape, worth a fresh look if this cluster is
 * revisited.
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

/**
 * @note Address: 0x800DB0A4
 * @note Size: 0x38
 * @note Match: 71.29% (fuzzy)
 *
 * Real verbatim port of pikmin2's own dvd.c __DVDTestAlarm (same exact
 * 0x38 size).
 *
 * NonMatching, same compiled size (0x38). Real logic 100% confirmed
 * correct. Retail's own prologue DEFERS its stack-frame allocation:
 * `mflr r0` comes first with no frame at all, the ResetAlarm comparison
 * runs frame-less, and `stwu r1,-8(r1)` only appears right before the
 * `bl __DVDLowTestAlarm` branch (i.e. only the path that actually needs
 * a saved LR pays for a frame) - this compile always allocates the full
 * frame up front. Tried both a ternary and an explicit if/return shape,
 * zero difference either way - a genuine -O4 conditional-frame-
 * allocation tie-break, not chased further by hand.
 */
BOOL __DVDTestAlarm(OSAlarm *alarm) {
    if (alarm == &ResetAlarm) {
        return TRUE;
    }
    return __DVDLowTestAlarm(alarm);
}
