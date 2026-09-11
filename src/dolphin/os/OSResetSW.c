#include <dolphin/types.h>
#include <dolphin/os/OSInterrupt.h>
#include <dolphin/os/OSTime.h>
#include <dolphin/os/OSContext.h>
#include <dolphin/os/OSUtil.h>

typedef void (*OSResetCallback)(void);

OSResetCallback ResetCallback;
BOOL Down;
BOOL LastState;
extern OSTime HoldUp; /* real storage still in the unclaimed retail passthrough blob - not defined here, matching __piReg/__cpReg (see GXFifo.c) */
extern OSTime HoldDown; /* real storage still in the unclaimed retail passthrough blob - not defined here, matching __piReg/__cpReg (see GXFifo.c) */

/* Real SDK global `GameChoice`, already given its own real fixed address
 * elsewhere (see e.g. dolphin/card/CARDMount.c) - each TU that touches it
 * declares its own extern AT_ADDRESS rather than sharing one header. */
extern u8 GameChoice AT_ADDRESS(0x800030E3);

void __OSResetSWInterruptHandler(__OSInterrupt interrupt, OSContext *context) {
    OSResetCallback callback;

    HoldDown = __OSGetSystemTime();
    while (__OSGetSystemTime() - HoldDown < OSMicrosecondsToTicks(100) && !(__PIRegs[PI_INTRPT_SRC] & PI_INTRPT_RSWST)) {
        ;
    }
    if (!(__PIRegs[PI_INTRPT_SRC] & PI_INTRPT_RSWST)) {
        LastState = Down = TRUE;
        __OSMaskInterrupts(OS_INTERRUPTMASK_PI_RSW);
        if (ResetCallback) {
            callback = ResetCallback;
            ResetCallback = NULL;
            callback();
        }
    }
    __PIRegs[PI_INTRPT_SRC] = 2;
}

/**
 * @note Address: 0x800D4CA4
 * @note Size: 0x298
 *
 * Confirmed real name/behavior via pikmin2's real OSRtc.c/OSResetSW.c pair
 * (byte-identical Dolphin SDK build - see kero_pikmin2_sdk_match memory) and
 * disasm-verified against this file's own ground truth: the reset-combo
 * mask is `GameChoice & 0x1F` (pikmin2's real constant), NOT tww/ac-decomp's
 * newer `& 0x3F` - confirmed via the real `clrlwi. r0, r0, 27` (keeps only
 * the low 5 bits) at this function's retail address.
 */
BOOL OSGetResetButtonState(void) {
    BOOL enabled = OSDisableInterrupts();
    BOOL state;
    OSTime now = __OSGetSystemTime();
    u32 reg = __PIRegs[PI_INTRPT_SRC];

    if (!(reg & PI_INTRPT_RSWST)) {
        if (!Down) {
            Down = TRUE;
            state = HoldUp ? TRUE : FALSE;
            HoldDown = now;
        } else {
            state = HoldUp || (OSMicrosecondsToTicks(100) < now - HoldDown)
                        ? TRUE
                        : FALSE;
        }
    } else if (Down) {
        Down = FALSE;
        state = LastState;
        if (state) {
            HoldUp = now;
        } else {
            HoldUp = 0;
        }
    } else if (HoldUp && (now - HoldUp < OSMillisecondsToTicks(40))) {
        state = TRUE;
    } else {
        state = FALSE;
        HoldUp = 0;
    }

    LastState = state;

    if (GameChoice & 0x1F) {
        OSTime fire = (GameChoice & 0x1F) * 60;
        fire = __OSStartTime + OSSecondsToTicks(fire);
        if (fire < now) {
            now -= fire;
            now = OSTicksToSeconds(now) / 2;
            if ((now & 1) == 0) {
                state = TRUE;
            } else {
                state = FALSE;
            }
        }
    }

    OSRestoreInterrupts(enabled);
    return state;
}
