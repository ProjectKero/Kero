#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/ActorCode38ExtraData.h"
#include "game/ActorTick.h"
#include "game/AlignedMtx44.h"
#include "game/MtxRowConcat.h"
#include "game/PoolNodeList.h"
#include "game/PsVec.h"
#include "game/Scene.h"
#include "game/SharedConstants.h"
#include "game/SinCosPoly.h"
#include "game/TickActorCode38.h"
#include "game/TransformPoint.h"

extern const f32 kNegativeOnePointZero;
extern const f32 lbl_8029D4A8;
extern const f32 lbl_8029D4AC;
extern const f32 lbl_8029D4B0;
extern const f32 lbl_8029D4B4;
extern const f32 lbl_8029D4B8;
extern const f32 lbl_8029D4BC;
extern const f32 lbl_8029D4C0;
extern const f32 lbl_8029D4C4;
extern const f32 lbl_8029D4C8;

/**
 * @note Address: 0x8004A870
 * @note Size: 0x48C
 * @note Match: 93.51% (fuzzy)
 *
 * Per-frame update of a burst of 64 pieces thrown from another actor (the
 * burst takes that actor's extents, and each piece moves `speed` along its
 * direction): every piece moves, its direction bends toward the ground, its
 * heading turns by a rate that grows with its first heading, its speed bleeds
 * off toward a floor and its tumble turns on. Its shape (five points) is
 * rebuilt from the three turning angles and the piece's position. The burst
 * is released once its timer has run out. Returns 0.
 */
