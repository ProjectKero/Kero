#include <dolphin/types.h>
#include "game/HitActorCode04.h"
#include "game/Actor.h"
#include "game/Scene.h"
#include "game/GameState.h"
#include "game/UnitAxes.h"
#include "game/Vec3NormalizeH.h"
#include "game/FireActorMovementEvent.h"
#include "game/RandomSign.h"
#include "game/StartActorEvent.h"
#include "game/MTRandom.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/MathConstants.h"
#include "game/PsVec.h"
#include "game/ActorType4ExtraData.h"
#include <dolphin/mtx.h>
#include "game/BuildRotationMatrices.h"
#include "game/EvaluateEasingCurve.h"
#include "game/Mtx44Identity.h"
#include "game/MtxRowConcat.h"
#include "game/RotateVectors.h"
#include "game/SharedConstants.h"
#include "game/SinPoly.h"
#include "game/TransformPoint.h"
#include "game/ResetWalkerForLaunch.h"
#include "game/TickActorType4Swing.h"
#include "game/TickActorType4Wobble.h"
#include "game/TickActorType4SwingOut.h"
#include "game/AlignedMtx44.h"
#include "game/RotatePoint.h"


/**
 * @note Address: 0x80053664
 * @note Size: 0x30C
 * @note Match: 96.59% (fuzzy)
 *
 * One of game/DispatchActorHit.c's own subtype hit handlers (subtype 4;
 * real `(target, mover, moverPos)` signature already established by
 * that dispatcher - `moverPos` is a genuine dead argument here, never
 * read).
 *
 * Fails (returns 0) if `mover`'s own `extraData->0x0` bit `0x80` is
 * set, or `g_levelData->0x4` has bits `0x820` set, or `target`'s own
 * `extraData->0x34` (u16) is already non-zero, or `mover`'s own
 * `extraData->0x7a` state isn't 6, 14, or 15. Otherwise:
 * `FireActorMovementEvent(mover, 8)`, computes a normalized rotation axis (a real
 * Gekko paired-single cross-product shuffle between `mover`'s and
 * `target`'s own position deltas and `g_unitAxes[1]`, same idiom as
 * game/UpdateCorridorFollowMovementStates.c's own documented cross-product
 * block) into `target`'s own `+0x28/+0x2c/+0x30`, then picks a base
 * angle (+-pi/2, via a dot-product-style sign test against `target`'s
 * own `+0x44/+0x48/+0x4c` and the cross-product's own pre-normalize
 * value) and adds a random jitter (`(MTRandomSmall() % 5) *
 * RandomSign()` degrees, converted to radians) to it, storing the
 * result into `target->0x24`. Forwards event 1 to `target` (flags bit
 * `0x800000` gate), then overwrites a large block of `target`'s own
 * `extraData` fields (`+0x6c/+0x70/+0x74/+0x78/+0x7c/+0x80/+0x84/+0x88/
 * +0x8c` from `target`'s own pre-overwrite `+0x48/+0x4c/+0x50/+0x54/
 * +0x58/+0x5c/+0x60/+0x64/+0x68`, and `+0x90/+0x94/+0x98/+0x9c/+0xa0/
 * +0xa4/+0xa8/+0xac/+0xb0/+0xb4/+0xb8/+0xbc` from `mover`'s own
 * `+0x38..+0x64`), sets `target->0x20` to 0.0f, sets flag bit `0x1` on
 * `target->0x36`, caches `mover` into `target->0x1c`, sets
 * `target->0x34` to 1, plays SFX `0x11c` at `target`'s own
 * position (`+0x38`) with the fixed extra float `20.0f`, and returns 1.
 *
 * The axis is `g_unitAxes[1] x (mover - target)` (SubVec/CrossVec); the
 * base angle's sign comes from that vector's dot with `target`'s own
 * +0x44 axis.
 *
 * NonMatching: float constants (retail's shared pool names) and the
 * dot-product compare schedule differ.
 */
