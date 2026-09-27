#include <dolphin/types.h>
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
 * @note Match: 98.50% (fuzzy)
 *
 * Allocates a new 3-byte actor (`AllocActor(3, a, -1)`), initializes
 * its subtype/extraData (`InitCtxSubtypeAndAllocExtraData(newActor,
 * 0x26)`), sets its state (`+0x24`) to 1, and stores `a` (the owner)
 * into its own `+0x50` back-pointer. Caches a derived Vec3 into the
 * new actor's own `+0x54/+0x58/+0x5c`: `owner`'s own position
 * (`+0x38/+0x3c/+0x40`) plus another owner-relative Vec3
 * (`+0x5c/+0x60/+0x64`, real meaning unconfirmed) scaled by `2.0f`
 * (`lbl_8029DDF0`) - hand-transcribed as Gekko paired-single asm (2x
 * `psq_l`/`ps_madds0`/a paired + a single-lane `psq_st`) to match
 * retail's exact instruction sequence, the same idiom this project's
 * other paired-single blocks use since m2c can't decode `ps_*` math.
 * Finally re-reads `owner` fresh (not the cached local - same "never
 * cache a live re-read" idiom this project's other siblings use) and
 * snaps it (not the new actor) to ground height via
 * `SnapActorToGroundHeight`, discarding its `BOOL` result (same as
 * this call's only other confirmed use elsewhere). Returns the new
 * actor.
 *
 * First-time decompile of a previously fully-unclaimed gap; real
 * struct/field names beyond the confirmed `Actor.extraData`/position
 * fields are unconfirmed - kept as raw offsets, same bar as this
 * project's other sibling clusters (game/fn_80052F14.c).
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
    {
        register void *pExtra = extra;
        register void *pOwner = owner;
        volatile const f32 *pScale = lbl_8029DDF0; /* volatile-through-pointer
                                                      * read defeats MWCC's own
                                                      * compile-time constant-
                                                      * folding of this same-TU
                                                      * visible initializer, same
                                                      * idiom as game/
                                                      * Mtx44Mtx33Convert.c. */
        register f32 scale = *pScale;
        asm {
            psq_l f3, 0x5c(pOwner), 0, 0
            psq_l f1, 0x38(pOwner), 0, 0
            psq_l f2, 0x64(pOwner), 1, 0
            psq_l f0, 0x40(pOwner), 1, 0
            ps_madds0 f3, f3, scale, f1
            ps_madds0 f2, f2, scale, f0
            psq_st f3, 0x54(pExtra), 0, 0
            psq_st f2, 0x5c(pExtra), 1, 0
        }
    }
    owner = *(u8 **) (extra + 0x50);

    SnapActorToGroundHeight(owner);

    return (s32) newActor;
}
