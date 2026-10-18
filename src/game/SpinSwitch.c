#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <stddef.h>

#include "game/RenderSlotExtraData.h"
#include "game/MotionSweep.h"
#include "game/ActorCode.h"
#include "game/SpinSwitchConfig.h"
#include "game/SpinSwitch.h"
#include "game/Actor.h"
#include "game/SpinSwitchExtraData.h"
#include "game/MotionNodeState.h"
#include "game/MotionNodeOps.h"
#include "game/ActorMovement.h"
#include "game/GameState.h"
#include "game/SfxEmitters.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/PsVec.h"
#include "game/Scene.h"
#include "game/KeroVM.h"
#include "game/CarryExtraData.h"
#include "game/RenderPipeline.h"
#include "game/CameraMatrices.h"
#include "game/ResetLevelExitGlobals.h"
#include "game/RotatePoint.h"
#include "game/TransformPoints.h"
#include "game/Vec3Math.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/AllocMotionActor.h"

SpinSwitchConfig g_spinSwitchConfig;

/**
 * @note Address: 0x8004F478
 * @note Size: 0x200
 * @note Match: 100%
 *
 * `unused` is a dead parameter, never read. `parent`/`partner` are raw `g_actorTable[]`-
 * table actor handles; `unk88` is a float. Wires up a linked pair of actors
 * `parent`/`partner` and spawns 2 child "marker" actors off them, all via the same
 * `actor+0x74` extra-data idiom used throughout this cluster:
 *  - Dispatches InitCtxSubtypeAndAllocExtraData(b, ACTOR_CODE_SPIN_SWITCH) and InitCtxSubtypeAndAllocExtraData(c, ACTOR_CODE_SPIN_SWITCH_BASE).
 *  - `extraData = b`'s own +0x74 extra-data pointer. Clears its +0x20
 *    byte and +0x22 halfword, copies a 3x3-matrix-shaped block of 9
 *    floats from `parent`+0x44..+0x64 into `extraData`+0x30..+0x50, plus one
 *    more float from `parent`+0x3c into `extraData`+0x2c, and stores `partner` and
 *    `unk88` into `extraData`+0x84/+0x88.
 *  - Links `partner`'s own field 0 to `parent` (`*(s32*)c = b`), and installs the
 *    per-actor "bind texture from nested extra-data field 0x32" pointer
 *    (BindTextureFromNestedActorExtraDataField0x32) into each
 *    actor's own +0x78 callback slot - the `_2` (double-indirection)
 *    variant on `parent`, the plain `_1` variant on `partner` - then ORs 0x20 into
 *    each actor's own +0x10 flag word.
 *  - Allocates 2 new motion node via AllocMotionActor (one parented
 *    to `parent`, one to `partner`), runs each through AddTextureKeyframe, and configures
 *    each via 2 (for the `parent`-child) or 3 (for the `partner`-child)
 *    AppendTextureKeyframe(actor, kind, scale, 0) calls whose `kind`/`scale` args
 *    come from g_spinSwitchConfig (each actor's shapeIndex, with the shared
 *    scale - unscaled for the first of each pair, times 2.0/3.0 for
 *    the rest). The 2 new actor
 *    pointers are stored into `extraData`+0x90/+0x94, then each is
 *    re-read straight back out of those same fields and passed to
 *    SetTextureKeyframeFlags(actor, 1).
 *  - Returns `parent` (unused by both real callers).
 */
