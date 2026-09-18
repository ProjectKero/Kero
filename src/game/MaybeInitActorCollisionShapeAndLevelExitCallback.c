#include <dolphin/types.h>
#include <dolphin/vec.h>
#include "game/ActorManager.h"
#include "game/CollisionNode.h"
#include "game/RenderSlotFlags.h"

extern void CheckRenderSlotState(void **list);
extern s32 fn_80086648(void);
extern s32 CreateActorRingShapeRecord(s32 texId, f32 scale);
extern s32 lbl_8029BD60;
extern s32 lbl_8029BD64;

/* Real named pooled-constant globals (not bare literals) - see
 * kero-register-tiebreak skill's "anonymous-vs-named pooled constant"
 * note: referencing these instead of literal 1.0f/0.0f/etc. closes the
 * relocation-name gap against retail's own real .sdata2 symbols with no
 * byte/instruction change. */
extern const f32 lbl_8029E594; /* 1.0f */
extern const f32 lbl_8029E580; /* 0.0f */
extern const f32 lbl_8029E5C8; /* -1.0f */
extern const f32 lbl_8029E5CC; /* -0.1f */
extern const f32 lbl_8029E588; /* 0.25f */
extern const f32 lbl_8029E5D0; /* pi */
extern const f32 lbl_8029E5D4; /* 0.125f */

/* Same 8-byte-stride table at g_actorManager->shapeTable documented in
 * game/ActorEventHandlerCluster_80028B24.c's own TableEntry8 comment;
 * `entry+0x2e` is that entry's own texture id (see
 * game/GetActorManagerTextureId.c's identical idiom). */
typedef struct {
    s32 field0;
    u8 pad[4];
} TableEntry8;

/**
 * @note Address: 0x80086658
 * @note Size: 0x158
 * @note Match: 100%
 *
 * Real signature confirmed via ground-truth disasm cross-check of both
 * call sites (see include/game/MaybeInitActorCollisionShapeAndLevelExitCallback.h and the arity-discrepancy
 * writeup below): `actor` (r3), `b` (f1), `c` (f2). `actor` is treated as
 * a `CollisionNode *` for its own `flags`/`shapeIndex`/`extentMin`/
 * `extentMax` fields (same convention as game/ResolveActorSweepCollision.c's
 * own `self`), and separately as a generic actor for its `+0x74`
 * extraData pointer / `+0x78` callback slot (same convention as
 * game/SetActorField0x17AndExtraDataShortField0x56.c).
 *
 * Arity discrepancy resolution: game/ActorEventHandlerCluster_8002F1E8.c's
 * OpForwardRenderSlotAndTwoFloats1 (0x8002F210) passes all 3 real args
 * explicitly. game/SetActorField0x17AndExtraDataShortField0x56.c
 * (0x80053624) calls it with 0 C-level args, but its own real disasm
 * shows this is a genuine dead-argument-setup pass-through, NOT a bug:
 * that caller's own single `actor` parameter is already sitting in r3
 * with no intervening float op, so all 3 real args (actor via r3 reuse,
 * b/c via whatever floats happen to already be live in f1/f2) arrive "for
 * free" with zero explicit setup instructions - declaring real params at
 * that call site would insert fmr/mr instructions retail's own compiled
 * bytes never have and regress that caller's own verified match.
 *
 * Installs fn_80086648 (game/ResetLevelExitGlobalsGroupA.c's own sibling,
 * which resets lbl_8029C110 and returns 1) as `actor`'s own `+0x78`
 * callback, then dispatches `fn_8003E6B8(actor, 2)`. Re-fetches the
 * actor's `+0x74` extraData pointer afterward and sets its own
 * `+0x28`/`+0x44` floats to `b`/`c`, `+0x2e` u16 to 0, `+0x56` u16 to 3.
 *
 * Lazily computes and caches 2 values (lbl_8029BD60/lbl_8029BD64, reset
 * to -1 by fn_80086624/ResetLevelExitGlobalsGroupA) from
 * `CreateActorRingShapeRecord(entry's own texture id, 1.0f)` - `entry` being
 * `g_actorManager->shapeTable[actor's own original shapeIndex + 1]`, the
 * same table/indexing trick as game/GetActorManagerTextureId.c. The
 * cached lbl_8029BD60 is then written back into `actor->shapeIndex`
 * itself, repurposing that field (same dual-role ambiguity
 * game/CollisionNode.h's own top comment already documents for this
 * struct).
 *
 * Resets `actor`'s own collision extents to a fixed box
 * (extentMin=(-1,-0.1,-1), extentMax=(1,0,1)); if `b` isn't exactly
 * 1.0f, also sets `scale` to a uniform `b` and ORs flag bit 0x10000000.
 * Always ORs flag bit 0x20, then calls CheckRenderSlotState(actor)
 * (real `void**` cast confirmed - see that file's own comment). Finally
 * writes extraData->0x38 = extraData->0x28 * 0.25 + (pi *
 * extraData->0x28) * 0.125 (re-reads the field from memory rather than
 * reusing `b`, matching retail's own `lfs` after the call). No return
 * value used at either real call site.
 *
 * CreateActorRingShapeRecord (0x800854B0, size 0x4D0) is now landed - see
 * game/CreateActorRingShapeRecord.c for its own full writeup (a 0x45C-byte
 * "shape" record holding a 4-ring/32-point circular fan + a fixed AABB-ish
 * box + this file's own `texId`/`scale` args, appended to
 * g_actorManager->shapeTable). Its (s32, f32) -> s32 calling convention,
 * confirmed independently here via its 2 real argument registers (r3/f1)
 * and its result register (r3), matches exactly.
 *
 * TRUE 100% (byte-identical, confirmed via raw_bytes_match). Every named
 * pooled float constant (lbl_8029E594/580/5C8/5CC/588/5D0/5D4) is a real
 * `.sdata2` global (extern const, per the register-tiebreak skill's
 * anonymous-vs-named pooled constant note) rather than a bare literal.
 * The final polynomial needed 2 real codegen-tie fixes to close: (1) an
 * explicit `cached` local that reloads lbl_8029BD60 only on the
 * recompute path (retail's own skip-branch reuses the pre-comparison
 * register instead of re-loading), and (2) a separate named `piStoredB`
 * temp for `pi * storedB` computed with `pi` as the LEFT multiply operand
 * - both the temp's existence and its exact operand order were needed to
 * match retail's register choice/operand-order for the fmuls/fmadds
 * chain.
 */
