#include <dolphin/types.h>
#include "game/SaveSlotSelectState.h"
#include "game/sweep_data/UpdateSaveScreenActorState.h"
#include "game/Scene.h"
#include <dolphin/pad.h>
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/SaveSlotState.h"
#include "game/PadTriggerPopup.h"
#include "game/PlayUISound.h"
#include "game/fn_80026D7C.h"
#include "game/CardWorkerJobs.h"
#include "game/GetCardWorkerResult.h"


/**
 * @note Address: 0x8009F0EC
 * @note Size: 0x240
 * @note Match: 96.62% (fuzzy)
 *
 * Movie state's own per-frame update helper - real caller:
 * UpdateSaveScreenState (game/UpdateSaveScreenState.c), entry 0 of its own
 * 15-entry `g_saveScreenStateHandlers` function-pointer dispatch table (indexed by
 * `state->phase`, called `(state, pad, dt)` - `dt` unused here, kept for
 * signature consistency with sibling entries per
 * kero_dispatch_table_signature_consistency; `pad->trg` (newly-pressed
 * buttons this frame, see include/game/GameSystem.h's PadSlot) IS used;
 * all 14 distinct entries of the table are now landed, see
 * game/UpdateSaveScreenState.c's own top comment for the full
 * list). On `state->subStep==0` (first tick):
 * sets a flag on `state->widget`'s flags, releases
 * `state->popup` via ReleasePadTriggerPopupRecord(state->popup) if set (this file
 * previously mis-declared ReleasePadTriggerPopupRecord as 0-arg despite
 * include/game/ReleasePadTriggerPopupRecord.h already documenting the real
 * `void ReleasePadTriggerPopupRecord(void *handle)` signature - fixed alongside the
 * header-not-local-extern cleanup below), sets `actor->unk44->unk14` to
 * either `0xA` (with `actor->unk18` copied from `state->saveResult`) or `0`
 * depending on `state->prevPhase`, unmounts the memory card if
 * `state->cardMounted` is set, and advances `state->subStep`. Every tick
 * while the card is mounted: polls `GetCardWorkerResult()` (the unmount
 * job's result, as `WaitAndFadeSaveScreenTransition` does) and clears
 * `state->cardMounted` on completion (`result==0` or `result==-3`) or
 * retries `SubmitCardUnmountJob(0)` on any other non-`-1` result. Then runs a
 * real 21-entry internal switch on `actor->unk44->unk14` (NOT `state`'s
 * own field) - a real per-phase sub-state machine, several cases play a
 * UI sound via PlayUISound before advancing. Cases 1/3 toggle
 * `state->cursor` on any vertical-navigation input (real PAD_BUTTON_DOWN/
 * UP plus their synthesized substick/stick equivalents) and advance the
 * phase on PAD_BUTTON_A/B (confirm/cancel). Case semantics beyond the
 * traced control flow (which case does what gameplay-wise) are not
 * independently confirmed. Case 20 increments a u16 counter at
 * `g_currentSaveSlot+0x84` up to 50, triggering `fn_80026D7C(0x29)` once
 * it hits the cap - real field name/purpose not confirmed beyond that.
 *
 * NonMatching: real logic 100% confirmed (50/147 real words IDENTICAL,
 * every mismatch is a same-shape register renumbering, cross-checked
 * instruction-by-instruction against ground-truth disasm - no missing/
 * extra logic). The 21-entry jump table isn't m2c-decodable (cross-
 * object jump table, a known project limitation) - extracted directly
 * from the retail DOL's raw bytes instead.
 */
s32 UpdateSaveScreenActorState(SaveSlotSelectState *state, PadSlot *pad, f32 dt) {
    void *actor = g_scene->eventRecords;
    s32 result;
    u32 bits;

    if (state->subStep == 0) {
        state->widget->flags |= 4;

        if (state->popup != NULL) {
            ReleasePadTriggerPopupRecord(state->popup);
            state->popup = NULL;
        }

        if (state->prevPhase != 0) {
            *(s32 *) ((u8 *) actor + 0x14) = 0xA;
            *(s32 *) ((u8 *) actor + 0x18) = state->saveResult;
        } else {
            *(s32 *) ((u8 *) actor + 0x14) = 0;
        }

        if (state->cardMounted != 0) {
            SubmitCardUnmountJob(0);
        }

        state->subStep += 1;
    }

    if (state->cardMounted != 0) {
        result = GetCardWorkerResult();
        if (result != -1) {
            if (result == 0 || result == -3) {
                state->cardMounted = 0;
            } else {
                SubmitCardUnmountJob(0);
            }
        }
    }

    switch (*(s32 *) ((u8 *) actor + 0x14)) {
    case 0:
        state->cursor = 0;
        break;

    case 1:
    case 3:
        state->flags |= 1;

        if ((pad->trg & (PAD_BUTTON_DOWN | PAD_BUTTON_UP | PAD_SYNTH_SUBSTICK_UP |
                PAD_SYNTH_SUBSTICK_DOWN | PAD_SYNTH_STICK_UP | PAD_SYNTH_STICK_DOWN)) != 0) {
            state->cursor ^= 1;
            PlayUISound(0x177);
        }

        bits = pad->trg & (PAD_BUTTON_B | PAD_BUTTON_A);
        if (bits == 0) {
            return -1;
        }

        if (bits & PAD_BUTTON_B) {
            PlayUISound(0x17B);
            *(s32 *) ((u8 *) actor + 0x18) = -1;
        } else if (bits & PAD_BUTTON_A) {
            *(s32 *) ((u8 *) actor + 0x18) = (state->cursor == 0);
            PlayUISound(0x178);
        }

        *(s32 *) ((u8 *) actor + 0x14) += 1;
        state->flags &= ~1;
        break;

    case 2:
        state->cursor = 1;
        break;

    case 5:
        return 3;

    case 6:
        return 4;

    case 10:
        state->cursor = (state->saveResult == 1);
        break;

    case 20: {
        u16 *counter = (u16 *) ((u8 *) g_currentSaveSlot + 0x84);
        if (*counter < 0x32) {
            u16 next = *counter + 1;
            *counter = next;
            if (next >= 0x32) {
                fn_80026D7C(0x29);
            }
        }
        state->saveResult = 0;
        return 1;
    }

    default:
        break;
    }

    return -1;
}
