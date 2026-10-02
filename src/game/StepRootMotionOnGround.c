#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/FindFirstGroundHit.h"
#include "game/GroundProbe.h"
#include "game/LerpVec3.h"
#include "game/MTRandomFloat.h"
#include "game/PsVec.h"
#include "game/RenderSlotExtraData.h"
#include "game/SharedConstants.h"
#include "game/StepRootMotionOnGround.h"
#include "game/Vec3NormalizeH.h"
#include "game/fabsf.h"

extern const f32 lbl_8029CAD4;
extern const f32 lbl_8029CAF0;
extern const f32 lbl_8029CAF4;
extern const f32 lbl_8029CB08;
extern const f32 lbl_8029CB88;
extern const f32 lbl_8029CB8C;

/**
 * @note Address: 0x8001C3B8
 * @note Size: 0x410
 * @note Match: 99.08% (fuzzy)
 *
 * Moves an actor along its facing by the forward distance its animation's root
 * bone covered this frame (`rootDelta.y` scaled by `unk10`) and settles it on
 * the ground: the point is probed (FindFirstGroundHit) and its height eased a
 * quarter of the way onto the floor under it (or the ceiling over it, or the
 * nearer of the two when both are found). On a surface steeper than
 * lbl_8029CB88 the actor is also pushed down the slope by `dt` (a random way
 * when it is flat), and turns to face down it (the facing is mixed a quarter
 * of the way, the basis rebuilt around the surface normal). Returns 1 when it
 * is on such a slope, 0 otherwise.
 *
 * NonMatching: register numbering only.
 */
s32 StepRootMotionOnGround(Actor *actor, RenderSlotExtraData *obj, f32 dt) {
    GroundProbe probe;
    Vec newPos;
    Vec normal;
    Vec slide;
    Vec facing;
    s32 onSlope = 0;
    s32 hit;

    if (fabsf(obj->rootDelta.y) > lbl_8029CB08) {
        f32 travel = obj->rootDelta.y * obj->unk10;

        ScaleAddVec(&newPos, &actor->rot[2], travel, &actor->pos);
    } else {
        newPos = actor->pos;
    }
    newPos.y = newPos.y - obj->rootPos.z;
    probe.pos = newPos;
    hit = FindFirstGroundHit(&probe);
    switch (hit) {
    case 1:
        if (newPos.y - probe.floorY > lbl_8029CB08) {
            newPos.y = (probe.floorY - newPos.y) * lbl_8029CAF0 + newPos.y;
        }
        normal = probe.normal;
        break;
    case 2: {
        f32 gap = probe.ceilY - newPos.y;

        if (gap > lbl_8029CB08) {
            newPos.y = gap * lbl_8029CAF0 + newPos.y;
        }
        normal = probe.normal;
        break;
    }
    case 3: {
        f32 gap = probe.ceilY - newPos.y;

        if (gap < lbl_8029CAF4) {
            newPos.y = gap * lbl_8029CAF0 + newPos.y;
        } else {
            newPos.y = (probe.floorY - newPos.y) * lbl_8029CAF0 + newPos.y;
        }
        normal = probe.normal;
        break;
    }
    }
    if (hit != 0 && normal.y <= lbl_8029CB88) {
        slide.x = lbl_8029CAD4;
        slide.y = lbl_8029CB8C;
        slide.z = lbl_8029CAD4;
        RejectVec(&slide, &facing, &slide, &normal);
        if (fabsf(slide.x) < lbl_8029CB08 && fabsf(slide.z) < lbl_8029CB08) {
            slide.x = slide.y * MTRandomFloat();
            slide.z = slide.y * MTRandomFloat();
        }
        ScaleAddVec(&newPos, &slide, dt, &newPos);
        if (NormalizeVec3(&slide) > lbl_8029CB08) {
            LerpVec3(&facing, &actor->rot[2], &slide, lbl_8029CAF0);
            if (NormalizeVec3(&facing) > lbl_8029CB08) {
                CrossVec(&normal, &facing, &actor->rot[0]);
                NormalizeVec3(&actor->rot[0]);
                CrossVec(&actor->rot[0], &normal, &actor->rot[2]);
                NormalizeVec3(&actor->rot[2]);
                actor->rot[1] = normal;
            }
        }
        onSlope = 1;
    }
    actor->pos.x = newPos.x;
    actor->pos.y = newPos.y + obj->rootPos.z;
    actor->pos.z = newPos.z;
    return onSlope;
}
