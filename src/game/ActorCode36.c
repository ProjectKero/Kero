/* ACTOR_CODE_36, a path the player rides: its tick and ride step, the extra data setter and the builder of its stretches; one retail unit (they share the constants at 0x8029E5E8). */

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorInitValueSecondHopTargets.h"
#include "game/ActorTick.h"
#include "game/ComputeNormalizedDelta.h"
#include "game/ComputeTriangleCross.h"
#include "game/EvaluateLoopingCatmullRomSpline.h"
#include "game/FireActorMovementEvent.h"
#include "game/FloatSplitUtil.h"
#include "game/GameState.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/InvokeMarkerCallbackE.h"
#include "game/NormalizeVec3Into.h"
#include "game/PathExtraData.h"
#include "game/PsVec.h"
#include "game/RenderSlotExtraData.h"
#include "game/ResolvedCourseHandle.h"
#include "game/SharedConstants.h"
#include "game/StartActorEvent.h"
#include "game/StartWalkerLaunch.h"
#include "game/StepRailRide.h"
#include "game/TickActorCode36.h"
#include "game/UnitAxes.h"
#include "game/Vec3NormalizeH.h"
#include "game/fabsf.h"
#include <string.h>
#include "game/AllocExtraBuffer.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/Scene.h"
#include "game/BuildShapePathExtraData.h"


extern const f32 lbl_8029E5E8;


extern const f32 lbl_8029E5EC;


extern const f32 lbl_8029E5F0;


extern const f32 lbl_8029E5F4;


extern const f32 lbl_8029E5F8;


extern const f32 lbl_8029E5FC;

/* Whether the player is in one of the walking poses (9 to 0x1D) a path can be grabbed from. */
static inline BOOL IsPlayerInGrabPose(Actor *player) {
    BOOL grabbable;

    if (player != NULL) {
        s32 pose = ((RenderSlotExtraData *) player->extraData)->pose;

        grabbable = FALSE;
        if (pose >= 9 && pose <= 0x1D) {
            grabbable = TRUE;
        }
    } else {
        grabbable = FALSE;
    }
    return grabbable;
}

/**
 * @note Address: 0x80086A24
 * @note Size: 0x36C
 * @note Match: 99.50% (fuzzy)
 *
 * The tick of ACTOR_CODE_36, a path (the stretches BuildShapePathExtraData
 * made from its shape) the player can ride. While nobody is on it
 * (flags bit 0 clear) it counts the cooldown down; once the player is in a
 * walking pose (9 to 0x1D), is within the path's bounds and is within
 * `radius` of the line through one of the stretches (no more than the length
 * of the path away, and ahead of its start), it takes hold: the stretch is
 * remembered, the player's walker is reset by firing event 0x1E, the rider
 * starts at the player and a sound plays at its position and the sliding
 * sound starts. While riding it steps the ride (StepRailRide), or lets go if
 * the player is gone.
 *
 * NonMatching: register numbering only (the loop's stretch pointer and index
 * swap, and the pose test keeps its flag in r3).
 */
void TickActorCode36(ActorTick *tick, Actor *actor) {
    Actor *player = g_levelData->player;
    PathExtraData *path = actor->extraData;
    s32 i;

    if (path->flags & 1) {
        if (player == NULL || path->index < 0) {
            path->flags &= ~1;
        } else if (!(((RenderSlotExtraData *) player->extraData)->flags & 0x80)) {
            StepRailRide(player, path, tick);
        }
        return;
    }
    if (player == NULL) {
        return;
    }
    if (((RenderSlotExtraData *) player->extraData)->flags & 0x80) {
        return;
    }
    if (path->cooldown > lbl_8029E5E8) {
        path->cooldown = path->cooldown - tick->dt;
        return;
    }
    if (IsPlayerInGrabPose(player)) {
        f32 radiusSq;

        if (actor->pos.x + actor->extentMin.x <= player->pos.x + player->extentMax.x
            && actor->pos.x + actor->extentMax.x >= player->pos.x + player->extentMin.x
            && actor->pos.y + actor->extentMin.y <= player->pos.y + player->extentMax.y
            && actor->pos.y + actor->extentMax.y >= player->pos.y + player->extentMin.y
            && actor->pos.z + actor->extentMin.z <= player->pos.z + player->extentMax.z
            && actor->pos.z + actor->extentMax.z >= player->pos.z + player->extentMin.z) {
            radiusSq = path->radius * path->radius;
            if (!(g_levelData->flags & 0x820)) {
                for (i = 0; i < path->count - 1; i++) {
                    Vec toStart;
                    Vec direction;
                    f32 length;
                    f32 along;

                    if (!(SquareDistVec(&player->pos, &path->stretches[i].midpoint) <= path->stretches[i].length)) {
                        continue;
                    }
                    length = ComputeNormalizedDelta(&direction, &path->stretches[i].center, &path->stretches[i + 1].center);
                    SubVec(&toStart, &player->pos, &path->stretches[i].center);
                    along = DotVec(&toStart, &direction);
                    if (!(along >= lbl_8029E5E8) || !(along <= length)) {
                        continue;
                    }
                    ScaleVec(&direction, &direction, along);
                    if (SquareDistVec(&toStart, &direction) <= radiusSq) {
                        path->index = i;
                        path->flags |= 1;
                        ((RenderSlotExtraData *) player->extraData)->stateTime = lbl_8029E5E8;
                        FireActorMovementEvent(player, 0x1E);
                        path->position = player->pos;
                        path->current = player->pos;
                        path->previous = path->current;
                        PlaySfxAtPositionB(0xD0, &player->pos, lbl_8029E5EC);
                        path->sfx = PlaySfx(0xD1);
                        return;
                    }
                }
            }
        }
    }
}

