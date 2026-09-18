#include <dolphin/types.h>
#include "game/ActorManager.h"
#include <dolphin/pad.h>
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/SaveSlotState.h"
#include "game/ReleasePadTriggerPopupRecord.h"
#include "game/PlayUISound.h"
#include "game/fn_80026D7C.h"
#include "game/CardWorkerJobs.h"
#include "game/MaybeGetConfigField0x30.h"


/**
 * @note Address: 0x8009F0EC
 * @note Size: 0x240
 * @note Match: 96.62% (fuzzy)
 *
 * Movie state's own per-frame update helper - real caller:
 * MaybeUpdateSaveScreenState (game/MaybeUpdateSaveScreenState.c), entry 0 of its own
 * 15-entry `g_saveScreenStateHandlers` function-pointer dispatch table (indexed by
 * `state->unk0`, called `(state, pad, dt)` - `dt` unused here, kept for
 * signature consistency with sibling entries per
 * kero_dispatch_table_signature_consistency; `pad->trg` (newly-pressed
 * buttons this frame, see include/game/GameSystem.h's PadSlot) IS used;
 * all 14 distinct entries of the table are now landed, see
 * game/MaybeUpdateSaveScreenState.c's own top comment for the full
 * list). On `state->unk2==0` (first tick):
 * sets a flag on `state->unk10`'s own `+0x20` field, releases
 * `state->unk14` via ReleasePadTriggerPopupRecord(state->unk14) if set (this file
 * previously mis-declared ReleasePadTriggerPopupRecord as 0-arg despite
 * include/game/ReleasePadTriggerPopupRecord.h already documenting the real
 * `void ReleasePadTriggerPopupRecord(void *handle)` signature - fixed alongside the
 * header-not-local-extern cleanup below), sets `actor->unk44->unk14` to
 * either `0xA` (with `actor->unk18` copied from `state->unk71`) or `0`
 * depending on `state->unk1`, starts movie playback if `state->unk6C` is
 * set, and advances `state->unk2`. Every tick: polls `MaybeGetConfigField0x30()`
 * (same movie-playback-status poll `WaitAndFadeSaveScreenTransition` uses) and clears
 * `state->unk6C` on completion (`result==0` or `result==-3`) or restarts
 * playback (`SubmitCardUnmountJob(0)`) on any other non-`-1` result. Then runs a
 * real 21-entry internal switch on `actor->unk44->unk14` (NOT `state`'s
 * own field) - a real per-phase sub-state machine, several cases play a
 * UI sound via MaybePlayUISound before advancing. Cases 1/3 toggle
 * `state->unk3` on any vertical-navigation input (real PAD_BUTTON_DOWN/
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
s32 UpdateSaveScreenActorState(void *state, PadSlot *pad, f32 dt) {
    void *actor = g_actorManager->eventRecords;
    s32 result;
    u32 bits;

    if (*(u8 *) ((u8 *) state + 2) == 0) {
        void *rec = *(void **) ((u8 *) state + 0x10);
        *(u16 *) ((u8 *) rec + 0x20) |= 4;

        if (*(void **) ((u8 *) state + 0x14) != NULL) {
            ReleasePadTriggerPopupRecord(*(void **) ((u8 *) state + 0x14));
            *(void **) ((u8 *) state + 0x14) = NULL;
        }

        if (*(u8 *) ((u8 *) state + 1) != 0) {
            *(s32 *) ((u8 *) actor + 0x14) = 0xA;
            *(s32 *) ((u8 *) actor + 0x18) = *(u8 *) ((u8 *) state + 0x71);
        } else {
            *(s32 *) ((u8 *) actor + 0x14) = 0;
        }

        if (*(u8 *) ((u8 *) state + 0x6C) != 0) {
            SubmitCardUnmountJob(0);
        }

        *(u8 *) ((u8 *) state + 2) += 1;
    }

    if (*(u8 *) ((u8 *) state + 0x6C) != 0) {
        result = MaybeGetConfigField0x30();
        if (result != -1) {
            if (result == 0 || result == -3) {
                *(u8 *) ((u8 *) state + 0x6C) = 0;
            } else {
                SubmitCardUnmountJob(0);
            }
        }
    }

    switch (*(s32 *) ((u8 *) actor + 0x14)) {
    case 0:
        *(u8 *) ((u8 *) state + 3) = 0;
        break;

    case 1:
    case 3:
        *(u32 *) ((u8 *) state + 4) |= 1;

        if ((pad->trg & (PAD_BUTTON_DOWN | PAD_BUTTON_UP | PAD_SYNTH_SUBSTICK_UP |
                PAD_SYNTH_SUBSTICK_DOWN | PAD_SYNTH_STICK_UP | PAD_SYNTH_STICK_DOWN)) != 0) {
            *(u8 *) ((u8 *) state + 3) ^= 1;
            MaybePlayUISound(0x177);
        }

        bits = pad->trg & (PAD_BUTTON_B | PAD_BUTTON_A);
        if (bits == 0) {
            return -1;
        }

        if (bits & PAD_BUTTON_B) {
            MaybePlayUISound(0x17B);
            *(s32 *) ((u8 *) actor + 0x18) = -1;
        } else if (bits & PAD_BUTTON_A) {
            *(s32 *) ((u8 *) actor + 0x18) = (*(u8 *) ((u8 *) state + 3) == 0);
            MaybePlayUISound(0x178);
        }

        *(s32 *) ((u8 *) actor + 0x14) += 1;
        *(u32 *) ((u8 *) state + 4) &= ~1;
        break;

    case 2:
        *(u8 *) ((u8 *) state + 3) = 1;
        break;

    case 5:
        return 3;

    case 6:
        return 4;

    case 10:
        *(u8 *) ((u8 *) state + 3) = (*(u8 *) ((u8 *) state + 0x71) == 1);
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
        *(u8 *) ((u8 *) state + 0x71) = 0;
        return 1;
    }

    default:
        break;
    }

    return -1;
}
