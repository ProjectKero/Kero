#include <dolphin/types.h>
#include "game/PsVec.h"
#include "game/fn_80067514.h"
#include "game/fn_800675CC.h"
#include "game/Actor.h"
#include "game/AllocActor.h"
#include "game/RenderSlotFlags.h"
#include "game/SnapActorToGroundHeight.h"

__declspec(section ".sdata2")
const f32 lbl_8029DDF0[2] = {2.0f, 0.0f}; /* only [0]=2.0f is read anywhere;
                                            * [1] is unused padding within
                                            * this symbol's own declared
                                            * 0x8-byte size (confirmed via
                                            * tools/elfutil.py dolval - no
                                            * other caller found). */

/**
 * @note Address: 0x80067514
 * @note Size: 0xB8
 * @note Match: 97.28% (fuzzy)
 *
 * Only caller (game/ActorEventHandlers_8002C040.c) passes `a` = an owner
 * Actor pointer (cast to `s32`) and `b` = a value to register - both
 * kept `s32` per the header's already-established signature.
 *
 * Finds the first empty (zero) slot among `a`'s own `extraData->0x28`
 * through `+0x4c` (11 consecutive `s32` slots), defaulting to the LAST
 * slot (`+0x4c`) if all 10 earlier ones are already occupied, and
 * stores `b` into it. Same "append to a fixed-size slot array,
 * clobbering the last slot once full" idiom this project's other
 * sibling functions use for small per-owner registries.
 *
 * NonMatching, 97.28% fuzzy: the final store's own address computation
 * (`extra + index*4 + 0x28`) compiles as an indexed store off the
 * unscaled base where retail scales-then-adds-base-then-uses-an-
 * immediate-offset store (3 real instruction differences) - a register/
 * addressing-mode tiebreak, tried the reordered offset expression and a
 * real `u32[]` subscript (both tried and reverted, no improvement or a
 * regression), not chased further.
 *
 * First-time decompile of a previously fully-unclaimed gap; real
 * struct/field names beyond the confirmed `Actor.extraData` field are
 * unconfirmed - kept as raw offsets, same bar as this project's other
 * sibling clusters (game/fn_80052F14.c).
 */
void fn_80067514(s32 a, s32 b) {
    u8 *extra = *(u8 **) ((u8 *) a + 0x74);
    s32 index = 0;

    if (*(u32 *) (extra + 0x28) != 0) {
        index = 1;
        if (*(u32 *) (extra + 0x2c) != 0) {
            index = 2;
            if (*(u32 *) (extra + 0x30) != 0) {
                index = 3;
                if (*(u32 *) (extra + 0x34) != 0) {
                    index = 4;
                    if (*(u32 *) (extra + 0x38) != 0) {
                        index = 5;
                        if (*(u32 *) (extra + 0x3c) != 0) {
                            index = 6;
                            if (*(u32 *) (extra + 0x40) != 0) {
                                index = 7;
                                if (*(u32 *) (extra + 0x44) != 0) {
                                    index = 8;
                                    if (*(u32 *) (extra + 0x48) != 0) {
                                        index = 9;
                                        if (*(u32 *) (extra + 0x4c) != 0) {
                                            index = 10;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    *(u32 *) (extra + index * 4 + 0x28) = (u32) b;
}

/**
 * @note Address: 0x800675CC
 * @note Size: 0xA0
 * @note Match: 100% (fuzzy)
 *
 * Allocates a type-3 actor whose extra data (subtype 0x26, state 1)
 * points back at its owner `a`, and records the owner's position plus
 * twice its +0x5C vector at +0x54. Then snaps the owner to the ground and
 * returns the new actor. Field names past the position are unconfirmed.
 */
s32 fn_800675CC(s32 a) {
    Actor *newActor = AllocActor(3, (u32) a, -1);
    u8 *owner;
    u8 *extra;

    InitCtxSubtypeAndAllocExtraData(newActor, 0x26);
    extra = (u8 *) newActor->extraData;
    extra[0x24] = 1;
    *(s32 *) (extra + 0x50) = a;

    owner = *(u8 **) (extra + 0x50);
    ScaleAddVec((Vec *) (extra + 0x54), (Vec *) (owner + 0x5C), lbl_8029DDF0[0], (Vec *) (owner + 0x38));
    owner = *(u8 **) (extra + 0x50);

    SnapActorToGroundHeight(owner);

    return (s32) newActor;
}
