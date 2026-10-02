#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ActorCode0FExtraData.h"
#include "game/AllocActor.h"
#include "game/FlagParentGroup.h"
#include "game/MTRandom.h"
#include "game/OctreeCollision.h"
#include "game/RenderSlotFlags.h"
#include "game/Scene.h"
#include "game/SpawnActorCode0F.h"

extern const f32 lbl_8029D470;
extern const f32 lbl_8029D478;
extern const f32 lbl_8029D47C;
extern const f32 lbl_8029D480;
extern const f32 lbl_8029D484;
extern const f32 lbl_8029D488;
extern const f32 lbl_8029D48C;
extern const f32 lbl_8029D490;
extern const f32 lbl_8029D494;
extern const f32 lbl_8029D498;

/**
 * @note Address: 0x8004A3CC
 * @note Size: 0x2CC
 * @note Match: 99.47% (fuzzy)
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
Actor *SpawnActorCode0F(s32 kind, Actor *pos, Actor *source, f32 scale) {
    Actor *actor = AllocActor(3, (u32) pos, -1);
    ActorCode0FExtraData *extra;
    ActorCode0FBody *body;

    actor->vecA = source->vecA;
    actor->vecB = source->vecB;
    actor->pos = pos->pos;
    actor->rot[0] = source->rot[0];
    actor->rot[1] = source->rot[1];
    actor->rot[2] = source->rot[2];
    actor->scale.z = scale;
    actor->scale.y = scale;
    actor->scale.x = scale;
    actor->flags &= 0x9FFFFFBF;
    actor->flags |= (source->flags & 0x18000000) | 0x100000;
    actor->param2 = source->param2;
    InitCtxSubtypeAndAllocExtraData(actor, 0xF);
    extra = (ActorCode0FExtraData *) actor->extraData;
    extra->body.kind = kind;
    body = &extra->body;
    extra->body.scale = scale;
    switch (kind) {
    case 0:
        actor->flags |= 0x10000000;
        actor->scale.z = lbl_8029D470;
        actor->scale.y = lbl_8029D470;
        actor->scale.x = lbl_8029D470;
        body->unk08 = lbl_8029D47C;
        break;
    case 1:
        actor->flags |= 0x08000000;
        body->unk08 = lbl_8029D480;
        break;
    case 2: {
        f32 ground;
        f32 walk = lbl_8029D470;
        s32 i;

        body->unk08 = lbl_8029D478;
        actor->unk1B_lo = 8;
        FindNearestNodeAndStoreResult(g_scene->field0x1C, &actor->pos, &ground);
        actor->vecA.y = ground - pos->pos.y - lbl_8029D484;
        FlagParentGroup(actor);
        body->gap = actor->pos.y - ground;
        for (i = 0; i < 16; i++) {
            u32 r = MTRandom();
            s32 n = r & 0x7FFF;
            f32 step;
            f32 delta;

            if (r & 0x4000) {
                n &= 0x3FFF;
                step = lbl_8029D488 - walk;
                if (step < lbl_8029D48C) {
                    step = lbl_8029D48C;
                }
            } else {
                step = lbl_8029D490 - walk;
                if (step > lbl_8029D494) {
                    step = lbl_8029D494;
                }
            }
            delta = step * (lbl_8029D498 * (f32) n);
            walk += delta;
            body->curve[i] = walk;
            body->curveRate[i] = lbl_8029D470;
        }
        break;
    }
    }
    return actor;
}
