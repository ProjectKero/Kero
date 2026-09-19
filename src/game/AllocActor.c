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
 * @note Match: 87.59% (fuzzy)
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
 * NonMatching, 87.59% fuzzy (up from an honest re-verified 80.16%,
 * IMPROVED 2026-09-19). Two real structural fixes, not tie-breaks:
 * (1) the switch's case bodies are now written in retail's own real
 * block order (case 8, then case 13, then the shared case-7/9/11/12/
 * default `return NULL` - was previously default-first) - retail lays
 * out jump-table case bodies in source order, and the wrong order was
 * producing a completely different code layout, not just a register
 * swap; (2) `extraSize` is `u32` not `s32` - its `!= 0`/`== 0` checks
 * compile to `cmplwi` (unsigned) on both sides now, matching retail
 * exactly (was a real signedness mismatch, not cosmetic). Both
 * independently confirmed via fresh `elfutil.py diff --full`: the
 * bounds-check branch and the entire case-8/case-13/return-NULL block
 * now match retail byte-for-byte.
 *
 * Remaining residual: the post-`AllocActorSlot` NULL check
 * (`if (actor == NULL) return NULL;`) doesn't share retail's own
 * merged return-NULL tail with the switch's own NULL cases - retail's
 * `beq` branches directly into that shared block, this compile
 * generates its own separate `li r3,0` sequence. Also, retail tests
 * `initData == -1` via an `addis r28,0x1`/`cmplwi ...,0xffff` idiom
 * instead of a plain `cmpwi r28,-1` - a real but not-yet-understood
 * addressing/idiom difference, not attempted further this pass. Not
 * chased further - a real future permuter/register-tiebreak target.
 */
Actor *AllocActor(s32 type, s32 initData, s32 param2) {
    Actor *actor;
    u32 extraSize = 0;

    switch (type) {
    case 3:
    case 4:
    case 5:
    case 6:
    case 10:
        break;
    case 8:
        extraSize = 0x120;
        break;
    case 13:
        extraSize = fn_800CC688();
        break;
    case 7:
    case 9:
    case 11:
    case 12:
    default:
        return NULL;
    }

    actor = AllocActorSlot(g_actorManager->actorPool);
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
