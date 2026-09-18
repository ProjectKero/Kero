#include <dolphin/types.h>
#include "game/AllocExtraBuffer.h"
#include "game/PoolNodeList.h"
#include "game/AllocActor.h"
#include "game/AllocActorSlot.h"
#include "game/GetActorType13ExtraDataSize.h"
#include "game/ActorManager.h"
#include "game/Actor.h"

extern f32 lbl_8029ED48;

/**
 * @note Address: 0x800B19FC
 * @note Size: 0x13C
 * @note Match: 80.16%
 *
 * The actor system's generic allocator (see game/ActorSpawnQueue.c for
 * the same g_actorManager "actor manager" global - this pulls from its
 * +0x48 pool via AllocActorSlot). `type` selects a jump table entry
 * (jumptable_8024FD40, 11 slots for type values 3-13; anything outside
 * that range returns NULL immediately) that decides a per-type "extra
 * data" size to attach via AllocExtraBuffer: 0 for most types, a fixed 0x120
 * for type 8, a dynamic value from fn_800CC688() (always 0x84 in this
 * build) for type 13, or an outright NULL return for types 7/9/11/12
 * (valid range, but explicitly rejected). After allocating the base
 * actor and setting its type (+0x16) and `param2` (+0x14), always ORs
 * flag bit 0x40 into +0x10 and calls LinkPoolNode(initData, actor) -
 * this is the same intrusive-pool-list link primitive used by
 * game/PoolNodeList.c/InitRenderSlotFromTemplate.c, here treating
 * `initData` as an optional "owner" node - passed through unless it's
 * the sentinel -1 or a plain NULL, in which case NULL is passed
 * instead. Types 5/6 additionally default 3 floats
 * (+0x68/+0x6C/+0x70) to lbl_8029ED48 and OR in flag bit 0x8000; type 8
 * just clears a byte at +0x17; every other reachable type leaves the
 * pool allocation's own zeroed/prior contents untouched past that
 * point. Confirmed via ground-truth disasm
 * (build/GKREB2/asm/auto_01_800B0A2C_text.s) including the jump table's
 * real contents. Called from game/CreateFadeTask.c (type 5),
 * game/AllocRenderSlotEntry.c (type 8), and game/sweep/sweep_800299D0.c
 * (type from caller).
 *
 * NonMatching (80.16% fuzzy, 34 real diffs, 324 vs retail's 316 bytes):
 * compiles to a real jumptable_8024FD40-dispatching `switch`, with
 * retail's real "hoist extraSize's 0 value before the bounds check"
 * shape reproduced. Remaining gap is retail keeping `extraSize` in
 * r30/`actor` in r31 where this compile picks the other way around
 * (r31/r30), plus the case-7/9/11/12/default "return NULL" block not
 * tail-merging with the out-of-range bgt fallback the way retail's does
 * - a register-numbering/block-merging tie-break, not chased further.
 */
Actor *AllocActor(s32 type, s32 initData, s32 param2) {
    Actor *actor;
    s32 extraSize = 0;

    switch (type) {
    case 3:
    case 4:
    case 5:
    case 6:
    case 10:
        break;
    case 7:
    case 9:
    case 11:
    case 12:
    default:
        return NULL;
    case 8:
        extraSize = 0x120;
        break;
    case 13:
        extraSize = fn_800CC688();
        break;
    }

    actor = (Actor *) AllocActorSlot(g_actorManager->actorPool);
    if (actor == NULL) {
        return NULL;
    }

    actor->type = (u8) type;
    actor->param2 = (u16) param2;

    if (extraSize != 0) {
        void *extra = AllocExtraBuffer(actor, extraSize, 0);
        if (extra != NULL) {
            *(s32 *) extra = 0;
        }
    }

    actor->flags |= 0x40;

    if (initData == -1 || initData == 0) {
        LinkPoolNode(NULL, actor);
    } else {
        LinkPoolNode((void *) initData, actor);
    }

    if (type == 8) {
        actor->subtype = 0;
    } else if (type == 5 || type == 6) {
        actor->scaleX = lbl_8029ED48;
        actor->scaleY = lbl_8029ED48;
        actor->scaleZ = lbl_8029ED48;
        actor->flags |= 0x8000;
        actor->subtype = 0;
    }

    return actor;
}