/**
 * @note Address: 0x80086D90
 * @note Size: 0x6FC
 * @note Match: 85.67% (fuzzy)
 *
 * One step of the player riding `path` (TickActorCode36): the rider's place on
 * the path (`position`) is carried along the stretch it is on at `speed` and
 * pulled onto it by `pull`, onto the next stretch when it passes the end of
 * this one and, past the last, off the path: the player is launched along its
 * heading, half as fast, and the path can be grabbed again after a second.
 * The player itself goes to the point of the path under the rider, found on
 * the spline through the two stretch centres around it and the one on either
 * side, and turns to face along its way (the up axis from the plane of three
 * stretches, each axis moving a quarter of the way to its new direction per
 * step) when that is more than a few degrees off. The velocity is kept in the
 * player's extra data, and the sliding sound stops with the ride.
 *
 * NonMatching: this keeps one more float saved (the step along the stretch is
 * divided out later than in retail) and the paired-single orientation maths
 * is scheduled differently (16 bytes over).
 */
void StepRailRide(Actor *player, PathExtraData *path, ActorTick *tick) {
    RenderSlotExtraData *playerExtra = player->extraData;
    s32 index = path->index;
    Vec *start = &path->stretches[index].center;
    f32 length;
    f32 progress;
    f32 along;
    Vec points[5];
    Vec offset;
    Vec direction;
    Vec anchor;
    Vec velocity;
    Vec normal;
    Vec side;
    f32 whole;
    PathStretch *walk;
    Vec *out;
    s32 k;
    s32 i;

    length = ComputeNormalizedDelta(&direction, start, &path->stretches[index + 1].center);
    SubVec(&offset, &path->position, start);
    progress = DotVec(&offset, &direction);
    if (progress > length) {
        index++;
        if (index >= path->count - 1) {
            offset.x = direction.x;
            offset.y = lbl_8029E5E8;
            offset.z = direction.z;
            NormalizeVec3(&offset);
            StartWalkerLaunch(player, &offset, lbl_8029E5F0 * (path->speed * DotVec(&offset, &direction)),
                              lbl_8029E5F0 * (path->speed * DotVec(&g_unitAxes[1], &direction)));
            path->flags &= ~1;
            path->cooldown = lbl_8029E5F4;
            if (path->sfx != 0) {
                ForwardToThunk800CD3A8(path->sfx);
                path->sfx = 0;
            }
            PlaySfxAtPositionB(0xD2, &player->pos, lbl_8029E5EC);
            return;
        }
        path->index = index;
        start = &path->stretches[index].center;
        length = ComputeNormalizedDelta(&direction, start, &path->stretches[index + 1].center);
        SubVec(&offset, &path->position, start);
        progress = DotVec(&offset, &direction);
    }
    along = fabsf(progress);
    progress = progress / length;
    ScaleVec(&velocity, &direction, path->speed);
    ScaleVec(&anchor, &direction, along);
    SubVec(&anchor, &anchor, &offset);
    ScaleAddVec(&velocity, &anchor, path->pull, &velocity);
    ScaleAddVec(&path->position, &velocity, tick->dt, &path->position);
    playerExtra->velocity = velocity;
    k = index - 1;
    walk = &path->stretches[k];
    out = points;
    for (i = 0; i < 2; i++) {
        if (k < 0) {
            out[0] = path->stretches[0].center;
        } else if (k >= path->count - 1) {
            out[0] = path->stretches[path->count - 1].center;
        } else {
            out[0] = walk[0].center;
        }
        k++;
        if (k < 0) {
            out[1] = path->stretches[0].center;
        } else if (k >= path->count - 1) {
            out[1] = path->stretches[path->count - 1].center;
        } else {
            out[1] = walk[1].center;
        }
        out += 2;
        walk += 2;
        k++;
    }
    points[4] = points[0];
    EvaluateLoopingCatmullRomSpline(4, &points[1], &player->pos, progress);
    path->previous = path->current;
    path->current = player->pos;
    if (ComputeNormalizedDelta(&direction, &path->previous, &path->current) > lbl_8029E5F8) {
        if (DotVec(&direction, &player->rot[2]) < lbl_8029E5FC) {
            if (index < path->count - 2) {
                ComputeTriangleCross(&normal, &path->stretches[index].center, &path->stretches[index + 1].center,
                                     &path->stretches[index + 2].center);
            } else {
                ComputeTriangleCross(&normal, &path->stretches[index - 1].center, &path->stretches[index].center,
                                     &path->stretches[index + 1].center);
            }
            if (normal.y < lbl_8029E5E8) {
                normal.y = -normal.y;
            }
            CrossVec(&direction, &normal, &side);
            CrossVec(&side, &direction, &normal);
            NormalizeVec3(&normal);
            AverageVec4(&player->rot[2], &player->rot[2], &player->rot[2], &player->rot[2], &direction);
            AverageVec4(&player->rot[1], &player->rot[1], &player->rot[1], &player->rot[1], &normal);
            CrossVec(&player->rot[2], &player->rot[1], &player->rot[0]);
            NormalizeVec3(&player->rot[0]);
            NormalizeVec3(&player->rot[1]);
            NormalizeVec3(&player->rot[2]);
        }
    }
    velocity.y = lbl_8029E5E8;
    NormalizeVec3Into(&playerExtra->unkF8, &velocity);
    if (g_resolvedCourseHandle.hazardSoundSlot != 0) {
        SplitFloatToFloat(&whole, playerExtra->stateTime + tick->dt);
        if (whole > playerExtra->stateTime) {
            StartActorEvent(tick->eventRecords, g_resolvedCourseHandle.hazardSoundSlot, (void *) 7, 0);
        }
    }
}

