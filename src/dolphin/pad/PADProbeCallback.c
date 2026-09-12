#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/si.h>
#include <dolphin/pad.h>
#include <string.h>

extern PADStatus Origin[SI_MAX_CHAN];
extern u32 EnabledBits;
extern u32 WaitingBits;
extern u32 ResettingBits;
extern s32 ResettingChan;
extern u32 AnalogMode;

/* PADEnable (pikmin2, Address: N/A) has no real address of its own here -
 * fully inlined, matching dolphin/pad/Pad_8.c's own local copy exactly
 * (same-translation-unit inlining requires each caller's own copy, see
 * this project's kero_sdk_gap_lifting_technique memory). */
static void PADEnable(s32 chan) {
    u32 cmd;
    u32 chanBit;
    u32 data[2];

    chanBit = PAD_CHAN0_BIT >> chan;
    EnabledBits |= chanBit;
    SIGetResponse(chan, data);
    cmd = (0x40 << 16) | AnalogMode;
    SISetCommand(chan, cmd);
    SIEnablePolling(EnabledBits);
}

/* DoReset (pikmin2, Address: N/A) has no real address of its own here -
 * fully inlined, matching dolphin/pad/Pad_3.c's own no-arg local copy. */
static void DoReset(void) {
    u32 chanBit;

    ResettingChan = __cntlzw(ResettingBits);
    if (ResettingChan == 32) {
        return;
    }

    chanBit = PAD_CHAN0_BIT >> ResettingChan;
    ResettingBits &= ~chanBit;

    memset(&Origin[ResettingChan], 0, sizeof(PADStatus));
    SIGetTypeAsync(ResettingChan, (SITypeAndStatusCallback) PADTypeAndStatusCallback);
}

/**
 * @note Address: 0x800DDFB0
 * @note Size: 0xD8
 *
 * Real Dolphin SDK function (pikmin2's own static PADProbeCallback,
 * 0x800F3874) - found by searching a previously fully-unclaimed gap
 * already flagged as a disasm-confirmed structural/size match in
 * dolphin/pad/Pad_8.c's own comment (which declared it as the extern
 * placeholder `fn_800DDFB0` without landing real C source). Direct
 * port of pikmin2's real source.
 */
void PADProbeCallback(s32 chan, u32 error, OSContext *context) {
    if (!(error & (SI_ERROR_UNDER_RUN | SI_ERROR_OVER_RUN | SI_ERROR_NO_RESPONSE | SI_ERROR_COLLISION))) {
        PADEnable(ResettingChan);
        WaitingBits |= PAD_CHAN0_BIT >> ResettingChan;
    }
    DoReset();
}