void MaybeInitActorCollisionShapeAndLevelExitCallback(void *actor, f32 b, f32 c) {
    CollisionNode *node = (CollisionNode *) actor;
    TableEntry8 *table = (TableEntry8 *) g_actorManager->shapeTable;
    u16 shapeIdx = node->shapeIndex;
    void *extra;
    u8 *entry = (u8 *) (void *) (s32) table[shapeIdx + 1].field0;

    *(void **) ((u8 *) actor + 0x78) = (void *) fn_80086648;
    fn_8003E6B8(actor, 2);

    extra = *(void **) ((u8 *) actor + 0x74);
    *(f32 *) ((u8 *) extra + 0x28) = b;
    *(f32 *) ((u8 *) extra + 0x44) = c;
    *(u16 *) ((u8 *) extra + 0x2e) = 0;
    *(u16 *) ((u8 *) extra + 0x56) = 3;

    {
        s32 cached = lbl_8029BD60;

        if (cached == -1) {
            lbl_8029BD60 = CreateActorRingShapeRecord(*(u16 *) (entry + 0x2e), lbl_8029E594);
            lbl_8029BD64 = CreateActorRingShapeRecord(*(u16 *) (entry + 0x2e), lbl_8029E594);
            cached = lbl_8029BD60;
        }

        node->shapeIndex = cached;
    }

    node->extentMax.x = lbl_8029E594;
    node->extentMax.y = lbl_8029E580;
    node->extentMax.z = lbl_8029E594;
    node->extentMin.x = lbl_8029E5C8;
    node->extentMin.y = lbl_8029E5CC;
    node->extentMin.z = lbl_8029E5C8;

    if (lbl_8029E594 != b) {
        node->scale.x = b;
        node->scale.y = b;
        node->scale.z = b;
        node->flags |= 0x10000000;
    }

    node->flags |= 0x20;
    CheckRenderSlotState((void **) actor);

    {
        f32 storedB = *(f32 *) ((u8 *) extra + 0x28);
        f32 piStoredB = lbl_8029E5D0 * storedB;
        *(f32 *) ((u8 *) extra + 0x38) = storedB * lbl_8029E588 + piStoredB * lbl_8029E5D4;
    }
}
