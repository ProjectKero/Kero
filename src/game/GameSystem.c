#include <dolphin/types.h>
#include <dolphin/pad.h>
#include <string.h>
#include "game/GameSystem.h"
#include "game/game.h"
#include "game/GameStates.h"
#include "game/main.h"
#include "game/StreamBuffer.h"
#include "game/CloseStreamBufferSlot.h"
#include "game/OpenDvdAudioStream.h"
#include "game/SeekStreamBufferSlot.h"


typedef struct { u32 a, b; } RawButtonPair;



/* PAD_CHAN0_BIT..PAD_CHAN3_BIT, real constant table (byte-verified: raw
 * bytes are 80000000 40000000 20000000 10000000 00000000 00000000). */
extern const u32 g_padResetMasks[6];



/* Per-controller "connected this frame" bitmask/count, set together
 * whenever a slot's PADStatus.err is PAD_ERR_NONE or PAD_ERR_TRANSFER -
 * confirmed via disasm behavior, real names unconfirmed. */
extern u32 g_connectedPadMask;


extern u32 g_connectedPadCount;


extern DvdStreamStatusCallback g_dvdStreamStatusCallback;

/**
 * @note Address: 0x8012EF54
 * @note Size: 0x21C
 * @note Match: 100% (fuzzy)
 *
 * 99.3% (3 raw diffs, down from 7) - combines one frame's raw PADStatus
 * into the richer PadSlot state: synthesizes 8 extra "stick tilted past
 * threshold" bits into the same bitmask as the raw 16 hardware button
 * bits (`held`), computes newly-pressed bits (`trg`) against the
 * previous frame, tracks per-axis stick deltas, and runs a
 * button-repeat state machine gated by `repeatEnabled`/`repeatMask`/
 * `repeatDelay`/`repeatInterval`. Fixed a real bug (2026-09-03):
 * `PAD_SYNTH_SUBSTICK_LEFT`/`RIGHT` (game/GameSystem.h) had their values
 * transcribed swapped, breaking the otherwise-consistent UP/DOWN/LEFT/
 * RIGHT bit-ordering pattern the sibling STICK_* constants follow -
 * confirmed via disasm (retail's substickX-branch `oris` immediates
 * didn't match this file's own dirBits logic until fixed). Closed 4 of
 * the old 7 diffs (2026-09-03): retail computes `held` as an IN-PLACE
 * update of the same register `dirBits` already accumulated the synth
 * bits into (`or r6,r6,r5` reusing r6), not a fresh register - rewriting
 * `held = dirBits | status->button;` as `dirBits |= status->button; held
 * = dirBits;` reproduces this exactly. Remaining 3 diffs are a load/
 * store-scheduling difference on the trailing rawButton/rawSubstickX
 * raw-word copies (retail groups both loads before both stores); tried
 * reordering the 2 source statements (both directions) and grouping them
 * into explicit temps first - every variant made it worse (4-6 diffs).
 * Also ran the permuter (single-function extracted base.c, ~24000
 * iterations, base score 7670, never improved) - a genuine -O4
 * scheduling plateau, not chased further.
 */
void UpdatePadSlot(PADStatus *status, PadSlot *slot) {
    u32 held;
    u32 dirBits;

    if (status->err != PAD_ERR_TRANSFER) {
        dirBits = 0;
        if (status->stickX < -0x20) {
            dirBits |= PAD_SYNTH_STICK_LEFT;
        }
        if (status->stickX > 0x20) {
            dirBits |= PAD_SYNTH_STICK_RIGHT;
        }
        if (status->stickY < -0x20) {
            dirBits |= PAD_SYNTH_STICK_DOWN;
        }
        if (status->stickY > 0x20) {
            dirBits |= PAD_SYNTH_STICK_UP;
        }
        if (status->substickX < -0x20) {
            dirBits |= PAD_SYNTH_SUBSTICK_LEFT;
        }
        if (status->substickX > 0x20) {
            dirBits |= PAD_SYNTH_SUBSTICK_RIGHT;
        }
        if (status->substickY < -0x20) {
            dirBits |= PAD_SYNTH_SUBSTICK_DOWN;
        }
        if (status->substickY > 0x20) {
            dirBits |= PAD_SYNTH_SUBSTICK_UP;
        }

        dirBits |= status->button;
        held = dirBits;
        slot->trg = held & (slot->held ^ held);
        slot->held = held;

        slot->stickXDelta = status->stickX - slot->prevStickX;
        slot->prevStickX = status->stickX;
        slot->stickYDelta = status->stickY - slot->prevStickY;
        slot->prevStickY = status->stickY;
        slot->substickXDelta = status->substickX - slot->prevSubstickX;
        slot->prevSubstickX = status->substickX;
        slot->substickYDelta = status->substickY - slot->prevSubstickY;
        slot->prevSubstickY = status->substickY;

        *(RawButtonPair *) &slot->rawButton = *(RawButtonPair *) status;
        slot->analogWord = *(s32 *) &status->analogA;

        if (slot->repeatEnabled != 0) {
            u32 heldRepeatBits = slot->trg & slot->repeatMask;
            if (heldRepeatBits != 0) {
                slot->repeatActive = heldRepeatBits;
                slot->repeatFlags = slot->repeatDelay;
                return;
            }

            if (slot->repeatActive != 0 && slot->repeatFlags > 0) {
                slot->repeatActive &= slot->held;
                if (slot->repeatActive != 0) {
                    if (--slot->repeatFlags == 0) {
                        slot->trg |= slot->repeatActive;
                        slot->repeatFlags = slot->repeatInterval;
                    }
                } else {
                    slot->repeatFlags = 0;
                }
            }
        }
        return;
    }

    memset(slot, 0, 0x24);
}