Actor *LinkActorPair(Actor *unused, Actor *parent, Actor *partner, f32 unk88) {
    SpinSwitchExtraData *extraData;
    Actor *newActor1;

    InitCtxSubtypeAndAllocExtraData(parent, ACTOR_CODE_SPIN_SWITCH);
    extraData = parent->extraData;
    InitCtxSubtypeAndAllocExtraData(partner, ACTOR_CODE_SPIN_SWITCH_BASE);

    partner->parent = parent;

    extraData->state = 0;
    extraData->flags = 0;

    extraData->basis[0].x = parent->rot[0].x;
    extraData->basis[0].y = parent->rot[0].y;
    extraData->basis[0].z = parent->rot[0].z;
    extraData->basis[1].x = parent->rot[1].x;
    extraData->basis[1].y = parent->rot[1].y;
    extraData->basis[1].z = parent->rot[1].z;
    extraData->basis[2].x = parent->rot[2].x;
    extraData->basis[2].y = parent->rot[2].y;
    extraData->basis[2].z = parent->rot[2].z;
    extraData->unk2C = parent->pos.y;

    extraData->partner = partner;
    extraData->unk88 = unk88;

    parent->callback = BindSpinSwitchKeyframeTextureViaLink;
    partner->callback = BindSpinSwitchKeyframeTexture;

    parent->flags |= 0x20;
    partner->flags |= 0x20;

    newActor1 = AllocMotionActor(parent, 0x11, 0);
    AddTextureKeyframe(newActor1);
    AppendTextureKeyframe(newActor1, g_spinSwitchConfig.actors[0]->shapeIndex, g_spinSwitchConfig.scale, 0);
    AppendTextureKeyframe(newActor1, g_spinSwitchConfig.actors[1]->shapeIndex,
                2.0f * g_spinSwitchConfig.scale, 0);
    extraData->markerB = newActor1;

    partner = AllocMotionActor(partner, 0x11, 0);
    AddTextureKeyframe(partner);
    AppendTextureKeyframe(partner, g_spinSwitchConfig.actors[2]->shapeIndex, g_spinSwitchConfig.scale, 0);
    AppendTextureKeyframe(partner, g_spinSwitchConfig.actors[3]->shapeIndex,
                2.0f * g_spinSwitchConfig.scale, 0);
    AppendTextureKeyframe(partner, g_spinSwitchConfig.actors[4]->shapeIndex,
                3.0f * g_spinSwitchConfig.scale, 0);
    extraData->markerC = partner;

    SetTextureKeyframeFlags(extraData->markerB, 1);
    SetTextureKeyframeFlags(extraData->markerC, 1);

    return parent;
}

/**
 * @note Address: 0x8004F024
 * @note Size: 0x454
 * @note Match: 100%
 *
 * Per-frame update of a code 0x11 actor, the main half of the pair
 * LinkActorPair makes (the code 0x16 partner is what a mover hits to start
 * it; what the pair is in the game is not identified yet). `state` runs
 * 0 idle, 1 the actor turns about Y by its swing angle while sinking and
 * carries the player that hit it round with it, 2 a short pause, 3 it rises
 * back while the player is launched along its own facing (a walker launch)
 * and 4 it turns back to its starting basis. The durations come from
 * g_spinSwitchConfig and the actor's event is started at the end of each phase.
 */
