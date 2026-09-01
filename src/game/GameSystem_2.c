#include <dolphin/types.h>
#include <dolphin/pad.h>
#include <string.h>
#include "game/GameSystem.h"

/**
 * @note Address: 0x8012EE24
 * @note Size: 0x34
 *
 * True 100%.
 */
void InitPadSystem(int unused) {
    PADInit();
    memset(&PadSlotTable, 0, 0xD0);
}

/* PAD_CHAN0_BIT..PAD_CHAN3_BIT, real constant table (byte-verified: raw
 * bytes are 80000000 40000000 20000000 10000000 00000000 00000000). */
extern const u32 lbl_8025EC28[6];

/* Per-controller "connected this frame" bitmask/count, set together
 * whenever a slot's PADStatus.err is PAD_ERR_NONE or PAD_ERR_TRANSFER -
 * confirmed via disasm behavior, real names unconfirmed. */
extern u32 g_connectedPadMask;
extern u32 g_connectedPadCount;

/**
 * @note Address: 0x8012EF54
 * @note Size: 0x21C
 *
 * 98.3% - combines one frame's raw PADStatus into the richer PadSlot state:
 * synthesizes 8 extra "stick tilted past threshold" bits into the same
 * bitmask as the raw 16 hardware button bits (`held`), computes newly-
 * pressed bits (`trg`) against the previous frame, tracks per-axis stick
 * deltas, and runs a button-repeat state machine gated by `repeatEnabled`/
 * `repeatMask`/`repeatDelay`/`repeatInterval`.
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

        held = dirBits | status->button;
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

        slot->rawButton = *(u32 *) status;
        slot->rawSubstickX = *(u32 *) ((u8 *) status + 4);
        slot->rawAnalogPair = *(s32 *) &status->analogA;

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
 *
 * True 100% (with -use_lmw_stmw on). Refreshes all 4 controller slots
 * (PADRead + PADClamp + UpdatePadSlot) the
 * first time it's called with port 0 in a given frame, tracking newly-
 * disconnected controllers via lbl_8025EC28's PAD_CHANx_BIT table and
 * force-resetting them via PADReset. Always returns a pointer to the
 * combined PadSlot state for the requested port.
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
                resetMask |= lbl_8025EC28[i];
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
