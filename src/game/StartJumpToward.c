#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/Vec3NormalizeH.h"
#include "game/ActorStateContext.h"
#include "game/Atan2Poly.h"
#include "game/FastSqrt.h"
#include "game/FireActorMovementEvent.h"
#include "game/NormalizeVec3Into.h"
#include "game/OctreeCollision.h"
#include "game/PsVec.h"
#include "game/Scene.h"
#include "game/SharedConstants.h"
#include "game/StartJumpToward.h"

/**
 * @note Address: 0x80021B30
 * @note Size: 0x4B8
 *
 * Starts an actor on a jump toward `target`. The actor's basis is re-seated
 * on the ground it stands on (the cached ground record, or the nearest node
 * when there is none) and written back only if there is ground at all. The
 * launch angle and speed then follow from the rise over the flat distance,
 * the way a ballistic arc reaches that point: when the flat distance is
 * negligible the angle is the straight-up constant, and a speed below the
 * floor is raised to it. Event 0x1F is fired last.
 *
 * NonMatching: retail lays the no-ground block (seated = 0) after the cached-ground block, ours puts it right after the nearest-node block, and the FPR numbering of the third cross-product temps (f30/f31 against f28/f29) follows from that.
 */
void StartJumpToward(Actor *actor, Actor *target) {
    CarriedExtraData0x110 *extra = actor->extraData;
    CarriedPart *part;
    Vec diff;
    Vec frame[3];
    s32 seated;

    extra->target = target;
    SubVecXZ(&diff, &target->pos, &actor->pos);
    part = extra->part;
    part->startPos = actor->pos;
    frame[2] = diff;

    if (extra->ground == NULL) {
        Vec *node = FindNearestNodeAndCacheResult(g_scene->field0x1C, &actor->pos);

        if (node == NULL) {
            seated = 0;
        } else {
            CrossVec(node, &actor->rot[2], &frame[0]);
            if (NormalizeVec3(&frame[0]) < lbl_8029CB08) {
                CrossVec(node, &actor->rot[1], &frame[0]);
                NormalizeVec3(&frame[0]);
            }
            CrossVec(&frame[0], node, &frame[2]);
            NormalizeVec3(&frame[2]);
            frame[1] = *node;
            seated = 1;
        }
    } else {
        frame[1] = extra->ground->rot[1];
        CrossVec(&frame[1], &actor->rot[2], &frame[0]);
        if (NormalizeVec3(&frame[0]) < lbl_8029CB08) {
            CrossVec(&frame[1], &actor->rot[1], &frame[0]);
            NormalizeVec3(&frame[0]);
        }
        CrossVec(&frame[0], &frame[1], &frame[2]);
        NormalizeVec3(&frame[2]);
        seated = 2;
    }
    if (seated != 0) {
        actor->rot[0] = frame[0];
        actor->rot[1] = frame[1];
        actor->rot[2] = frame[2];
    }

    {
        f32 rise = lbl_8029CB40 + target->pos.y - actor->pos.y;
        f32 flat = lbl_8029CB9C * part->unk10;
        f32 vy;

        if (rise < lbl_8029CAE8) {
            rise = lbl_8029CAE8;
        }
        vy = FastSqrt(lbl_8029CAD0 * rise * flat);
        flat = NormalizeVec3Into(&part->dropPoint, &diff) / (lbl_8029CAD0 * vy / flat);
        if (flat > lbl_8029CB08) {
            part->angle = -Atan2Poly(vy, flat);
        } else {
            flat = lbl_8029CBA4 * vy;
            part->angle = lbl_8029CBA0;
        }
        part->speed = FastSqrt(vy * vy + flat * flat);
        if (part->speed < lbl_8029CB08) {
            part->speed = lbl_8029CB4C;
        }
    }
    part->unk8C = lbl_8029CAD4;
    extra->unk10 = lbl_8029CAD4;
    extra->unk14 = lbl_8029CBA8;
    extra->unk44 = 0;
    extra->unk45 = 0;
    FireActorMovementEvent(actor, 0x1F);
}