void TickSpinSwitch(Scene *scene, Actor *actor) {
    Mtx44 turnOut;
    Mtx44 turnHome;
    Vec point;
    SpinSwitchExtraData *extra = (SpinSwitchExtraData *) actor->extraData;
    MotionNodeState *markerExtra = extra->partner->child->extraData;

    if (markerExtra->u.keys.index == 0) {
        markerExtra->u.keys.timer = markerExtra->u.keys.thresholds[0];
    }
    switch (extra->state) {
    case 1: {
        Actor *hitter = extra->hitter;
        f32 t;
        f32 ease;

        extra->timer += scene->frameDt;
        t = extra->timer / g_spinSwitchConfig.unk10;
        if (t >= 1.0f) {
            if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                StartKeroEvent(g_scene->vm, actor->eventIndex, actor, 2);
            }
            extra->timer = 0.0f;
            extra->state = 2;
            return;
        }
        ease = EvaluateEasingCurve(3, extra->timer, g_spinSwitchConfig.unk10);
        actor->pos.y = -(g_spinSwitchConfig.unk00[3] * ease - extra->unk2C);
        hitter->pos.y = -(g_spinSwitchConfig.unk00[3] * ease - extra->unk2C);
        RotYToMtx44(turnOut, extra->swing * ease);
        RotateVectors(turnOut, actor->rot, extra->basis, 3);
        actor->pos.y = -(g_spinSwitchConfig.unk00[3] * ease - extra->unk2C);
        SubVec(&point, &extra->hitPos, &actor->pos);
        RotatePoint(&point, &point, turnOut);
        AddVec(&point, &point, &actor->pos);
        hitter->pos = point;
        RotateVectors(turnOut, hitter->rot, extra->hitBasis, 3);
        hitter->pos.y = -(g_spinSwitchConfig.unk00[3] * ease - extra->unk2C);
        return;
    }
    case 2:
        extra->timer += scene->frameDt;
        if (extra->timer >= 0.3f) {
            extra->timer = 0.0f;
            extra->state = 3;
        }
        break;
    case 0:
        break;
    case 3: {
        Actor *hitter;
        f32 t;
        f32 ease;

        extra->timer += scene->frameDt;
        t = extra->timer / g_spinSwitchConfig.unk14;
        hitter = g_levelData->player;
        if (t > 0.6 && hitter != NULL) {
            MotionSweep *sweep = ((RenderSlotExtraData *) hitter->extraData)->sweep;

            sweep->anchor.x = hitter->rot[2].x;
            sweep->anchor.y = 0.0f;
            sweep->anchor.z = hitter->rot[2].z;
            NormalizeVec3(&sweep->anchor);
            ResetWalkerForLaunch(hitter, 0, extra->unk88, -1.2217306f);
        }
        if (t >= 1.0f) {
            if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                StartKeroEvent(g_scene->vm, actor->eventIndex, actor, 3);
            }
            actor->pos.y = extra->unk2C;
            extra->timer = 0.0f;
            extra->state = 4;
            return;
        }
        ease = 1.0f - EvaluateEasingCurve(2, extra->timer, g_spinSwitchConfig.unk14);
        actor->pos.y = -(g_spinSwitchConfig.unk00[3] * ease - extra->unk2C);
        hitter->pos.y = -(g_spinSwitchConfig.unk00[3] * ease - extra->unk2C);
        return;
    }
    case 4: {
        f32 t;

        extra->timer += scene->frameDt;
        t = extra->timer / g_spinSwitchConfig.unk18;
        if (t >= 1.0f) {
            if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                StartKeroEvent(g_scene->vm, actor->eventIndex, actor, 4);
            }
            SetTextureKeyframeFlags(extra->markerB, 1);
            SetTextureKeyframeFlags(extra->markerC, 1);
            actor->rot[0] = extra->basis[0];
            actor->rot[1] = extra->basis[1];
            actor->rot[2] = extra->basis[2];
            extra->timer = 0.0f;
            extra->state = 0;
            return;
        }
        t = EvaluateEasingCurve(1, extra->timer, g_spinSwitchConfig.unk18);
        RotYToMtx44(turnHome, extra->swing * (1.0f - t));
        RotateVectors(turnHome, actor->rot, extra->basis, 3);
        break;
    }
    }
}

/**
 * @note Address: 0x8004EFE8
 * @note Size: 0x3C
 * @note Match: 100%
 *
 * Sibling of BindSpinSwitchKeyframeTexture above
 * (retail-contiguous, immediately following it): same
 * bind-slot-0-from-a-nested-extraData-+0x32-field shape, but reaching
 * the nested sub-object through one extra level of indirection -
 * `actor`'s own extra-data, then that buffer's own +0x90 pointer, then
 * that object's own extra-data supplies the +0x32 texture cache index.
 * Always returns 1. No decompiled `bl` caller found yet.
 */
BOOL BindSpinSwitchKeyframeTextureViaLink(Actor *actor, void *item) {
    SpinSwitchExtraData *extraData = actor->extraData;
    Actor *sub = extraData->markerB;
    MotionNodeState *subExtraData = sub->extraData;
    SetTexObjByIndex(0, subExtraData->u.keys.out0);
    return 1;
}

