#include <dolphin/types.h>
#include "game/fn_800867B0.h"
#include "game/Actor.h"
#include "game/Scene.h"
#include "game/GameState.h"
#include "game/fn_80134D70.h"
#include "game/InvokeMarkerCallbackA.h"

extern const f32 lbl_8029E5D8; /* 40.0f */
extern const f32 lbl_8029E5DC; /* 0.0f */
extern const f32 lbl_8029E5E0; /* 1.5f */
extern u8 lbl_802641C0[0x18];  /* shared record, see game/fn_800869F8.c's own
                                 * doc comment for its other fields ([1]=count,
                                 * [4..0x17]=5 s32 slots); this function only
                                 * touches byte [0], a simple alternating
                                 * toggle (increment then mask to its own low
                                 * bit - the exact retail idiom, not a plain
                                 * XOR, kept literal). */

/**
 * @note Address: 0x800867B0
 * @note Size: 0x6C
 * @note Match: 100.00% (fuzzy)
 *
 * One of game/fn_8003E43C.c's own subtype hit handlers (subtype 0x35;
 * real `(target, mover, moverPos)` signature already established by that
 * dispatcher - `moverPos` is a genuine dead argument here, never read).
 *
 * Fails (returns 0) if `g_levelData`'s own `+0x4` word has either of bits
 * 0x800/0x20 set, or if `target`'s own `extraData->0x20` state byte is
 * already non-zero (already triggered). Otherwise stores `mover` into
 * `extraData->0x1c`, sets the state to 1, plays SFX `0xd8` at `mover`'s
 * own position (`+0x38`) with the fixed extra float `40.0f`
 * (`lbl_8029E5D8`), and returns 1. The per-frame follow-up (state 1 -> 2
 * -> 3 -> idle) is game/fn_800867B0.c's own sibling `fn_8008681C`, its
 * only caller not yet found (function-pointer dispatched, same as this
 * project's other per-subtype "Update" siblings, e.g. game/
 * fn_8004DB6C.c's own doc comment).
 *
 * First-time decompile of a previously fully-unclaimed gap; real
 * struct/field names beyond the confirmed `Actor.extraData`/position
 * fields are unconfirmed - kept as raw offsets, same bar as this
 * project's other sibling hit-handler clusters (game/fn_80052F14.c).
 */
s32 fn_800867B0(Actor *target, Actor *mover, void *moverPos) {
    u8 *extra = (u8 *) target->extraData;

    if (*(u32 *) ((u8 *) g_levelData + 0x4) & 0x820) {
        return 0;
    }
    if (extra[0x20] == 0) {
        *(Actor **) (extra + 0x1c) = mover;
        extra[0x20] = 1;
        PlaySfxAtPositionB(0xd8, (u8 *) mover + 0x38, lbl_8029E5D8);
        return 1;
    }
    return 0;
}

/**
 * @note Address: 0x8008681C
 * @note Size: 0x180
 * @note Match: 100.00% (fuzzy)
 *
 * Per-frame follow-up state machine for game/fn_800867B0.c's own
 * `fn_800867B0` sibling (subtype 0x35's hit handler): `self`'s own
 * `extraData->0x20` byte drives a 4-state machine (0 = idle/no-op,
 * 4+ = also no-op); `a`'s own `+0x4` float is the per-frame delta time
 * (same "arg0/a" idiom as game/fn_8004DB6C.c's own doc comment).
 *
 * State 1: if `self->flags` bit `0x800000` is set, forwards event 0 via
 * `fn_80134D70`; either way, toggles the shared alternating byte at
 * `lbl_802641C0[0]` (increment then mask to bit 0, not a plain XOR -
 * kept literal); if the SAME flags bit is (re-read, not cached) still
 * set, forwards event 1 or 2 depending on the toggle's new value;
 * resets `extraData->0x24` to 0.0f and advances to state 2.
 *
 * State 2: clears `self->flags` bit `0x4`, accumulates delta time into
 * `extraData->0x24`; once that reaches `1.5f` (`lbl_8029E5E0`): if the
 * same flags bit `0x800000` is set, forwards event 3; resets
 * `extraData->0x24` to 0.0f, sets `self->flags` bit `0x4`, clears
 * `extraData->0x1c`, and advances to state 3.
 *
 * State 3: resets the state byte to 0 (idle) - no event dispatch.
 *
 * TRUE 100% Matching. Getting here from the first honest-transcription
 * pass needed: an explicit (unreachable in practice, `state` is a u8)
 * `case 0:` falling into `default` - without it, MWCC's dispatch-tree
 * shape for this switch didn't match retail's own comparison order at
 * all (100 -> 12 real instruction mismatches just from adding that);
 * the state-2 delta-accumulate written as one explicit `a + b`
 * expression instead of `+=` (operand order); and the state-2
 * threshold body's field-store order restructured to match retail's
 * own literal-then-flags-then-float-then-two-more-stores sequence
 * exactly (a `u32 flags` temp, `self->flags` written before
 * `extra->0x24`/`extra->0x1c`, `extra->0x20` written LAST, not inline
 * where the value is computed) - both confirmed via rawdiff, no
 * remaining residual. Real struct/field names beyond the confirmed
 * `Actor.flags`/`Actor.unk18`/`Actor.extraData` fields are unconfirmed -
 * kept as raw offsets, same bar as this project's other sibling
 * clusters.
 */
void fn_8008681C(void *a, Actor *self) {
    u8 *extra = (u8 *) self->extraData;
    u8 state = extra[0x20];

    switch (state) {
    case 1: {
        u8 toggle;

        if (self->flags & 0x800000) {
            fn_80134D70((s32) g_scene->eventRecords, self->unk18, self, 0);
        }

        lbl_802641C0[0] = (u8) (lbl_802641C0[0] + 1);
        toggle = lbl_802641C0[0] & 1;
        lbl_802641C0[0] = toggle;

        if (self->flags & 0x800000) {
            if (toggle != 0) {
                fn_80134D70((s32) g_scene->eventRecords, self->unk18, self, 1);
            } else {
                fn_80134D70((s32) g_scene->eventRecords, self->unk18, self, 2);
            }
        }

        *(f32 *) (extra + 0x24) = lbl_8029E5DC;
        extra[0x20] = 2;
        break;
    }
    case 2: {
        self->flags &= ~4;
        *(f32 *) (extra + 0x24) = *(f32 *) (extra + 0x24) + *(f32 *) ((u8 *) a + 0x4);

        if (*(f32 *) (extra + 0x24) >= lbl_8029E5E0) {
            u32 flags;

            if (self->flags & 0x800000) {
                fn_80134D70((s32) g_scene->eventRecords, self->unk18, self, 3);
            }
            flags = self->flags;
            self->flags = flags | 4;
            *(f32 *) (extra + 0x24) = lbl_8029E5DC;
            *(s32 *) (extra + 0x1c) = 0;
            extra[0x20] = 3;
        }
        break;
    }
    case 3:
        extra[0x20] = 0;
        break;
    case 0:
    default:
        break;
    }
}
