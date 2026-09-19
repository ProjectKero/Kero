#include <dolphin/types.h>
#include "game/fn_800224DC.h"
#include "game/Actor.h"
#include "game/fn_8004D4B8.h"
#include "game/InvokeMarker.h"
#include "game/SwitchAnimChannel.h"
#include "game/SeekAnimChannel.h"

extern f32 lbl_8029CAD4; /* 0.0f */
extern f32 lbl_8029CAE4;
extern f32 lbl_8029CB0C;

/**
 * @note Address: 0x800224DC
 * @note Size: 0x23C
 * @note Match: 85.49% (fuzzy)
 *
 * The movement-state cluster's shared "fire event `b` on `actor`"
 * dispatcher - reached from 70+ call sites project-wide. Shifts
 * `actor->extraData`'s own +0x7A "current event" byte into +0x7B
 * ("previous event"), stores `b` into +0x7A, resets +0xC4 to
 * `lbl_8029CAE4`, then recomputes +0x0's own 32-bit flags word
 * (masking off bits 0x60002007 and setting bit 0x10000000) before the
 * `switch`. Each case ORs in its own additional flag bits and/or picks
 * a `newPhase` value (default -1, "leave `SwitchAnimChannel`
 * unchanged"); at the end, +0x0 is always rewritten with the
 * accumulated flags word (| 0x800), and if any case set `newPhase`,
 * calls `SwitchAnimChannel(actor, newPhase)` and zeroes
 * +0xA0/+0xA4/+0xA8.
 *
 * Two cases forward to sibling helpers: case 8/30 re-reads
 * `extraData->0x4` (a secondary node pointer) and forwards it to
 * `fn_8004D4B8` when it's a live "kind 0xC, sub 3" node; cases 9/10
 * call `MaybeInvokeMarkerCallbackB(0x14A, &actor->posX, lbl_8029CB0C)`.
 * `extraData`'s own struct beyond the offsets read/written here is not
 * independently confirmed - kept as raw offset casts on a `u8 *sub`,
 * same convention as game/fn_8004D4B8.c.
 *
 * NonMatching: remaining gap is confined to a real r30/r31
 * register-role tie in the tail - not chased further this pass, a
 * real future register-tiebreak/permuter target.
 */
void fn_800224DC(Actor *actor, s32 b) {
    u8 *sub = (u8 *) actor->extraData;
    s32 newPhase = -1;
    u32 flags = (*(u32 *) sub & 0x9FFFDFF8) | 0x10000000;

    sub[0x7B] = sub[0x7A];
    sub[0x7A] = (u8) b;
    *(f32 *) (sub + 0xC4) = lbl_8029CAE4;

    switch (b) {
    case 6:
    case 0x20:
        *(f32 *) (sub + 0x10) = lbl_8029CAD4;
        /* fallthrough */
    case 0:
    case 4:
    case 0x18:
    case 0x1F:
        newPhase = 0;
        break;
    case 9:
        MaybeInvokeMarkerCallbackB(0x14A, &actor->posX, lbl_8029CB0C);
        newPhase = 4;
        flags |= 0x40000004;
        break;
    case 0xC:
        flags |= 4;
        break;
    case 0xD:
        flags |= 1;
        break;
    case 8:
    case 0x1E: {
        void *node = *(void **) (sub + 4);
        if (node != NULL && *(u8 *) ((u8 *) node + 0x16) == 0xC &&
            *(u8 *) ((u8 *) node + 0x17) == 3) {
            fn_8004D4B8(node);
        }
        break;
    }
    case 0xF:
        SeekAnimChannel(actor, 4, 0x443);
        flags |= 0x40000002;
        break;
    case 0xE:
        SeekAnimChannel(actor, 4, 0x400);
        flags |= 0x40000002;
        break;
    case 0xB:
        flags |= 4;
        if (*(s32 *) (sub + 0xBC) != 0x14) {
            newPhase = 0x14;
        }
        break;
    case 0xA:
        SeekAnimChannel(actor, 4, 0x50C);
        flags |= 0x40000004;
        MaybeInvokeMarkerCallbackB(0x14A, &actor->posX, lbl_8029CB0C);
        break;
    case 0x19:
        *(f32 *) (sub + 0x11C) = lbl_8029CAD4;
        /* fallthrough */
    case 0x1A:
    case 0x1B:
    case 0x1C:
    case 0x1D:
        newPhase = 0xC;
        break;
    case 0x10:
        flags |= 0x40000001;
        break;
    case 0x11:
        flags |= 0x40000000;
        newPhase = 0xD;
        *(f32 *) (sub + 0x11C) = lbl_8029CAD4;
        break;
    case 0x12:
        flags |= 1;
        break;
    case 0x13:
        flags |= 0x40000000;
        newPhase = 0xE;
        break;
    case 0x14:
        newPhase = 0xF;
        flags |= 0x40000004;
        break;
    case 0x15:
        flags |= 0x40000004;
        SeekAnimChannel(actor, 0xF, 0x1F4);
        break;
    case 0x16:
        flags |= 0x40000000;
        break;
    case 0x17:
        flags |= 0x40000000;
        newPhase = 9;
        break;
    case 3:
        flags |= 0x4000;
        newPhase = 6;
        break;
    case 2:
        flags |= 0x4000;
        /* fallthrough */
    case 1:
        flags |= 0x40000000;
        newPhase = 3;
        break;
    }

    *(u32 *) sub = flags | 0x800;

    if (newPhase != -1) {
        f32 zero;
        SwitchAnimChannel(actor, newPhase);
        zero = lbl_8029CAD4;
        *(f32 *) (sub + 0xA0) = zero;
        *(f32 *) (sub + 0xA4) = zero;
        *(f32 *) (sub + 0xA8) = zero;
    }
}
