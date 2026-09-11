#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/si.h>
#include <dolphin/pad.h>

extern u32 EnabledBits;
extern u32 WaitingBits;
extern u32 CheckingBits;
extern u32 PendingBits;
extern u32 BarrelBits;

/* PADDisable (pikmin2, Address: N/A) has no real address of its own here -
 * fully inlined into PADOriginUpdateCallback, confirmed via disasm before
 * writing (bl OSDisableInterrupts/SIDisablePolling/OSSetWirelessID/
 * OSRestoreInterrupts sequence, no out-of-line PADDisable call). Matches
 * dolphin/pad/Pad_4.c's own PADRead, which inlines this exact same helper
 * (including the BarrelBits clear pikmin2's own real PADDisable already
 * has - see that file's comment). */
static void PADDisable(s32 chan) {
    BOOL enabled;
    u32 chanBit;

    enabled = OSDisableInterrupts();

    chanBit = PAD_CHAN0_BIT >> chan;
    SIDisablePolling(chanBit);
    EnabledBits &= ~chanBit;
    WaitingBits &= ~chanBit;
    CheckingBits &= ~chanBit;
    PendingBits &= ~chanBit;
    BarrelBits &= ~chanBit;
    OSSetWirelessID(chan, 0);

    OSRestoreInterrupts(enabled);
}

/* UpdateOrigin (real address 0x800DDC7C, size 0x1A4) is still unclaimed
 * (symbols.txt: fn_800DDC7C) - disasm-confirmed structural match to
 * pikmin2's own Pad.c UpdateOrigin, not landed as C source in this pass. */
extern void fn_800DDC7C(s32 chan);

/**
 * Direct port of pikmin2's real Dolphin/pad/Pad.c PADOriginUpdateCallback -
 * confirmed via disasm cross-check against pikmin2's own source (exact
 * 0xCC-byte size match) before writing.
 */
void PADOriginUpdateCallback(s32 chan, u32 error, OSContext *context) {
    if (!(EnabledBits & (PAD_CHAN0_BIT >> chan))) {
        return;
    }

    if (!(error & (SI_ERROR_UNDER_RUN | SI_ERROR_OVER_RUN | SI_ERROR_NO_RESPONSE | SI_ERROR_COLLISION))) {
        fn_800DDC7C(chan);
    }

    if (error & SI_ERROR_NO_RESPONSE) {
        PADDisable(chan);
    }
}