/**
 * @note Address: 0x8004EFB0
 * @note Size: 0x38
 * @note Match: 100%
 *
 * The draw hook LinkActorPair gives the Spin Switch base (code 0x16): binds texture
 * slot 0 to the current item texture (u.keys.out0) of the texture keyframe
 * child LinkActorPair hung on it (Actor.child, the AllocMotionActor
 * kind 0x11 actor). Always returns 1.
 */
BOOL BindSpinSwitchKeyframeTexture(Actor *actor, void *item) {
    Actor *sub = actor->child;
    MotionNodeState *extraData = sub->extraData;
    SetTexObjByIndex(0, extraData->u.keys.out0);
    return 1;
}

/**
 * @note Address: 0x8004ED54
 * @note Size: 0x25C
 * @note Match: 100%
 *
 * Hit handler of a subtype 0x11 `target`. Takes the mover in (a kind-14
 * carriable within range on the ground plane, level flags 0x820 clear):
 * puts it in animation 8, makes the level's player its rider, notes which
 * side of the target's first basis row the player stands on (flag 1 or 2
 * and a random swing amount from g_spinSwitchConfig, negated for the second side),
 * runs the target's trigger event, marks it taken (state 1), enables both
 * parts, remembers where the mover was and its basis, and plays a sound.
 * Returns whether it took the mover. `moverPos` is dead.
 */
s32 HitSpinSwitch(Actor *target, Actor *mover, Vec *moverPos) {
    SpinSwitchExtraData *extra = (SpinSwitchExtraData *) target->extraData;
    Vec axis;
    f32 dz;
    f32 dx;
    f32 side;

    if (g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING) {
        return 0;
    }
    if (((CarriedExtraData *) mover->extraData)->kind == 0xE) {
        dx = target->pos.x;
        dx -= mover->pos.x;
        dz = target->pos.z;
        dz -= mover->pos.z;
        dx *= dx;
        dx += dz * dz;
        if (dx < 4.84f) {
            SetMovementPose(mover, 8);
            extra->hitter = g_levelData->player;
            extra->timer = 0.0f;
            axis.x = target->rot[0].x;
            axis.y = target->rot[0].y;
            axis.z = target->rot[0].z;
            side = -DotVec(&axis, &target->pos) + DotVec(&axis, &extra->hitter->pos);
            if (side < 0.0f) {
                extra->flags |= 1;
                extra->swing = g_spinSwitchConfig.unk00[MTRandomSmall() & 3];
            } else {
                extra->flags |= 2;
                extra->swing = -g_spinSwitchConfig.unk00[MTRandomSmall() & 3];
            }
            if (target->flags & ACTOR_FLAG_HAS_EVENT) {
                StartKeroEvent(g_scene->vm, target->eventIndex, target, 1);
            }
            extra->state = 1;
            ((MotionNodeState *) extra->markerB->extraData)->u.keys.flags &= ~1;
            ((MotionNodeState *) extra->markerC->extraData)->u.keys.flags &= ~1;
            extra->hitPos.x = mover->pos.x;
            extra->hitPos.y = mover->pos.y;
            extra->hitPos.z = mover->pos.z;
            if (target->flags & ACTOR_FLAG_HAS_EVENT) {
                StartKeroEvent(g_scene->vm, target->eventIndex, target, 1);
            }
            PlaySfxAtPositionB(0x109, &target->pos, 40.0f);
            extra->hitBasis[0] = mover->rot[0];
            extra->hitBasis[1] = mover->rot[1];
            extra->hitBasis[2] = mover->rot[2];
            return 1;
        }
    }
    return 0;
}

/**
 * @note Address: 0x8004EAE8
 * @note Size: 0x26C
 * @note Match: 100%
 *
 * Hit handler of code 0x16, the partner LinkActorPair makes for a code 0x11
 * actor (its parent). A mover in state 14 within 2.2 units of the pair
 * sets it off: the mover gets movement event 8, the pair remembers the
 * level's player and the mover's position and basis, notes on which side
 * (flag 1 or 2, by the sign of the mover's offset along the pair's own
 * first basis row) it was hit, picks a random swing size from
 * g_spinSwitchConfig.unk00 (negated for the second side), starts the pair's event
 * and switches the two markers' flag 1 off. Returns 1 when it triggered.
 */