s32 HitActorCode04(Actor *target, Actor *mover, Vec *moverPos) {
    u8 *moverExtra = (u8 *) mover->extraData;
    u8 *targetExtra;

    if (*(u32 *) moverExtra & 0x80) {
        return 0;
    }
    targetExtra = (u8 *) target->extraData;
    if (g_levelData->flags & 0x820) {
        return 0;
    }
    if (*(u16 *) (targetExtra + 0x34) != 0) {
        return 0;
    }
    if (moverExtra[0x7a] != 6 && moverExtra[0x7a] != 14 && moverExtra[0x7a] != 15) {
        return 0;
    }

    FireActorMovementEvent(mover, 8);

    {
        Vec diff;
        Vec axis;
        Vec heading;
        f32 baseAngle;
        s32 mod5;
        s32 speed;
        f32 jitterDeg;

        SubVec(&diff, &mover->pos, &target->pos);
        CrossVec(&g_unitAxes[1], &diff, &axis);
        NormalizeVec3(&axis);
        *(f32 *) (targetExtra + 0x28) = axis.x;
        *(f32 *) (targetExtra + 0x2c) = axis.y;
        *(f32 *) (targetExtra + 0x30) = axis.z;

        heading.x = target->rot[0].x;
        heading.y = target->rot[0].y;
        heading.z = target->rot[0].z;
        if (0.0f + DotVec(&diff, &heading) > 0.0f) {
            baseAngle = -(PI_F / 2.0f);
        } else {
            baseAngle = (PI_F / 2.0f);
        }

        speed = RandomSign();
        mod5 = MTRandomSmall() % 5;
        jitterDeg = (f32) (mod5 * speed);
        *(f32 *) (targetExtra + 0x24) = baseAngle + jitterDeg * 3.1415927410125732f / 180.0f;
    }

    if (target->flags & ACTOR_FLAG_HAS_EVENT) {
        StartActorEvent(g_scene->eventRecords, target->unk18, target, 1);
    }

    *(Vec *) (targetExtra + 0x6c) = *(Vec *) (targetExtra + 0x48);
    *(Vec *) (targetExtra + 0x78) = *(Vec *) (targetExtra + 0x54);
    *(Vec *) (targetExtra + 0x84) = *(Vec *) (targetExtra + 0x60);
    *(Vec *) (targetExtra + 0xb4) = mover->pos;
    *(Vec *) (targetExtra + 0x90) = mover->rot[0];
    *(Vec *) (targetExtra + 0x9c) = mover->rot[1];
    *(Vec *) (targetExtra + 0xa8) = mover->rot[2];

    *(f32 *) (targetExtra + 0x20) = 0.0f;
    *(u16 *) (targetExtra + 0x36) |= 1;
    *(Actor **) (targetExtra + 0x1c) = mover;
    *(u16 *) (targetExtra + 0x34) = 1;
    PlaySfxAtPositionB(0x11c, &target->pos, 20.0f);
    return 1;
}

/**
 * @note Address: 0x80053970
 * @note Size: 0x408
 * @note Match: 97.66% (fuzzy)
 *
 * Tick of the subtype 4 actor (the swing whose hit handler is HitActorCode04),
 * by the state in its extra data. State 1 is TickActorType4SwingOut (the swing out) and
 * state 4 TickActorType4Wobble; the others are done here. State 2 swings the rider back
 * the other way until the settle time is up, then fires event 2 and goes to
 * state 3. State 3 lets the rider go (event 3, ResetWalkerForLaunch), then rocks the
 * actor with a fading oscillation until its time is up and goes to state 5.
 * State 5 turns the actor back to the basis it started with, fires event 4
 * and goes to state 0.
 *
 * NonMatching: in state 3 retail keeps only the fade across the SinPoly call
 * and this compile also holds the remaining time and its constant.
 */
