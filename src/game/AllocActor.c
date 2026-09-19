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
 * @note Match: 97.47% (instrs, ceiling)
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
 * (+0x68/+0x6C/+0x70) to lbl_8029ED48 and OR in flag bit 0x80000000
 * (not 0x8000 - confirmed via retail's `oris`, not `ori`, encoding);
 * type 8 just clears a byte at +0x17; every other reachable type
 * leaves the pool allocation's own zeroed/prior contents untouched
 * past that point. Confirmed via ground-truth disasm
 * (build/GKREB2/asm/auto_01_800B0A2C_text.s) including the jump
 * table's real contents. Called from game/CreateFadeTask.c (type 5),
 * game/AllocRenderSlotEntry.c (type 8), and game/sweep/sweep_800299D0.c
 * (type from caller).
 *
 * NonMatching, 97.47% instrs (up from an honest re-verified 80.16%,
 * IMPROVED 2026-09-19). Real structural fixes, not tie-breaks:
 * (1) switch case bodies in retail's own real block order (case 8,
 * then case 13, then the shared case-7/9/11/12/default `return NULL`);
 * (2) `extraSize` is `u32` not `s32`, matching retail's `cmplwi`
 * bounds checks; (3) the post-`AllocActorSlot` NULL check is now a
 * single `if (actor != NULL) { ... } return actor;` instead of an
 * early `return NULL` - this lets MWCC share the same `mr r3, r31`
 * return point retail uses for both the NULL and success paths
 * (retail's `beq` branches straight into the normal return sequence,
 * relying on r31 already being 0 when AllocActorSlot failed); (4)
 * `initData` is `u32` not `s32` - retail's `initData == -1` compiles
 * via an `addis r28,0x1`/`cmplwi ...,0xffff` idiom because the
 * comparison is unsigned, not the single `cmpwi r28,-1` a signed
 * parameter produces; (5) the LinkPoolNode dispatch is written as
 * `if (initData != -1 && initData != 0) { LinkPoolNode(initData...) }
 * else { LinkPoolNode(NULL...) }` (real-pointer case first, NULL case
 * in the else) - retail lays out the real-pointer branch as the
 * fallthrough and the NULL branch as the shared jump target, the
 * opposite of the previous `if (sentinel) NULL else real` source
 * order; (6) types 5/6's flag OR is `0x80000000`, not `0x8000` -
 * retail's `oris` (not `ori`) encoding proves the real constant is
 * shifted left 16 bits, a genuine semantic bug in the old source, not
 * a cosmetic one; (7) `lbl_8029ED48` is read into a local `scale`
 * once and stored 3 times, matching retail's single `lfs` reused
 * across all 3 `stfs` (the old per-field-read source reloaded the
 * global twice more than retail).
 *
 * Remaining residual (2 of 79 instructions, both purely relocation
 * naming): the switch's jump table compiles as an anonymous local
 * pool symbol (objdiff shows `@N`) instead of resolving to retail's
 * real `jumptable_8024FD40` data symbol - same naming class as
 * PoolNodeReleaseHook.c's own `jumptable_8024FD6C`. This is a
 * compiler-generated-jump-table-vs-named-data-symbol mismatch, not a
 * logic error in this function; not fixable from this function's own
 * C source, and not chased further this pass.
 */
Actor *AllocActor(s32 type, u32 initData, s32 param2) {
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
    if (actor != NULL) {
        actor->type = (u8) type;
        actor->param2 = (u16) param2;

        if (extraSize != 0) {
            void *extra = AllocExtraBuffer(actor, extraSize, 0);
            if (extra != NULL) {
                *(s32 *) extra = 0;
            }
        }

        actor->flags |= 0x40;

        if (initData != -1 && initData != 0) {
            LinkPoolNode((void *) initData, actor);
        } else {
            LinkPoolNode(NULL, actor);
        }

        if (type == 8) {
            actor->subtype = 0;
        } else if (type == 5 || type == 6) {
            f32 scale = lbl_8029ED48;
            actor->scaleX = scale;
            actor->scaleY = scale;
            actor->scaleZ = scale;
            actor->flags |= 0x80000000;
            actor->subtype = 0;
        }
    }

    return actor;
}