s32 TickActorCode38(ActorTick *tick, Actor *actor) {
    ActorCode38ExtraData *extra = actor->extraData;
    AlignedMtx44 final;
    AlignedMtx44 partial;
    AlignedMtx44 headingMtx;
    AlignedMtx44 pitchMtx;
    AlignedMtx44 tumbleMtx;
    Vec point;
    f32 cosine;
    f32 sine;
    f32 dt = tick->dt;
    f32 bend = lbl_8029D4A8 * dt;
    f32 bendSteep = lbl_8029D4AC * dt;
    f32 slow = lbl_8029D4B0 * dt;
    BurstPiece *piece = extra->pieces;
    s32 i;

    actor->extentMin = actor->parent->extentMin;
    actor->extentMax = actor->parent->extentMax;
    for (i = 0; i < BURST_PIECE_COUNT; i++, piece++) {
        Vec step;
        f32 distance;

        step.x = piece->pitchCos * piece->headingCos;
        step.y = piece->pitchSin;
        step.z = piece->pitchCos * piece->headingSin;
        distance = piece->speed * dt;
        ScaleAddVec(&piece->pos, &step, distance, &piece->pos);
        if (piece->pitchSin > lbl_8029D4B4) {
            f32 c = piece->pitchCos;
            f32 s = piece->pitchSin;

            SinCosPoly(&sine, &cosine, bend);
            piece->pitchCos = c * cosine - s * sine;
            piece->pitchSin = s * cosine + c * sine;
        } else {
            f32 c = piece->headingCos;
            f32 s = piece->headingSin;

            SinCosPoly(&sine, &cosine, lbl_8029D4B8 * piece->spinSin * dt);
            piece->headingCos = c * cosine - s * sine;
            piece->headingSin = s * cosine + c * sine;
            if (piece->pitchSin > lbl_8029D4BC) {
                f32 pc = piece->pitchCos;
                f32 ps = piece->pitchSin;

                SinCosPoly(&sine, &cosine, bendSteep);
                piece->pitchCos = pc * cosine - ps * sine;
                piece->pitchSin = ps * cosine + pc * sine;
            }
        }
        if (piece->speed > lbl_8029D4C0) {
            piece->speed = piece->speed - slow;
            if (piece->speed < lbl_8029D4C0) {
                piece->speed = lbl_8029D4C0;
            }
        }
        {
            f32 a = piece->tumbleCos;
            f32 b = piece->tumbleSin;

            cosine = piece->spinCos;
            sine = piece->spinSin;
            piece->tumbleCos = a * cosine - b * sine;
            piece->tumbleSin = b * cosine + a * sine;
        }
        tumbleMtx.m[0][0] = piece->tumbleCos;
        tumbleMtx.m[0][1] = lbl_8029D4B4;
        tumbleMtx.m[0][2] = -piece->tumbleSin;
        tumbleMtx.m[0][3] = lbl_8029D4B4;
        tumbleMtx.m[1][0] = lbl_8029D4B4;
        tumbleMtx.m[1][1] = lbl_8029D4C4;
        tumbleMtx.m[1][2] = lbl_8029D4B4;
        tumbleMtx.m[1][3] = lbl_8029D4B4;
        tumbleMtx.m[2][0] = piece->tumbleSin;
        tumbleMtx.m[2][1] = lbl_8029D4B4;
        tumbleMtx.m[2][2] = piece->tumbleCos;
        tumbleMtx.m[2][3] = lbl_8029D4B4;
        tumbleMtx.m[3][0] = lbl_8029D4B4;
        tumbleMtx.m[3][1] = lbl_8029D4B4;
        tumbleMtx.m[3][2] = lbl_8029D4B4;
        tumbleMtx.m[3][3] = lbl_8029D4C4;
        pitchMtx.m[0][0] = lbl_8029D4C4;
        pitchMtx.m[0][1] = lbl_8029D4B4;
        pitchMtx.m[0][2] = lbl_8029D4B4;
        pitchMtx.m[0][3] = lbl_8029D4B4;
        pitchMtx.m[1][0] = lbl_8029D4B4;
        pitchMtx.m[1][1] = piece->pitchSin;
        pitchMtx.m[1][2] = -piece->pitchCos;
        pitchMtx.m[1][3] = lbl_8029D4B4;
        pitchMtx.m[2][0] = lbl_8029D4B4;
        pitchMtx.m[2][1] = piece->pitchCos;
        pitchMtx.m[2][2] = piece->pitchSin;
        pitchMtx.m[2][3] = lbl_8029D4B4;
        pitchMtx.m[3][0] = lbl_8029D4B4;
        pitchMtx.m[3][1] = lbl_8029D4B4;
        pitchMtx.m[3][2] = lbl_8029D4B4;
        pitchMtx.m[3][3] = lbl_8029D4C4;
        headingMtx.m[0][0] = -piece->headingCos;
        headingMtx.m[0][1] = lbl_8029D4B4;
        headingMtx.m[0][2] = piece->headingSin;
        headingMtx.m[0][3] = lbl_8029D4B4;
        headingMtx.m[1][0] = lbl_8029D4B4;
        headingMtx.m[1][1] = lbl_8029D4C4;
        headingMtx.m[1][2] = lbl_8029D4B4;
        headingMtx.m[1][3] = lbl_8029D4B4;
        headingMtx.m[2][0] = -piece->headingSin;
        headingMtx.m[2][1] = lbl_8029D4B4;
        headingMtx.m[2][2] = -piece->headingCos;
        headingMtx.m[2][3] = lbl_8029D4B4;
        headingMtx.m[3][0] = lbl_8029D4B4;
        headingMtx.m[3][1] = lbl_8029D4B4;
        headingMtx.m[3][2] = lbl_8029D4B4;
        headingMtx.m[3][3] = lbl_8029D4C4;
        ConcatMtx44(partial.m, tumbleMtx.m, pitchMtx.m);
        ConcatMtx44(final.m, partial.m, headingMtx.m);
        final.m[3][0] = piece->pos.x;
        final.m[3][1] = piece->pos.y;
        final.m[3][2] = piece->pos.z;
        point.x = lbl_8029D4B4;
        point.y = piece->length;
        point.z = lbl_8029D4B4;
        TransformPoint(&piece->points[0], &point, final.m);
        point.y = point.y * lbl_8029D4C8;
        point.x = piece->width;
        TransformPoint(&piece->points[1], &point, final.m);
        point.x = -point.x;
        TransformPoint(&piece->points[2], &point, final.m);
        point.x = lbl_8029D4B4;
        point.y = lbl_8029D4B4;
        point.z = kNegativeOnePointZero;
        TransformPoint(&piece->points[3], &point, final.m);
        point.z = -point.z;
        TransformPoint(&piece->points[4], &point, final.m);
    }
    extra->timer = extra->timer - tick->dt;
    if (extra->timer < lbl_8029D4B4) {
        ReleasePoolNode(g_scene->actorPool, actor);
    }
    return 0;
}
