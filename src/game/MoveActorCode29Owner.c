#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorType41ExtraData.h"
#include "game/BuildSideBasisFromDirection.h"
#include "game/EvaluateLoopingCatmullRomSpline.h"
#include "game/PsVec.h"
#include "game/RotatePoint.h"
#include "game/AlignedMtx44.h"
#include "game/fabsf.h"
#include "game/fn_8004281C.h"
#include "game/fn_8004A074.h"
#include "game/MoveActorCode29Owner.h"

extern const f32 lbl_8029E0F4;

/**
 * @note Address: 0x80073AFC
 * @note Size: 0x290
 * @note Match: 99.32% (fuzzy)
 *
 * Moves the owner of a type 0x29 actor along its path for `dt` seconds:
 * copies the owner's position into its data (+0xEC), then, by the flags,
 * walks pathB once (flag 4, returning 0 and resetting when it runs out) or
 * pathA in a loop (flag 2), advancing through the segments whose time has
 * passed, placing the owner at the spline point and turning it toward its
 * direction (fn_8004A074). With neither flag it just drifts the owner
 * along its velocity (+0x94/+0x98/+0x9C, turned to its direction) while
 * the speed (+0xA4) is above lbl_8029E0F4. Returns 1 while still going.
 *
 * NonMatching: the int-to-float bias constant is this compile's own copy
 * (retail's shared lbl_8029E0F8), and retail walks pathB's segment times
 * with a pointer into the data itself (`p = extra + segment * 4`, offset
 * 0x1D8 in each load) where this compile adds 0x1D8 once.
 */
s32 MoveActorCode29Owner(ActorTick *tick, Actor *actor, ActorType41ExtraData *extra, f32 dt) {
    s32 segment;
    u8 *ownerData = (u8 *) extra->owner->extraData;
    f32 *segmentTime;
    AlignedMtx44 basis;
    Vec drift;
    Vec pathBDir;
    Vec pathADir;

    *(Vec *) (ownerData + 0xEC) = extra->owner->pos;
    extra->time = extra->time + dt;
    segment = extra->index;
    if (extra->flags & 4) {
        segmentTime = &extra->timesB[segment];
        while (*segmentTime < extra->time) {
            extra->time -= *segmentTime;
            segment++;
            segmentTime++;
            if (segment >= extra->countBSegments + 2) {
                extra->index = 0;
                return 0;
            }
        }
        EvaluateLoopingCatmullRomSpline(extra->countB, extra->pathB, &extra->owner->pos, segment + extra->time / extra->timesB[segment]);
        pathBDir = extra->owner->rot[2];
        fn_8004A074((DirectionBasis *) extra->owner->rot, &pathBDir, &extra->owner->pos, (Vec *) (ownerData + 0xEC), tick->dt);
    } else if (extra->flags & 2) {
        while (extra->timesA[segment] < extra->time) {
            extra->time -= extra->timesA[segment];
            segment++;
            if (segment >= extra->countA) {
                segment = 0;
            }
        }
        EvaluateLoopingCatmullRomSpline(extra->countA, extra->pathA, &extra->owner->pos, segment + extra->time / extra->timesA[segment]);
        pathADir = extra->owner->rot[2];
        fn_8004A074((DirectionBasis *) extra->owner->rot, &pathADir, &extra->owner->pos, (Vec *) (ownerData + 0xEC), tick->dt);
    } else if (fabsf(*(f32 *) (ownerData + 0xA4)) > lbl_8029E0F4) {
        drift.x = *(f32 *) (ownerData + 0x94);
        drift.y = *(f32 *) (ownerData + 0x9C);
        drift.z = *(f32 *) (ownerData + 0x98);
        BuildBasisFromDirection(&extra->owner->rot[2], basis.m);
        RotatePoint(&drift, &drift, basis.m);
        AddVec(&extra->owner->pos, &extra->origin, &drift);
    }
    extra->index = segment;
    return 1;
}