/**
 * @note Address: 0x8008748C
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Stores 3 floats into the actor's own extra-data buffer at
 * +0x1C/+0x20/+0x24 (a position-like triple). Confirmed caller is
 * OpConfigureRenderSlotFromCtx (game/ConfigureRenderSlotFromCtx.c),
 * forwarding 3 floats read from immediately before its own `ctx`
 * argument. Real field meaning unconfirmed beyond the offsets/widths.
 * `extraData` is re-read fresh for each store (not cached into a local)
 * - matches retail's own re-fetch shape, load-bearing for the match.
 */
void SetActorExtraDataFloats0x1C0x200x24(Actor *actor, f32 x, f32 y, f32 z) {
    *(f32 *) ((u8 *) actor->extraData + 0x1C) = x;
    *(f32 *) ((u8 *) actor->extraData + 0x20) = y;
    *(f32 *) ((u8 *) actor->extraData + 0x24) = z;
}

/**
 * @note Address: 0x800874A8
 * @note Size: 0x21C
 * @note Match: 100% (fuzzy)
 *
 * Builds the path extra data of `actor` from its shape (the shape table
 * entry its param2 picks): one stretch per point list of the shape, each
 * stretch's centre being the mean of the points its list indexes. Then, for
 * each stretch but the last, works out the distance to the next centre and
 * the point halfway between them. Real shape layout names are unconfirmed:
 * +0x20/+0x22 are the point counts of two groups (the lists follow the points
 * at +0x30), +0x24 the number of lists.
 *
 * NonMatching: byte-identical code; the only difference is the relocation of
 * the int-to-float bias constant (retail's shared lbl_8029E600 vs this
 * compile's own local copy).
 */
void BuildShapePathExtraData(Actor *actor) {
    s32 size;
    u8 *shape;
    PathExtraData *extra;
    Vec *points;
    u16 *list;
    PathStretch *stretch;
    Vec delta;
    s32 i;
    s32 j;

    shape = (u8 *) g_scene->shapeTable->entries[actor->param2].shape;
    size = *(u16 *) (shape + 0x24) * sizeof(PathStretch) + 0x5C;
    extra = (PathExtraData *) AllocExtraBuffer(actor, size, 0);
    if (extra == NULL) {
        return;
    }
    actor->extraData = extra;
    memset(extra, 0, size);
    points = (Vec *) (shape + 0x30);
    extra->count = *(u16 *) (shape + 0x24);
    stretch = extra->stretches;
    extra->index = -1;
    extra->radius = lbl_8029E5F4;
    list = (u16 *) ((u8 *) points + *(u16 *) (shape + 0x20) * 0xC + *(u16 *) (shape + 0x22) * 0xC);
    for (i = 0; i < extra->count; i++) {
        stretch->center = points[list[1]];
        for (j = 1; j < list[0]; j++) {
            AddVecInPlace(&stretch->center, &points[list[1 + j]]);
        }
        ScaleVec(&stretch->center, &stretch->center, lbl_8029E5F4 / (f32) list[0]);
        stretch++;
        list += list[0] + 1;
    }
    stretch = extra->stretches;
    for (i = 0; i < extra->count - 1; i++) {
        SubVec(&delta, &stretch[0].center, &stretch[1].center);
        stretch->length = ComputeDistance3D(&delta.x);
        MidpointVec(&stretch->midpoint, &stretch[0].center, &stretch[1].center);
        stretch++;
    }
}
