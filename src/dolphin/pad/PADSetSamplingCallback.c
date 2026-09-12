#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/si.h>
#include <dolphin/pad.h>

extern u32 ResettingBits;
extern s32 ResettingChan;

static PADSamplingCallback SamplingCallback;

/**
 * @note Address: N/A (pikmin2)
 * @note Size: 0x64
 *
 * Real Dolphin SDK function (dolphin/pad/Pad.c), inlined into PADOnReset
 * below (no standalone address in pikmin2 either).
 */
BOOL PADSync(void) {
    return ResettingBits == 0 && ResettingChan == 32 && !SIBusy();
}

static void SamplingHandler(__OSInterrupt interrupt, OSContext *context);

/**
 * @note Address: 0x800DF4A4
 * @note Size: 0xBC
 *
 * First-time decompile of a previously fully-unclaimed gap. Direct
 * port of pikmin2's real static `OnReset` (renamed `PADOnReset` here -
 * `OnReset` collides with a real, unrelated OSAlarm.c function of the
 * same name) - confirmed via disasm cross-check against pikmin2's own
 * source (exact 0xBC-byte size match, same `PADSync` inlining and
 * `PAD_CHAN0_BIT|PAD_CHAN1_BIT|PAD_CHAN2_BIT|PAD_CHAN3_BIT` ==
 * 0xF0000000 literal). Kept as a real global function (not `static`
 * like pikmin2's own source) since Kero's own retail ResetFunctionInfo
 * table (a data blob in a different translation unit) takes its
 * address directly by name.
 */
BOOL PADOnReset(BOOL f) {
    static BOOL recalibrated = FALSE;
    BOOL sync;

    if (SamplingCallback) {
        PADSetSamplingCallback(NULL);
    }

    if (!f) {
        sync = PADSync();
        if (!recalibrated && sync) {
            recalibrated = PADRecalibrate(PAD_CHAN0_BIT | PAD_CHAN1_BIT | PAD_CHAN2_BIT | PAD_CHAN3_BIT);
            return FALSE;
        }
        return sync;
    } else {
        recalibrated = FALSE;
    }

    return TRUE;
}

/**
 * @note Address: 0x800DF560
 * @note Size: 0x60
 *
 * Direct port of pikmin2's real static SamplingHandler - confirmed via
 * disasm cross-check against pikmin2's own source (exact 0x60-byte
 * size match).
 */
static void SamplingHandler(__OSInterrupt interrupt, OSContext *context) {
    OSContext exceptionContext;

    if (SamplingCallback) {
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        SamplingCallback();
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
    }
}

/**
 * @note Address: 0x800DF5C0
 * @note Size: 0x54
 *
 * Direct port of pikmin2's real PADSetSamplingCallback - confirmed via
 * disasm cross-check against pikmin2's own source (exact 0x54-byte
 * size match).
 */
PADSamplingCallback PADSetSamplingCallback(PADSamplingCallback callback) {
    PADSamplingCallback prev;

    prev = SamplingCallback;
    SamplingCallback = callback;
    if (callback) {
        SIRegisterPollingHandler(SamplingHandler);
    } else {
        SIUnregisterPollingHandler(SamplingHandler);
    }

    return prev;
}
