#include <dolphin/types.h>
#include "game/ActorCode.h"
#include "game/Actor.h"
#include "game/MysterySpaceExtraData.h"
#include "game/MysterySpace.h"
#include "game/ActorTreeOps.h"
#include "game/DolphinRuntimeState.h"
#include "game/OctreeCollision.h"
#include "game/ProjectActorDecal.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/Scene.h"
#include "game/SpawnGimmickModels.h"

Actor *g_gimmickModelActors[18];

/**
 * @note Address: 0x8007D4F0
 * @note Size: 0xB8
 *
 * Same subtype-0x31 extra-data init as InitMysterySpace above, minus the
 * g_gimmickModelActors[0] template link and the trailing decal spawn - just sets
 * ctx->extentMinY (0x24) to the negated y-vs-nearest-node facing delta.
 *
 * @note Match: 100%
 */
void InitMysterySpaceNoDecal(Actor *ctx, f32 b) {
    MysterySpaceExtraData *extra;

    InitCtxSubtypeAndAllocExtraData(ctx, ACTOR_CODE_MYSTERY_SPACE);
    extra = ctx->extraData;

    extra->radius = b;
    extra->flags |= 1;
    extra->mode = 0;
    extra->kind = 0;
    extra->model = g_gimmickModelActors[0];
    extra->home = ctx->pos;

    FindNearestNodeAndStoreResult(g_scene->octree, &ctx->pos.x, &extra->groundY);

    ctx->extentMin.y = -(ctx->pos.y - extra->groundY);
}

/**
 * @note Address: 0x8007D40C
 * @note Size: 0xE4
 *
 * Initializes ctx's own subtype-0x31 extra data at ctx->extraData: sets
 * +0x2c to `c`, ORs bit 0x1 into +0x22, clears +0x23/+0x21, records the
 * shared g_gimmickModelActors[0] template pointer at +0x24, copies ctx's own
 * position into +0x34/0x38/0x3c, resolves the nearest scene node
 * (FindNearestNodeAndStoreResult), computes a facing-angle delta from
 * ctx's own z minus the resolved node's own +0x40 (scaled by 1.05f,
 * negated) into ctx->0x24, links `b` into extra->0x48, and finally spawns
 * a marker decal slot on the scene.
 *
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 1 (rawdiff)
 */
void InitMysterySpace(Actor *ctx, Actor *link, f32 c) {
    MysterySpaceExtraData *extra;
    f32 outDist;

    InitCtxSubtypeAndAllocExtraData(ctx, ACTOR_CODE_MYSTERY_SPACE);
    extra = ctx->extraData;

    extra->radius = c;
    extra->flags |= 1;
    extra->mode = 0;
    extra->kind = 0;
    extra->model = g_gimmickModelActors[0];
    extra->home = ctx->pos;

    FindNearestNodeAndStoreResult(g_scene->octree, &ctx->pos.x, &extra->groundY);

    outDist = extra->groundY;
    ctx->extentMin.y = -(ctx->pos.y - outDist);
    ((MysterySpaceExtraData *) ctx->extraData)->link = link;

    ProjectActorDecal(g_scene->octree, link, 1.05f * c);
}

/* Scale applied to every gimmick-model actor spawned by SpawnGimmickModels below. */

/**
 * @note Address: 0x8007D358
 * @note Size: 0xB4
 *
 * Spawns 17 coded actor, one per slot at g_actorTable[0x12B + i]
 * (0x4AC / 4 == 0x12B), reading each slot's own sub-object's +0x14 u16 as
 * AllocActor's param2. Stores the new actor pointers into the shared
 * g_gimmickModelActors table (see game/SetMysterySpacePrize.c), gives each a
 * (9,9,9) scale, and OR's in flags 0x30000040.
 *
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 1 (rawdiff)
 */
void SpawnGimmickModels(void) {
    s32 i;

    for (i = 0; i < 17; i++) {
        Actor *model = g_actorTable[0x12B + i];
        Actor *actor = AllocActor(ACTOR_TYPE_CODED, 0, model->param2);

        g_gimmickModelActors[i] = actor;
        g_gimmickModelActors[i]->scale.x = 9.0f;
        g_gimmickModelActors[i]->scale.y = 9.0f;
        g_gimmickModelActors[i]->scale.z = 9.0f;
        g_gimmickModelActors[i]->flags |= 0x30000040;
    }
}
