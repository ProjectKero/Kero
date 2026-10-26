#include <dolphin/types.h>
#include <dolphin/mtx.h>

#include "game/ActorCode.h"
#include "game/Actor.h"
#include "game/ReleasePoolNode.h"
#include "game/RotatePoint.h"
#include "game/Scene.h"
#include "game/ShapeEffect.h"
#include "game/ShapeEffectExtraData.h"
#include "game/ActorTreeOps.h"
#include "game/OctreeCollision.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/MTRandom.h"
#include "game/AlignedMtx44.h"

/* The turn the shape effect's basis takes each frame. Its alignment pads
 * DinoBird's data up to it, as in retail. */
AlignedMtx44 g_shapeEffectSpinMtx = {{
    {0.956305f, -0.292372f, 0.0f, 0.0f},
    {0.28793f, 0.941776f, -0.173648f, 0.0f},
    {0.05077f, 0.166061f, 0.984808f, 0.0f},
    {0.0f, 0.0f, 0.0f, 1.0f},
}};

/**
 * @note Address: 0x8004A3CC
 * @note Size: 0x2CC
 * @note Match: 100%
 *
 * Makes a shape effect of kind `kind` (child of `pos`): it takes the
 * position of `pos` and the other fields, flags 0x18000000 and shape of
 * `source`, and `scale` for its scale. Kind 0 flags it 0x10000000 and drops
 * its scale to zero, kind 1 flags it 0x08000000, and kind 2 puts it
 * at the ground below it (found in the level octree), remembers how far it
 * stood above that and fills `curve` with a random walk.
 */
Actor *SpawnShapeEffect(s32 kind, Actor *pos, Actor *source, f32 scale) {
    Actor *actor = AllocActor(ACTOR_TYPE_SHAPE, pos, -1);
    ShapeEffectExtraData *extra;
    ShapeEffectBody *body;

    actor->extentMin = source->extentMin;
    actor->extentMax = source->extentMax;
    actor->pos = pos->pos;
    actor->rot[0] = source->rot[0];
    actor->rot[1] = source->rot[1];
    actor->rot[2] = source->rot[2];
    actor->scale.z = scale;
    actor->scale.y = scale;
    actor->scale.x = scale;
    actor->flags &= ~(ACTOR_FLAG_HIDDEN_TREE | ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
    actor->flags |= (source->flags & (ACTOR_FLAG_SCALED | ACTOR_FLAG_ROTATED)) | 0x100000;
    actor->shapeIndex = source->shapeIndex;
    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_SHAPE_EFFECT);
    extra = (ShapeEffectExtraData *) actor->extraData;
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
        actor->extentMin.y = ground - pos->pos.y - 0.5f;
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
            step = step * (6.103888e-05f * n);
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
 * @note Match: 100%
 *
 * A tick callback of a timed effect actor (`tick`'s +4 is the frame time):
 * counts its timer (extraData+0x24) down and releases it at 0. Otherwise by
 * its mode byte (+0x1C): 0 eases the actor's scale (+0x68, copied to +0x6C
 * and +0x70) toward extraData+0x28; 1 turns its three basis rows through
 * the matrix g_shapeEffectSpinMtx; 2 sets extraData+0x20 to the timer over 0.2.
 * Always returns 0.
 */
s32 TickShapeEffect(Scene *scene, Actor *actor) {
    ShapeEffectExtraData *extra = actor->extraData;
    f32 timer;
    Vec turned;

    extra->body.unk08 = extra->body.unk08 - scene->frameDt;
    timer = extra->body.unk08;
    if (timer <= 0.0f) {
        ReleaseActor(g_scene->actorPool, actor);
    } else {
        switch (extra->body.kind) {
        case 0: {
            f32 target = extra->body.scale;

            actor->scale.x += 0.03f * (target - actor->scale.x);
            actor->scale.z = actor->scale.y = actor->scale.x;
            break;
        }
        case 1:
            RotatePoint(&turned, &actor->rot[0], g_shapeEffectSpinMtx.m);
            actor->rot[0] = turned;
            RotatePoint(&turned, &actor->rot[1], g_shapeEffectSpinMtx.m);
            actor->rot[1] = turned;
            RotatePoint(&turned, &actor->rot[2], g_shapeEffectSpinMtx.m);
            actor->rot[2] = turned;
            break;
        case 2:
            extra->body.fade = timer / 0.2f;
            break;
        }
    }
    return 0;
}