s32 HitSpinSwitchBase(Actor *target, Actor *mover, Vec *moverPos) {
    u8 moverState = ((u8 *) mover->extraData)[0x7A];
    SpinSwitchExtraData *extra;
    Actor *owner;

    if (moverState == 0xE) {
        owner = target->parent;
        extra = (SpinSwitchExtraData *) owner->extraData;
        if (g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING) {
            return 0;
        }
        if (moverState == 0xE) {
            f32 dz;
            f32 dx;

            dx = owner->pos.x;
            dx -= mover->pos.x;
            dz = owner->pos.z;
            dz -= mover->pos.z;
            dx *= dx;
            dx += dz * dz;
            if (dx < 4.84f) {
                Vec heading;

                SetMovementPose(mover, 8);
                extra->hitter = g_levelData->player;
                extra->timer = 0.0f;
                heading.x = owner->rot[0].x;
                heading.y = owner->rot[0].y;
                heading.z = owner->rot[0].z;
                if (-DotVec(&heading, &owner->pos) + DotVec(&heading, &extra->hitter->pos) < 0.0f) {
                    extra->flags |= 1;
                    extra->swing = g_spinSwitchConfig.unk00[MTRandomSmall() & 3];
                } else {
                    extra->flags |= 2;
                    extra->swing = -g_spinSwitchConfig.unk00[MTRandomSmall() & 3];
                }
                if (owner->flags & ACTOR_FLAG_HAS_EVENT) {
                    StartKeroEvent(g_scene->vm, owner->eventIndex, owner, 1);
                }
                extra->state = 1;
                ((MotionNodeState *) extra->markerB->extraData)->u.keys.flags &= 0xFFFE;
                ((MotionNodeState *) extra->markerC->extraData)->u.keys.flags &= 0xFFFE;
                extra->hitPos.x = mover->pos.x;
                extra->hitPos.y = mover->pos.y;
                extra->hitPos.z = mover->pos.z;
                if (owner->flags & ACTOR_FLAG_HAS_EVENT) {
                    StartKeroEvent(g_scene->vm, owner->eventIndex, owner, 1);
                }
                PlaySfxAtPositionB(0x109, &owner->pos, 40.0f);
                extra->hitBasis[0] = mover->rot[0];
                extra->hitBasis[1] = mover->rot[1];
                extra->hitBasis[2] = mover->rot[2];
                return 1;
            }
        }
        return 0;
    }
    return 0;
}

/**
 * @note Address: 0x8004EA90
 * @note Size: 0x58
 * @note Match: 100%
 *
 * Initializes g_spinSwitchConfig: unk00[0..2] = pi/2, then 1.2/1.0/0.2/1.5 in
 * unk00[3]/unk10/unk14/unk18, the five actor handles, and `scale`/`unk30` as
 * scale/unk30. Called by OpInitSpinSwitchConfig with five
 * g_actorTable entries.
 */
void InitSpinSwitchConfig(Actor *actor0, Actor *actor1, f32 scale, Actor *actor2, Actor *actor3, Actor *actor4, f32 unk30) {
    g_spinSwitchConfig.unk00[3] = 1.2f;
    g_spinSwitchConfig.unk10 = 1.0f;
    g_spinSwitchConfig.unk14 = 0.2f;
    g_spinSwitchConfig.unk18 = 1.5f;
    g_spinSwitchConfig.unk00[2] = g_spinSwitchConfig.unk00[1] = g_spinSwitchConfig.unk00[0] = 1.5707964f;
    g_spinSwitchConfig.actors[0] = actor0;
    g_spinSwitchConfig.actors[1] = actor1;
    g_spinSwitchConfig.actors[2] = actor2;
    g_spinSwitchConfig.actors[3] = actor3;
    g_spinSwitchConfig.actors[4] = actor4;
    g_spinSwitchConfig.scale = scale;
    g_spinSwitchConfig.unk30 = unk30;
}
