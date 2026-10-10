#include <dolphin/types.h>
#include "game/ActorCode.h"
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/PoolNodeList.h"
#include "game/ReleasePoolNode.h"
#include "game/RotatePoint.h"
#include "game/Scene.h"
#include "game/Unused0F.h"
#include "game/Unused0FExtraData.h"
#include "game/ActorTreeOps.h"
#include "game/MTRandom.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/OctreeCollision.h"
#include "game/DolphinRuntimeState.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"




u32 g_actorCode0FRotation[16] = {
    0x3f74d068, 0xbe95b1c8, 0x00000000, 0x00000000, 0x3e936b90, 0x3f71183b,
    0xbe31d0c8, 0x00000000, 0x3d4ff434, 0x3e2a0be5, 0x3f7c1c61, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x3f800000,
};

/**
 * @note Address: 0x8004A3CC
 * @note Size: 0x2CC
 * @note Match: 100.00% (fuzzy)
 *
 * Makes a code 0xF actor of kind `kind` (child of `pos`): it takes the
 * position of `pos` and the other fields, flags 0x18000000 and shape of
 * `source`, and `scale` for its scale. Kind 0 flags it 0x10000000 and drops
 * its scale to zero, kind 1 flags it 0x08000000, and kind 2 puts it
 * at the ground below it (found in the level octree), remembers how far it
 * stood above that and fills `curve` with a random walk.
 *
 * NonMatching: float register numbering in the walk.
 */
Actor *SpawnUnused0F(s32 kind, Actor *pos, Actor *source, f32 scale) {
    Actor *actor = AllocActor(3, (u32) pos, -1);
    Unused0FExtraData *extra;
    Unused0FBody *body;

    actor->vecA = source->vecA;
    actor->vecB = source->vecB;
    actor->pos = pos->pos;
    actor->rot[0] = source->rot[0];
    actor->rot[1] = source->rot[1];
    actor->rot[2] = source->rot[2];
    actor->scale.z = scale;
    actor->scale.y = scale;
    actor->scale.x = scale;
    actor->flags &= ~(ACTOR_FLAG_HIDDEN_TREE | ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
    actor->flags |= (source->flags & (ACTOR_FLAG_SCALED | ACTOR_FLAG_ROTATED)) | 0x100000;
    actor->param2 = source->param2;
    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_UNUSED_0F);
    extra = (Unused0FExtraData *) actor->extraData;
    extra->body.kind = kind;
    body = &extra->body;
    extra->body.scale = scale;
    switch (kind) {
    case 0:
        actor->flags |= ACTOR_FLAG_SCALED;
        actor->scale.z = 0.0f;
        actor->scale.y = 0.0f;
        actor->scale.x = 0.0f;
        body->unk08 = 1.2f;
        break;
    case 1:
        actor->flags |= ACTOR_FLAG_ROTATED;
        body->unk08 = 2.5f;
        break;
    case 2: {
        f32 ground;
        f32 walk = 0.0f;
        s32 i;

        body->unk08 = 0.2f;
        actor->unk1B_lo = 8;
        FindNearestNodeAndStoreResult(g_scene->octree, &actor->pos, &ground);
        actor->vecA.y = ground - pos->pos.y - 0.5f;
        FlagParentGroup(actor);
        body->gap = actor->pos.y - ground;
        for (i = 0; i < 16; i++) {
            u32 r = MTRandom();
            s32 n = r & 0x7FFF;
            f32 step;

            if (r & 0x4000) {
                n &= 0x3FFF;
                step = -1.5f - walk;
                if (step < -0.4f) {
                    step = -0.4f;
                }
            } else {
                step = 1.5f - walk;
                if (step > 0.4f) {
                    step = 0.4f;
                }
            }
            step = step * (6.103888e-05f * (f32) n);
            walk += step;
            body->curve[i] = walk;
            body->curveRate[i] = 0.0f;
        }
        break;
    }
    }
    return actor;
}

/**
 * @note Address: 0x8004A284
 * @note Size: 0x148
 * @note Match: 99.70% (fuzzy)
 *
 * A tick callback of a timed effect actor (`tick`'s +4 is the frame time):
 * counts its timer (extraData+0x24) down and releases it at 0. Otherwise by
 * its mode byte (+0x1C): 0 eases the actor's scale (+0x68, copied to +0x6C
 * and +0x70) toward extraData+0x28; 1 turns its three basis rows through
 * the matrix g_actorCode0FRotation; 2 sets extraData+0x20 to the timer over 0.2.
 * Always returns 0.
 *
 * NonMatching: instruction scheduling only (load order of the eased scale
 * and one reload of +0x68 before the +0x70 store).
 */
s32 TickUnused0F(Scene *scene, Actor *actor) {
    Unused0FExtraData *extra = actor->extraData;
    f32 timer;
    Vec turned;

    extra->body.unk08 = extra->body.unk08 - scene->frameDt;
    timer = extra->body.unk08;
    if (timer <= 0.0f) {
        ReleasePoolNode(g_scene->actorPool, actor);
    } else {
        switch (extra->body.kind) {
        case 0: {
            f32 target = extra->body.scale;
            f32 scale = actor->scale.x;

            actor->scale.x = 0.03f * (target - scale) + scale;
            // Register-allocator perturbation: `target` doubles as the temporary
            // for the fan-out of the new scale; no confirmed basis in retail.
            target = actor->scale.y = actor->scale.x;
            actor->scale.z = target;
            break;
        }
        case 1:
            RotatePoint(&turned, &actor->rot[0], g_actorCode0FRotation);
            actor->rot[0] = turned;
            RotatePoint(&turned, &actor->rot[1], g_actorCode0FRotation);
            actor->rot[1] = turned;
            RotatePoint(&turned, &actor->rot[2], g_actorCode0FRotation);
            actor->rot[2] = turned;
            break;
        case 2:
            extra->body.fade = timer / 0.2f;
            break;
        }
    }
    return 0;
}