void TickActorType4Swing(Scene *scene, Actor *actor) {
    ActorType4ExtraData *extra = actor->extraData;
    Actor *rider;
    Mtx44 both;
    Mtx44 posShift;
    Mtx44 negShift;
    Mtx44 turn;
    Mtx44 oscillation;
    Mtx44 back;

    switch (extra->state) {
    case 1:
        TickActorType4SwingOut(scene, actor, extra);
        return;
    case 4:
        TickActorType4Wobble(scene, actor, extra);
        return;
    case 2:
        rider = extra->rider;
        extra->timer = extra->timer + scene->frameDt;
        if (extra->timer >= extra->settleDuration) {
            if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                StartActorEvent(g_scene->eventRecords, actor->unk18, actor, 2);
            }
            extra->riderStartRot[0].x = actor->rot[0].x;
            extra->riderStartRot[0].y = actor->rot[0].y;
            extra->riderStartRot[0].z = actor->rot[0].z;
            extra->riderStartRot[1].x = actor->rot[1].x;
            extra->riderStartRot[1].y = actor->rot[1].y;
            extra->riderStartRot[1].z = actor->rot[1].z;
            extra->riderStartRot[2].x = actor->rot[2].x;
            extra->riderStartRot[2].y = actor->rot[2].y;
            extra->riderStartRot[2].z = actor->rot[2].z;
            extra->timer = 0.0f;
            extra->state = 3;
            return;
        }
        AxisAngleToMtx44(turn, &extra->axis, -extra->swingAngle * EvaluateEasingCurve(2, extra->timer, extra->settleDuration));
        RotateVectors(turn, actor->rot, extra->riderStartRot, 3);
        actor->flags |= ACTOR_FLAG_ROTATED;
        Mtx44Identity(negShift);
        Mtx44Identity(posShift);
        negShift[3][0] = -actor->pos.x;
        negShift[3][1] = -actor->pos.y;
        negShift[3][2] = -actor->pos.z;
        posShift[3][0] = actor->pos.x;
        posShift[3][1] = actor->pos.y;
        posShift[3][2] = actor->pos.z;
        ConcatMtx44(both, negShift, turn);
        ConcatMtx44(negShift, both, posShift);
        TransformPoint(&rider->pos, &extra->riderOffset, negShift);
        RotateVectors(turn, rider->rot, extra->riderRot, 3);
        rider->flags |= ACTOR_FLAG_ROTATED;
        return;
    case 3: {
        f32 remaining;
        f32 fade;
        f32 wave;

        rider = extra->rider;
        if (extra->flags & 1) {
            u8 *riderRecord;

            if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                StartActorEvent(g_scene->eventRecords, actor->unk18, actor, 3);
            }
            riderRecord = *(u8 **) ((u8 *) extra->rider->extraData + 0x110);
            *(f32 *) (riderRecord + 0x24) = rider->rot[2].x;
            *(f32 *) (riderRecord + 0x28) = 0.0f;
            *(f32 *) (riderRecord + 0x2C) = rider->rot[2].z;
            ResetWalkerForLaunch(rider, 0, extra->unk38, -0.7853982f);
            extra->flags &= 0xFFFE;
            extra->rider = NULL;
        }
        extra->timer = extra->timer + scene->frameDt;
        remaining = 3.0f - extra->timer;
        if (remaining <= 0.0f) {
            extra->timer = 0.0f;
            extra->state = 5;
            return;
        }
        fade = remaining / 3.0f;
        wave = SinPoly(5.0f * extra->timer);
        AxisAngleToMtx44(oscillation, &extra->axis, -extra->swingAngle * (fade * wave));
        RotateVectors(oscillation, actor->rot, extra->riderStartRot, 3);
        actor->flags |= ACTOR_FLAG_ROTATED;
        return;
    }
    case 5:
        extra->timer = extra->timer + scene->frameDt;
        if (extra->timer >= 1.5f) {
            actor->rot[0].x = extra->baseRot[0].x;
            actor->rot[0].y = extra->baseRot[0].y;
            actor->rot[0].z = extra->baseRot[0].z;
            actor->rot[1].x = extra->baseRot[1].x;
            actor->rot[1].y = extra->baseRot[1].y;
            actor->rot[1].z = extra->baseRot[1].z;
            actor->rot[2].x = extra->baseRot[2].x;
            actor->rot[2].y = extra->baseRot[2].y;
            actor->rot[2].z = extra->baseRot[2].z;
            extra->timer = 0.0f;
            extra->state = 0;
            if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                StartActorEvent(g_scene->eventRecords, actor->unk18, actor, 4);
                return;
            }
        } else {
            RotYToMtx44(back, extra->turn * (1.0f - extra->timer / 1.5f));
            RotateVectors(back, actor->rot, extra->baseRot, 3);
            actor->flags |= ACTOR_FLAG_ROTATED;
            return;
        }
        break;
    }
}

