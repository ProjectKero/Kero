#include <dolphin/types.h>
#include <dolphin/pad.h>
#include "game/GetNextPadSlot.h"
#include "game/GetPrevPadSlot.h"
#include "game/GetConnectedPadSlot.h"
#include "game/UpdateVsArenaSetupState.h"
#include "game/GameSystem.h"

/* PadSlot::rawAnalogPair (game/GameSystem.h) is a raw 32-bit copy of
 * PADStatus starting at `analogA` (see game/GameSystem_2.c's own
 * UpdatePadSlot: `slot->rawAnalogPair = *(s32 *) &status->analogA;`) -
 * i.e. byte layout analogA/analogB/err/pad. PADStatus.err therefore
 * survives at PadSlot+0x22 (0x20 + 2), confirmed via this cluster's own
 * disasm (`lbz r0, 0x22(slot); extsb r0, r0; cmpwi r0, -1`). */
static s8 PadSlotErr(PadSlot *slot) {
    return ((s8 *) &slot->rawAnalogPair)[2];
}

static s32 NextPadSlotCandidate(s32 padSlot) {
    switch (padSlot) {
    case 0:
    case 1:
    case 2:
        return padSlot + 1;
    case 3:
        return 5;
    default:
        return 0;
    }
}

static s32 PrevPadSlotCandidate(s32 padSlot) {
    switch (padSlot) {
    case 0:
        return 5;
    case 1:
    case 2:
    case 3:
        return padSlot - 1;
    default:
        return 3;
    }
}

/**
 * @note Address: 0x800C2E80
 * @note Size: 0x80
 * @note Match: 100% (fuzzy)
 *
 * VS Arena ENTRY screen's "next controller/COM assignment" cursor
 * cycler. Advances `padSlot` through 0->1->2->3->5->0->... (skipping the
 * unused index 4 - only 4 real physical ports exist), then rejects any
 * candidate physical port (0-3) that isn't actually connected this frame
 * (NULL `state->pads[]` entry, or a disconnected PADStatus.err) by
 * retrying with the next candidate in the same cycle. Candidate 5
 * ("COM") is always accepted without a `state->pads[]` lookup.
 */
s32 GetNextPadSlot(VsArenaSetupState *state, s32 padSlot) {
    s32 candidate = padSlot;
    PadSlot *slot;

    for (;;) {
        candidate = NextPadSlotCandidate(candidate);

        if (candidate < 4) {
            if ((u32) candidate > 3) {
                slot = NULL;
            } else {
                /* The `slot == NULL` arm below is a no-op re-assignment -
                 * kept because retail's own real object code has a
                 * genuine standalone "slot = NULL" + branch for this
                 * exact case (not simply falling through), confirmed via
                 * disasm; writing this as a plain `if (slot != NULL)`
                 * wrapper instead compiles to fewer real instructions
                 * than retail. */
                slot = state->pads[candidate];
                if (slot == NULL) {
                    slot = NULL;
                } else if (PadSlotErr(slot) == PAD_ERR_NO_CONTROLLER) {
                    slot = NULL;
                }
            }
            if (slot == NULL) {
                continue;
            }
        }
        return candidate;
    }
}

/**
 * @note Address: 0x800C2F00
 * @note Size: 0x80
 * @note Match: 100% (fuzzy)
 *
 * VS Arena ENTRY screen's "previous controller/COM assignment" cursor
 * cycler - the decrement counterpart of GetNextPadSlot above. Cycles
 * 0<-1<-2<-3<-5<-0<-... (same skipped index 4), with the same
 * connectivity-retry logic.
 */
s32 GetPrevPadSlot(VsArenaSetupState *state, s32 padSlot) {
    s32 candidate = padSlot;
    PadSlot *slot;

    for (;;) {
        candidate = PrevPadSlotCandidate(candidate);

        if (candidate < 4) {
            if ((u32) candidate > 3) {
                slot = NULL;
            } else {
                slot = state->pads[candidate];
                if (slot == NULL) {
                    slot = NULL;
                } else if (PadSlotErr(slot) == PAD_ERR_NO_CONTROLLER) {
                    slot = NULL;
                }
            }
            if (slot == NULL) {
                continue;
            }
        }
        return candidate;
    }
}

/**
 * @note Address: 0x800C2F80
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Returns `state->pads[padIndex]` only if `padIndex` is a real physical
 * port index (0-3) AND that port is actually connected this frame (non-
 * NULL, PADStatus.err != PAD_ERR_NO_CONTROLLER) - NULL otherwise. Used
 * both to fetch a connected pad's input and, via its NULL/non-NULL
 * result alone, as a plain "is this index a connected controller"
 * predicate (VsArenaStateCluster.c's own ENTRY/ASSIGN-PLAYERS join
 * scans).
 */
PadSlot *GetConnectedPadSlot(VsArenaSetupState *state, s32 padIndex) {
    PadSlot *slot;

    if ((u32) padIndex > 3) {
        return NULL;
    }
    slot = state->pads[padIndex];
    if (slot == NULL) {
        return NULL;
    }
    if (PadSlotErr(slot) == PAD_ERR_NO_CONTROLLER) {
        return NULL;
    }
    return slot;
}