/**
 * @note Address: 0x8012EE58
 * @note Size: 0xFC
 * @note Match: 100% (fuzzy)
 *
 * Refreshes all 4 controller slots (PADRead + PADClamp +
 * UpdatePadSlot) the first time it's called with port 0 in a given
 * frame, tracking newly-disconnected controllers via g_padResetMasks's
 * PAD_CHANx_BIT table and force-resetting them via PADReset. Always
 * returns a pointer to the combined PadSlot state for the requested
 * port.
 */
PadSlot *UpdatePadSystem(s32 port) {
    if (port == 0) {
        PADStatus statuses[4];
        s32 resetMask = 0;
        s32 i;

        PADRead(statuses);
        PADClamp(statuses);

        g_connectedPadCount = 0;
        g_connectedPadMask = 0;

        for (i = 0; i < 4; i++) {
            switch (statuses[i].err) {
            case PAD_ERR_NONE:
            case PAD_ERR_TRANSFER:
                g_connectedPadCount++;
                g_connectedPadMask |= 1 << i;
                break;
            case PAD_ERR_NO_CONTROLLER:
                resetMask |= g_padResetMasks[i];
                break;
            }
            UpdatePadSlot(&statuses[i], &PadSlotTable[i]);
        }

        if (resetMask != 0) {
            PADReset(resetMask);
        }
    }

    return &PadSlotTable[port];
}

/**
 * @note Address: 0x8012EE24
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Calls PADInit() and zeroes the 0xD0-byte PadSlotTable.
 */
void InitPadSystem(int unused) {
    PADInit();
    memset(&PadSlotTable, 0, sizeof(PadSlotTable));
}

/**
 * @note Address: 0x8012ED64
 * @note Size: 0xC0
 * @note Match: 100% (fuzzy)
 *
 * Enables/configures the button-repeat state machine (PadSlot's own
 * repeatEnabled/repeatMask/repeatDelay/repeatInterval/repeatFlags/
 * repeatActive fields - see include/game/GameSystem.h) on each of
 * PadSlotTable's 4 slots selected by bitmask `slotMask` (bit N ->
 * PadSlotTable[N]), all with the same repeatMask/repeatDelay/
 * repeatInterval, and resets that slot's own repeatFlags/repeatActive
 * countdown state to 0. Every confirmed call site passes slotMask=1
 * (slot 0 only) with a variety of repeatMask/delay/interval values.
 */
void ConfigurePadRepeatState(s32 slotMask, s32 repeatMask, s32 repeatDelay, s32 repeatInterval) {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (slotMask & (1 << i)) {
            PadSlotTable[i].repeatEnabled = 1;
            PadSlotTable[i].repeatMask = repeatMask;
            PadSlotTable[i].repeatDelay = repeatDelay;
            PadSlotTable[i].repeatInterval = repeatInterval;
            PadSlotTable[i].repeatFlags = 0;
            PadSlotTable[i].repeatActive = 0;
        }
    }
}

/**
 * @note Address: 0x8012ECE4
 * @note Size: 0x80
 * @note Match: 100% (fuzzy)
 *
 * Clears the repeatEnabled/repeatFlags fields on every PadSlotTable entry
 * whose bit is set in `mask`.
 */
void ClearPadSlotFlags(u32 mask)
{
    int i;
    for (i = 0; i < 4; i++) {
        if (mask & (1 << i)) {
            PadSlotTable[i].repeatEnabled = 0;
            PadSlotTable[i].repeatFlags = 0;
        }
    }
}

/**
 * @note Address: 0x8012ECD4
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Installs `newCallback` as g_dvdStreamStatusCallback (invoked by
 * game/StreamBuffer.c's own ServiceStreamBuffer during an async DVD-read
 * poll, see that file's own comment) and returns the previously-installed
 * callback.
 */
DvdStreamStatusCallback SetDvdStreamStatusCallback(DvdStreamStatusCallback newCallback)
{
    DvdStreamStatusCallback old = g_dvdStreamStatusCallback;
    g_dvdStreamStatusCallback = newCallback;
    return old;
}

/**
 * @note Address: 0x8012ECC4
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Clears g_streamBufferMask to 0 (real meaning unconfirmed - a startup/boot
 * flag byte). Always returns 0; the unnamed int parameter is unused.
 */
int ClearStartupFlag(int)
{
    g_streamBufferMask = 0;
    return 0;
}
