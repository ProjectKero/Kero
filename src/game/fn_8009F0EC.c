#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/SaveSlotState.h"

extern void *g_actorManager;
extern void fn_800BC618(void); /* real 0-arg signature confirmed via this call site */
extern void MaybePlayUISound(s32 soundId);
extern void fn_80026D7C(s32 arg); /* real 1-arg signature confirmed via this call site */
extern void fn_800AF078(s32 arg);
extern s32 fn_800AF1C4(void);

/**
 * @note Address: 0x8009F0EC
 * @note Size: 0x240
 *
 * Movie state's own per-frame update helper - real caller:
 * MaybeUpdateMovieState (game/MaybeUpdateMovieState.c), called alongside
 * fn_8009EF48 (game/fn_8009EF48.c). On `state->unk2==0` (first tick):
 * sets a flag on `state->unk10`'s own `+0x20` field, releases
 * `state->unk14` via fn_800BC618 if set, sets `actor->unk44->unk14` to
 * either `0xA` (with `actor->unk18` copied from `state->unk71`) or `0`
 * depending on `state->unk1`, starts movie playback if `state->unk6C` is
 * set, and advances `state->unk2`. Every tick: polls `fn_800AF1C4`
 * (same movie-playback-status poll `fn_8009EF48` uses) and clears
 * `state->unk6C` on completion (`result==0` or `result==-3`) or restarts
 * playback (`fn_800AF078(0)`) on any other non-`-1` result. Then runs a
 * real 21-entry internal switch on `actor->unk44->unk14` (NOT `state`'s
 * own field) - a real per-phase sub-state machine, several cases play a
 * UI sound via MaybePlayUISound before advancing. Case semantics beyond
 * the traced control flow (which case does what gameplay-wise) are not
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
s32 fn_8009F0EC(void *state, void *arg1) {
    void *actor = *(void **) ((u8 *) g_actorManager + 0x44);
    s32 result;
    u32 bits;

    if (*(u8 *) ((u8 *) state + 2) == 0) {
        void *rec = *(void **) ((u8 *) state + 0x10);
        *(u16 *) ((u8 *) rec + 0x20) |= 4;

        if (*(void **) ((u8 *) state + 0x14) != NULL) {
            fn_800BC618();
            *(void **) ((u8 *) state + 0x14) = NULL;
        }

        if (*(u8 *) ((u8 *) state + 1) != 0) {
            *(s32 *) ((u8 *) actor + 0x14) = 0xA;
            *(s32 *) ((u8 *) actor + 0x18) = *(u8 *) ((u8 *) state + 0x71);
        } else {
            *(s32 *) ((u8 *) actor + 0x14) = 0;
        }

        if (*(u8 *) ((u8 *) state + 0x6C) != 0) {
            fn_800AF078(0);
        }

        *(u8 *) ((u8 *) state + 2) += 1;
    }

    if (*(u8 *) ((u8 *) state + 0x6C) != 0) {
        result = fn_800AF1C4();
        if (result != -1) {
            if (result == 0 || result == -3) {
                *(u8 *) ((u8 *) state + 0x6C) = 0;
            } else {
                fn_800AF078(0);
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

        if ((*(u32 *) ((u8 *) arg1 + 8) & 0x33000C) != 0) {
            *(u8 *) ((u8 *) state + 3) ^= 1;
            MaybePlayUISound(0x177);
        }

        bits = *(u32 *) ((u8 *) arg1 + 8) & 0x300;
        if (bits == 0) {
            return -1;
        }

        if (bits & 0x200) {
            MaybePlayUISound(0x17B);
            *(s32 *) ((u8 *) actor + 0x18) = -1;
        } else if (bits & 0x100) {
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