/**
 * @note Address: 0x80053D78
 * @note Size: 0x268
 * @note Match: 93.00% (fuzzy)
 *
 * One of game/DispatchActorHit.c's own subtype hit-handler family's per-frame
 * state delegates - only caller is this cluster's own state machine
 * (game/TickActorType4Swing.c, not yet landed), tail-called as
 * `TickActorType4Wobble(a, self, extra)` (same `(a, self, extra)` shape as game/
 * TickActorCode26Charge.c's own sibling). `a`'s own `+0x4` is the per-frame delta
 * time.
 *
 * Returns 1 ("finished") once `extra->0x20` (a timer) exceeds
 * `7.0f * extra->0x40` (a duration field), after resetting it to 0 and
 * advancing state to 5; returns 0 ("still running") on every other
 * path, after the rest of this function's own work below. Otherwise
 * computes a progress ratio and an oscillating angle; once that angle
 * exceeds pi and `extra->0x36` bit 0 is still set, forwards event 3 (if
 * `self`'s own flags bit `0x800000` is set) and, on `extra->0x1c`'s own
 * cached actor: writes a derived offset into its own `extraData->0x110`
 * sub-object's `+0x24/+0x28/+0x2c`, calls `ResetWalkerForLaunch(linked, 0,
 * extra->0x38, -pi/4)`, clears `extra->0x36` bit 0, and clears
 * `extra->0x1c`.
 *
 * Always (whether or not the above hit-apply ran): computes a
 * shrinking-oscillation rotation angle from 2 nested `SinPoly` calls and
 * builds a rotation matrix (`AxisAngleToMtx44`) around the axis cached
 * at `extra->0x28`, applying it to `self->0x44` (a basis) into
 * `extra->0x6c`, then marks `self` ACTOR_FLAG_ROTATED. If
 * `extra->0x36` bit 0 is (still) set, additionally builds a
 * rotate-about-`self`'s-own-position matrix (translate by `-self->pos`,
 * apply the axis-angle matrix, translate back by `+self->pos`) and
 * applies it to the linked actor's own position (`TransformPoint`) and
 * basis (`RotateVectors` into its own `+0x90`), setting its own flags
 * ACTOR_FLAG_ROTATED too.
 *
 * Finishes by advancing `extra->0x20` by `a->0x4` (delta time) unless
 * the early-exit (timer threshold) path already returned.
 *
 * NonMatching first pass: control flow/field offsets/call arguments
 * cross-checked against ground-truth disasm
 * (build/GKREB2/asm/auto_01_80053970_text.s). Written as plain scalar C
 * (retail's own real body here is ordinary scalar float math, no
 * paired-single SIMD, confirmed via disasm). Real struct/field names
 * beyond the confirmed `Actor.extraData`/`Actor.flags` fields are
 * unconfirmed - kept as raw offsets, same bar as this project's other
 * sibling clusters (game/HitActorCode13.c).
 */
s32 TickActorType4Wobble(void *a, Actor *self, void *extra) {
    u8 *rec = (u8 *) extra;
    f32 threshold = 7.0f * *(f32 *) (rec + 0x40);

    if (*(f32 *) (rec + 0x20) > threshold) {
        *(f32 *) (rec + 0x20) = 0.0f;
        *(u16 *) (rec + 0x34) = 5;
        return 1;
    }

    {
        f32 t = *(f32 *) (rec + 0x20) / *(f32 *) (rec + 0x40);
        f32 angle = 3.1415927f * t * 0.5f + 1.5707964f;

        if (angle > 3.1415927f && (*(u16 *) (rec + 0x36) & 1) != 0) {
            Actor *linked = *(Actor **) (rec + 0x1c);
            u8 *linkedExtra;
            u8 *sub;

            if (self->flags & ACTOR_FLAG_HAS_EVENT) {
                StartActorEvent(g_scene->eventRecords, self->unk18, self, 3);
            }

            linkedExtra = (u8 *) linked->extraData;
            sub = *(u8 **) (linkedExtra + 0x110);
            *(f32 *) (sub + 0x24) = *(f32 *) ((u8 *) linked + 0x5c);
            *(f32 *) (sub + 0x28) = 0.0f;
            *(f32 *) (sub + 0x2c) = *(f32 *) ((u8 *) linked + 0x64);
            ResetWalkerForLaunch((Actor *) linked, 0, *(f32 *) (rec + 0x38), -0.7853982f);
            *(u16 *) (rec + 0x36) &= ~1;
            *(s32 *) (rec + 0x1c) = 0;
        }
    }

    {
        AlignedMtx44 axisMtx;
        f32 t2 = *(f32 *) (rec + 0x20) / *(f32 *) (rec + 0x40);
        f32 s1 = SinPoly(t2);
        f32 s2 = SinPoly(3.1415927f * s1 * 0.5f + 1.5707964f);
        f32 progress = *(f32 *) (rec + 0x20) / threshold;
        f32 rotAngle = *(f32 *) (rec + 0x44)
                       * (2.0f * (s2 - 2.0f))
                       * (1.0f - progress);

        AxisAngleToMtx44(axisMtx.m, (Vec *) (rec + 0x28), rotAngle);
        RotateVectors(axisMtx.m, (u8 *) self + 0x44, rec + 0x6c, 3);
        self->flags |= ACTOR_FLAG_ROTATED;

        if (*(u16 *) (rec + 0x36) & 1) {
            AlignedMtx44 negTranslate;
            AlignedMtx44 posTranslate;
            AlignedMtx44 combined;
            Actor *linked = *(Actor **) (rec + 0x1c);

            Mtx44Identity(negTranslate.m);
            Mtx44Identity(posTranslate.m);
            negTranslate.m[3][0] = -self->pos.x;
            negTranslate.m[3][1] = -self->pos.y;
            negTranslate.m[3][2] = -self->pos.z;
            posTranslate.m[3][0] = self->pos.x;
            posTranslate.m[3][1] = self->pos.y;
            posTranslate.m[3][2] = self->pos.z;

            ConcatMtx44(combined.m, negTranslate.m, axisMtx.m);
            ConcatMtx44(negTranslate.m, combined.m, posTranslate.m);

            TransformPoint(&linked->pos.x, rec + 0xb4, negTranslate.m);
            RotateVectors(negTranslate.m, (u8 *) linked + 0x44, rec + 0x90, 3);
            linked->flags |= ACTOR_FLAG_ROTATED;
        }
    }

    *(f32 *) (rec + 0x20) += *(f32 *) ((u8 *) a + 0x4);
    return 0;
}

