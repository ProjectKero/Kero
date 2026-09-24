#include <dolphin/types.h>
#include "game/RenderSlotFlags.h"
#include "game/fn_80032B50.h"
#include "game/fn_80032C58.h"
#include "game/fn_8004F478.h"
#include "game/AllocActorWithBytes.h"
#include "game/BindTextureFromNestedActorExtraDataField0x32_1.h"
#include "game/MaybeBindTextureFromNestedActorExtraDataField0x32_2.h"
#include "game/sweep/fn_80032C34.h"


extern u8 lbl_80263AF0[0x38];
extern f32 lbl_8029D5E4;
extern f32 lbl_8029D5E8;

/**
 * @note Address: 0x8004F478
 * @note Size: 0x200
 * @note Match: 100% (fuzzy)
 *
 * `a` is a dead parameter, never read. `b`/`c` are raw `g_renderSlotHandleTable[]`-
 * table actor handles; `d` is a float. Wires up a linked pair of actors
 * `b`/`c` and spawns 2 child "marker" actors off them, all via the same
 * `actor+0x74` extra-data idiom used throughout this cluster:
 *  - Dispatches InitCtxSubtypeAndAllocExtraData(b, 0x11) and InitCtxSubtypeAndAllocExtraData(c, 0x16).
 *  - `extraData = b`'s own +0x74 extra-data pointer. Clears its +0x20
 *    byte and +0x22 halfword, copies a 3x3-matrix-shaped block of 9
 *    floats from `b`+0x44..+0x64 into `extraData`+0x30..+0x50, plus one
 *    more float from `b`+0x3c into `extraData`+0x2c, and stores `c` and
 *    `d` into `extraData`+0x84/+0x88.
 *  - Links `c`'s own field 0 to `b` (`*(s32*)c = b`), and installs the
 *    per-actor "bind texture from nested extra-data field 0x32" pointer
 *    (game/BindTextureFromNestedActorExtraDataField0x32.c) into each
 *    actor's own +0x78 callback slot - the `_2` (double-indirection)
 *    variant on `b`, the plain `_1` variant on `c` - then ORs 0x20 into
 *    each actor's own +0x10 flag word.
 *  - Allocates 2 new type-8 actors via AllocActorWithBytes (one parented
 *    to `b`, one to `c`), runs each through fn_80032C34, and configures
 *    each via 2 (for the `b`-child) or 3 (for the `c`-child)
 *    fn_80032B50(actor, kind, scale, 0) calls whose `kind`/`scale` args
 *    are read out of the small scratch table `lbl_80263AF0` (5
 *    sub-object pointers at +0x1c/+0x20/+0x24/+0x28/+0x2c, each
 *    supplying a u16 "kind" from its own +0x14, paired with a shared
 *    base scale float at +0x34 - unscaled for the first of each pair,
 *    scaled by lbl_8029D5E4/lbl_8029D5E8 for the rest). The 2 new actor
 *    pointers are stored into `extraData`+0x90/+0x94, then each is
 *    re-read straight back out of those same fields and passed to
 *    fn_80032C58(actor, 1).
 *  - Returns `b` (unused by both real callers).
 */
s32 fn_8004F478(s32 a, s32 b, s32 c, f32 d) {
    u8 *extraData;
    void *newActor1;

    InitCtxSubtypeAndAllocExtraData((void *) b, 0x11);
    extraData = *(u8 **) ((u8 *) b + 0x74);
    InitCtxSubtypeAndAllocExtraData((void *) c, 0x16);

    *(s32 *) c = b;

    *(u8 *) (extraData + 0x20) = 0;
    *(u16 *) (extraData + 0x22) = 0;

    *(f32 *) (extraData + 0x30) = *(f32 *) ((u8 *) b + 0x44);
    *(f32 *) (extraData + 0x34) = *(f32 *) ((u8 *) b + 0x48);
    *(f32 *) (extraData + 0x38) = *(f32 *) ((u8 *) b + 0x4c);
    *(f32 *) (extraData + 0x3c) = *(f32 *) ((u8 *) b + 0x50);
    *(f32 *) (extraData + 0x40) = *(f32 *) ((u8 *) b + 0x54);
    *(f32 *) (extraData + 0x44) = *(f32 *) ((u8 *) b + 0x58);
    *(f32 *) (extraData + 0x48) = *(f32 *) ((u8 *) b + 0x5c);
    *(f32 *) (extraData + 0x4c) = *(f32 *) ((u8 *) b + 0x60);
    *(f32 *) (extraData + 0x50) = *(f32 *) ((u8 *) b + 0x64);
    *(f32 *) (extraData + 0x2c) = *(f32 *) ((u8 *) b + 0x3c);

    *(s32 *) (extraData + 0x84) = c;
    *(f32 *) (extraData + 0x88) = d;

    *(s32 (**)(void *)) ((u8 *) b + 0x78) = MaybeBindTextureFromNestedActorExtraDataField0x32_2;
    *(s32 (**)(void *)) ((u8 *) c + 0x78) = BindTextureFromNestedActorExtraDataField0x32_1;

    *(u32 *) ((u8 *) b + 0x10) |= 0x20;
    *(u32 *) ((u8 *) c + 0x10) |= 0x20;

    newActor1 = (void *) AllocActorWithBytes(b, 0x11, 0);
    fn_80032C34(newActor1);
    fn_80032B50(newActor1, *(u16 *) (*(u8 **) (lbl_80263AF0 + 0x1c) + 0x14), *(f32 *) (lbl_80263AF0 + 0x34), 0);
    fn_80032B50(newActor1, *(u16 *) (*(u8 **) (lbl_80263AF0 + 0x20) + 0x14),
                lbl_8029D5E4 * *(f32 *) (lbl_80263AF0 + 0x34), 0);
    *(void **) (extraData + 0x90) = newActor1;

    c = (s32) AllocActorWithBytes(c, 0x11, 0);
    fn_80032C34((void *) c);
    fn_80032B50((void *) c, *(u16 *) (*(u8 **) (lbl_80263AF0 + 0x24) + 0x14), *(f32 *) (lbl_80263AF0 + 0x34), 0);
    fn_80032B50((void *) c, *(u16 *) (*(u8 **) (lbl_80263AF0 + 0x28) + 0x14),
                lbl_8029D5E4 * *(f32 *) (lbl_80263AF0 + 0x34), 0);
    fn_80032B50((void *) c, *(u16 *) (*(u8 **) (lbl_80263AF0 + 0x2c) + 0x14),
                lbl_8029D5E8 * *(f32 *) (lbl_80263AF0 + 0x34), 0);
    *(void **) (extraData + 0x94) = (void *) c;

    fn_80032C58(*(void **) (extraData + 0x90), 1);
    fn_80032C58(*(void **) (extraData + 0x94), 1);

    return b;
}
