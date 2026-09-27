#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/AllocActor.h"
#include "game/DolphinRuntimeState.h"
#include "game/FindNearestNodeAndStoreResult.h"
#include "game/MaybeSpawnMarkerDecalSlot.h"
#include "game/RenderSlotFlags.h"
#include "game/Scene.h"
#include "game/fn_8007D358.h"
#include "game/fn_8007D40C.h"
#include "game/fn_8007D4F0.h"

/* Scale applied to every gimmick-model actor spawned by fn_8007D358 below. */
extern const f32 lbl_8029E3C0; /* 9.0f */
extern const f32 lbl_8029E3C4; /* 1.05f */

/**
 * @note Address: 0x8007D358
 * @note Size: 0xB4
 *
 * Spawns 17 type-3 actors, one per slot at g_renderSlotHandleTable[0x12B + i]
 * (0x4AC / 4 == 0x12B), reading each slot's own sub-object's +0x14 u16 as
 * AllocActor's param2. Stores the new actor pointers into the shared
 * lbl_80263EC8 table (see game/LookupAndStoreFieldPair.c), gives each a
 * (9,9,9) scale, and OR's in flags 0x30000040.
 *
 * @note Match: 100% (TRUE)
 */
void fn_8007D358(void) {
    s32 i;

    for (i = 0; i < 17; i++) {
        void *sub = *(void **) ((u8 *) g_renderSlotHandleTable + 0x4ac + i * 4);
        Actor *actor = AllocActor(3, 0, *(u16 *) ((u8 *) sub + 0x14));

        lbl_80263EC8[i] = (u32) actor;
        ((Actor *) lbl_80263EC8[i])->scale.x = lbl_8029E3C0;
        ((Actor *) lbl_80263EC8[i])->scale.y = lbl_8029E3C0;
        ((Actor *) lbl_80263EC8[i])->scale.z = lbl_8029E3C0;
        ((Actor *) lbl_80263EC8[i])->flags |= 0x30000040;
    }
}

/**
 * @note Address: 0x8007D40C
 * @note Size: 0xE4
 *
 * Initializes ctx's own subtype-0x31 extra data at ctx->extraData: sets
 * +0x2c to `c`, ORs bit 0x1 into +0x22, clears +0x23/+0x21, records the
 * shared lbl_80263EC8[0] template pointer at +0x24, copies ctx's own
 * position into +0x34/0x38/0x3c, resolves the nearest scene node
 * (FindNearestNodeAndStoreResult), computes a facing-angle delta from
 * ctx's own z minus the resolved node's own +0x40 (scaled by 1.05f,
 * negated) into ctx->0x24, links `b` into extra->0x48, and finally spawns
 * a marker decal slot on the scene.
 *
 * @note Match: 96.40% (fuzzy) - 3/58 insns differ: retail defers both
 * the ctx->posX and ctx->posY loads before storing either into extra's
 * own copy (load/load/store/store); this compile stores posX immediately
 * after loading it. Confirmed register-tiebreak, not a behavior bug.
 */
void fn_8007D40C(s32 a, s32 b, f32 c) {
    Actor *ctx = (Actor *) a;
    u8 *extra;
    f32 outDist;

    InitCtxSubtypeAndAllocExtraData(ctx, 0x31);
    extra = (u8 *) ctx->extraData;

    *(f32 *) (extra + 0x2c) = c;
    extra[0x22] |= 1;
    extra[0x23] = 0;
    extra[0x21] = 0;
    *(u32 *) (extra + 0x24) = lbl_80263EC8[0];
    *(u32 *) (extra + 0x34) = *(u32 *) &ctx->pos.x;
    *(u32 *) (extra + 0x38) = *(u32 *) &ctx->pos.y;
    *(u32 *) (extra + 0x3c) = *(u32 *) &ctx->pos.z;

    FindNearestNodeAndStoreResult(g_scene->field0x1C, &ctx->pos.x, (f32 *) (extra + 0x40));

    outDist = *(f32 *) (extra + 0x40);
    ctx->vecA.y = -(ctx->pos.y - outDist);
    *(s32 *) ((u8 *) ctx->extraData + 0x48) = b;

    MaybeSpawnMarkerDecalSlot(g_scene->field0x1C, (void *) b, lbl_8029E3C4 * c);
}

/**
 * @note Address: 0x8007D4F0
 * @note Size: 0xB8
 *
 * Same subtype-0x31 extra-data init as fn_8007D40C above, minus the
 * lbl_80263EC8[0] template link and the trailing decal spawn - just sets
 * ctx->vecAY (0x24) to the negated y-vs-nearest-node facing delta.
 *
 * @note Match: 93.37% (fuzzy) - same posX/posY load-ordering tiebreak as
 * fn_8007D40C above.
 */
void fn_8007D4F0(s32 a, f32 b) {
    Actor *ctx = (Actor *) a;
    u8 *extra;

    InitCtxSubtypeAndAllocExtraData(ctx, 0x31);
    extra = (u8 *) ctx->extraData;

    *(f32 *) (extra + 0x2c) = b;
    extra[0x22] |= 1;
    extra[0x23] = 0;
    extra[0x21] = 0;
    *(u32 *) (extra + 0x24) = lbl_80263EC8[0];
    *(u32 *) (extra + 0x34) = *(u32 *) &ctx->pos.x;
    *(u32 *) (extra + 0x38) = *(u32 *) &ctx->pos.y;
    *(u32 *) (extra + 0x3c) = *(u32 *) &ctx->pos.z;

    FindNearestNodeAndStoreResult(g_scene->field0x1C, &ctx->pos.x, (f32 *) (extra + 0x40));

    ctx->vecA.y = ctx->pos.y - *(f32 *) (extra + 0x40);
}