/**
 * @note Address: 0x80053FE0
 * @note Size: 0x28C
 * @note Match: 100.00% (fuzzy)
 *
 * Tick of the subtype 4 swing (see HitActorCode04): the actor turns its
 * `rider` about `extra->axis` and Y by the eased fraction of the swing's
 * total angles, the rider's own basis and position following. Once the
 * timer reaches the duration it runs the actor's event 2, turns the
 * actor's saved basis and axis a final time by the whole Y turn, copies
 * the rider's basis and moves the rider's offset about the actor by the same
 * turn, and sets state 4. Always returns 1.
 */
s32 TickActorType4SwingOut(Scene *scene, Actor *actor, ActorType4ExtraData *extra) {
    Actor *rider = extra->rider;
    AlignedMtx44 both;
    AlignedMtx44 turn;
    AlignedMtx44 shift;
    AlignedMtx44 axisMtx;
    AlignedMtx44 yMtx;
    Vec moved;
    Vec delta;
    f32 t;

    extra->timer = extra->timer + scene->frameDt;
    if (extra->timer >= extra->duration) {
        extra->timer = 0.0f;
        if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
            StartActorEvent(g_scene->eventRecords, actor->unk18, actor, 2);
        }
        RotYToMtx44(turn.m, extra->turn);
        RotateVectors(turn.m, extra->riderStartRot, extra->baseRot, 3);
        extra->riderRot[0].x = rider->rot[0].x;
        extra->riderRot[0].y = rider->rot[0].y;
        extra->riderRot[0].z = rider->rot[0].z;
        extra->riderRot[1].x = rider->rot[1].x;
        extra->riderRot[1].y = rider->rot[1].y;
        extra->riderRot[1].z = rider->rot[1].z;
        extra->riderRot[2].x = rider->rot[2].x;
        extra->riderRot[2].y = rider->rot[2].y;
        extra->riderRot[2].z = rider->rot[2].z;
        RotYToMtx44(turn.m, extra->turn);
        RotatePoint(&extra->axis, &extra->axis, turn.m);
        Mtx44Identity(shift.m);
        shift.m[3][0] = -actor->pos.x;
        shift.m[3][1] = -actor->pos.y;
        shift.m[3][2] = -actor->pos.z;
        ConcatMtx44(turn.m, shift.m, turn.m);
        shift.m[3][0] = actor->pos.x;
        shift.m[3][1] = actor->pos.y;
        shift.m[3][2] = actor->pos.z;
        ConcatMtx44(turn.m, turn.m, shift.m);
        TransformPoint(&extra->riderOffset, &extra->riderOffset, turn.m);
        extra->state = 4;
        return 1;
    }
    t = EvaluateEasingCurve(1, extra->timer, extra->duration);
    AxisAngleToMtx44(axisMtx.m, &extra->axis, extra->swingAngle * t);
    RotYToMtx44(yMtx.m, extra->turn * t);
    ConcatMtx44(both.m, axisMtx.m, yMtx.m);
    RotateVectors(both.m, actor->rot, extra->riderStartRot, 3);
    actor->flags |= ACTOR_FLAG_ROTATED;
    SubVec(&delta, &extra->riderOffset, &actor->pos);
    TransformPoint(&moved, &delta, both.m);
    AddVec(&rider->pos, &actor->pos, &moved);
    RotateVectors(both.m, rider->rot, extra->riderRot, 3);
    rider->flags |= ACTOR_FLAG_ROTATED;
    return 1;
}
