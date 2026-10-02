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
s32 HitActorCode04(Actor *target, Actor *mover, void *moverPos) {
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
        NormalizeVec3(&axis.x);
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

    if (target->flags & 0x800000) {
        StartActorEvent((s32) g_scene->eventRecords, target->unk18, target, 1);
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
    PlaySfxAtPositionB(0x11c, &target->pos.x, 20.0f);
    return 1;
}
