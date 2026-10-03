#include <dolphin/types.h>
#include "game/RenderSlotExtraData.h"
#include "game/MotionSweep.h"
#include "game/ActorCode.h"
#include "game/InitActorCode11Config.h"
#include "game/Actor.h"
#include "game/ActorCode11ExtraData.h"
#include "game/FireActorMovementEvent.h"
#include "game/GameState.h"
#include "game/HitActorCode16.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/MTRandom.h"
#include "game/PsVec.h"
#include "game/Scene.h"
#include "game/StartActorEvent.h"
#include "game/ActorType17ExtraData.h"
#include "game/CarryExtraData.h"
#include "game/HitActorCode11.h"
#include "game/DrawEngineFlush.h"
#include "game/BindTextureFromNestedActorExtraDataField0x32_1.h"
#include "game/BindTextureFromNestedActorExtraDataField0x32_2.h"
#include <dolphin/mtx.h>
#include "game/BuildRotationMatrices.h"
#include "game/EvaluateEasingCurve.h"
#include "game/ResetWalkerForLaunch.h"
#include "game/RotatePoint.h"
#include "game/RotateVectors.h"
#include "game/TickActorCode11.h"
#include "game/Vec3NormalizeH.h"
#include "game/SetTextureKeyframeFlags.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/AppendTextureKeyframe.h"
#include "game/LinkActorPair.h"
#include "game/AllocActorWithBytes.h"
#include "game/AddTextureKeyframe.h"






















/**
 * @note Address: 0x8004EA90
 * @note Size: 0x58
 * @note Match: 100.00% (fuzzy)
 *
 * Initializes g_actorCode11Config: unk00[0..2] = pi/2, then 1.2/1.0/0.2/1.5 in
 * unk00[3]/unk10/unk14/unk18, the five actor handles, and `f`/`g` as
 * scale/unk30. Called by OpForwardFiveLookupsTwoFloats1 with five
 * g_actorTable entries.
 */
void InitActorCode11Config(Actor *a, Actor *b, f32 f, Actor *c, Actor *d, Actor *e, f32 g) {
    g_actorCode11Config.unk00[3] = 1.2f;
    g_actorCode11Config.unk10 = 1.0f;
    g_actorCode11Config.unk14 = 0.2f;
    g_actorCode11Config.unk18 = 1.5f;
    g_actorCode11Config.unk00[2] = g_actorCode11Config.unk00[1] = g_actorCode11Config.unk00[0] = 1.5707964f;
    g_actorCode11Config.actors[0] = a;
    g_actorCode11Config.actors[1] = b;
    g_actorCode11Config.actors[2] = c;
    g_actorCode11Config.actors[3] = d;
    g_actorCode11Config.actors[4] = e;
    g_actorCode11Config.scale = f;
    g_actorCode11Config.unk30 = g;
}

/**
 * @note Address: 0x8004EAE8
 * @note Size: 0x26C
 *
 * Hit handler of code 0x16, the partner LinkActorPair makes for a code 0x11
 * actor (its parent). A mover in state 14 within 2.2 units of the pair
 * sets it off: the mover gets movement event 8, the pair remembers the
 * level's player and the mover's position and basis, notes on which side
 * (flag 1 or 2, by the sign of the mover's offset along the pair's own
 * first basis row) it was hit, picks a random swing size from
 * g_actorCode11Config.unk00 (negated for the second side), starts the pair's event
 * and switches the two markers' flag 1 off. Returns 1 when it triggered.
 */
s32 HitActorCode16(Actor *target, Actor *mover, Vec *moverPos) {
    u8 moverState = ((u8 *) mover->extraData)[0x7A];
    ActorCode11ExtraData *extra;
    Actor *owner;

    if (moverState == 0xE) {
        owner = target->parent;
        extra = (ActorCode11ExtraData *) owner->extraData;
        if (g_levelData->flags & 0x820) {
            return 0;
        }
        if (moverState == 0xE) {
            f32 dx = owner->pos.x - mover->pos.x;
            f32 dz = owner->pos.z - mover->pos.z;
            f32 distSq = dz * dz + dx * dx;

            if (distSq < 4.84f) {
                Vec heading;

                FireActorMovementEvent(mover, 8);
                extra->hitter = g_levelData->player;
                extra->timer = 0.0f;
                heading.x = owner->rot[0].x;
                heading.y = owner->rot[0].y;
                heading.z = owner->rot[0].z;
                if (-DotVec(&heading, &owner->pos) + DotVec(&heading, &extra->hitter->pos) < 0.0f) {
                    extra->flags |= 1;
                    extra->unk28 = g_actorCode11Config.unk00[MTRandomSmall() & 3];
                } else {
                    extra->flags |= 2;
                    extra->unk28 = -g_actorCode11Config.unk00[MTRandomSmall() & 3];
                }
                if (owner->flags & ACTOR_FLAG_HAS_EVENT) {
                    StartActorEvent(g_scene->eventRecords, owner->eventIndex, owner, 1);
                }
                extra->state = 1;
                *(u16 *) ((u8 *) extra->markerB->extraData + 0x2E) &= 0xFFFE;
                *(u16 *) ((u8 *) extra->markerC->extraData + 0x2E) &= 0xFFFE;
                extra->hitPos.x = mover->pos.x;
                extra->hitPos.y = mover->pos.y;
                extra->hitPos.z = mover->pos.z;
                if (owner->flags & ACTOR_FLAG_HAS_EVENT) {
                    StartActorEvent(g_scene->eventRecords, owner->eventIndex, owner, 1);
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
 * @note Address: 0x8004ED54
 * @note Size: 0x25C
 * @note Match: 99.8% (fuzzy)
 *
 * Hit handler of a subtype 0x11 `target`. Takes the mover in (a kind-14
 * carriable within range on the ground plane, level flags 0x820 clear):
 * puts it in animation 8, makes the level's player its rider, notes which
 * side of the target's first basis row the player stands on (flag 1 or 2
 * and a random swing amount from g_actorCode11Config, negated for the second side),
 * runs the target's trigger event, marks it taken (state 1), enables both
 * parts, remembers where the mover was and its basis, and plays a sound.
 * Returns whether it took the mover. `moverPos` is dead.
 *
 * NonMatching: register numbering only (f1/f3 in the range test, as in
 * HitActorCode37).
 */
s32 HitActorCode11(Actor *target, Actor *mover, Vec *moverPos) {
    ActorType17ExtraData *extra = (ActorType17ExtraData *) target->extraData;
    Vec axis;
    f32 dx;
    f32 dz;
    f32 side;

    if (g_levelData->flags & 0x820) {
        return 0;
    }
    if (((CarriedExtraData *) mover->extraData)->kind == 0xE) {
        dx = target->pos.x - mover->pos.x;
        dz = target->pos.z - mover->pos.z;
        if (dz * dz + dx * dx < 4.84f) {
            FireActorMovementEvent(mover, 8);
            extra->rider = g_levelData->player;
            extra->unk24 = 0.0f;
            axis.x = target->rot[0].x;
            axis.y = target->rot[0].y;
            axis.z = target->rot[0].z;
            side = -DotVec(&axis, &target->pos) + DotVec(&axis, &extra->rider->pos);
            if (side < 0.0f) {
                extra->sideFlags |= 1;
                extra->swing = g_actorCode11Config.unk00[MTRandomSmall() & 3];
            } else {
                extra->sideFlags |= 2;
                extra->swing = -g_actorCode11Config.unk00[MTRandomSmall() & 3];
            }
            if (target->flags & ACTOR_FLAG_HAS_EVENT) {
                StartActorEvent(g_scene->eventRecords, target->unk18, target, 1);
            }
            extra->state = 1;
            *(u16 *) ((u8 *) extra->partA->extraData + 0x2E) &= ~1;
            *(u16 *) ((u8 *) extra->partB->extraData + 0x2E) &= ~1;
            extra->riderStart.x = mover->pos.x;
            extra->riderStart.y = mover->pos.y;
            extra->riderStart.z = mover->pos.z;
            if (target->flags & ACTOR_FLAG_HAS_EVENT) {
                StartActorEvent(g_scene->eventRecords, target->unk18, target, 1);
            }
            PlaySfxAtPositionB(0x109, &target->pos, 40.0f);
            extra->riderRot[0] = mover->rot[0];
            extra->riderRot[1] = mover->rot[1];
            extra->riderRot[2] = mover->rot[2];
            return 1;
        }
    }
    return 0;
}

/**
 * @note Address: 0x8004EFB0
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Binds texture cache slot 0 (via SetTexObjByIndex, the same texture-cache
 * bind helper game/SetActorTexturedBlendState.c calls on its own
 * texture-id field) from a nested actor's extra-data +0x32 s16 field:
 * `actor+8` is dereferenced to get a sub-object, whose own extra-data
 * (*(void**)(sub+0x74)) +0x32 supplies the texture cache index. Always
 * returns 1. NOTE: `actor` here dereferences +8 AS A POINTER, which
 * conflicts with game/Actor.h's own `unk08` (a confirmed real s32
 * SCALAR elsewhere, forwarded to an ActorEventRecord's own `result`) -
 * `actor` is likely NOT a genuine base `Actor*` here (or the unk08
 * finding needs re-examination); kept as raw offset casts, not
 * converted to `Actor*`, pending that investigation.
 */
BOOL BindTextureFromNestedActorExtraDataField0x32_1(Actor *actor, void *item) {
    void *sub = *(void **) ((u8 *) actor + 8);
    void *extraData = *(void **) ((u8 *) sub + 0x74);
    SetTexObjByIndex(0, *(s16 *) ((u8 *) extraData + 0x32));
    return 1;
}

/**
 * @note Address: 0x8004EFE8
 * @note Size: 0x3C
 * @note Match: 100% (fuzzy)
 *
 * Sibling of BindTextureFromNestedActorExtraDataField0x32_1 above
 * (retail-contiguous, immediately following it): same
 * bind-slot-0-from-a-nested-extraData-+0x32-field shape, but reaching
 * the nested sub-object through one extra level of indirection -
 * `actor`'s own extra-data, then that buffer's own +0x90 pointer, then
 * that object's own extra-data supplies the +0x32 texture cache index.
 * Always returns 1. No decompiled `bl` caller found yet.
 */
BOOL BindTextureFromNestedActorExtraDataField0x32_2(Actor *actor, void *item) {
    void *extraData = ((Actor *) actor)->extraData;
    void *sub = *(void **) ((u8 *) extraData + 0x90);
    void *subExtraData = *(void **) ((u8 *) sub + 0x74);
    SetTexObjByIndex(0, *(s16 *) ((u8 *) subExtraData + 0x32));
    return 1;
}

/**
 * @note Address: 0x8004F024
 * @note Size: 0x454
 *
 * Per-frame update of a code 0x11 actor, the main half of the pair
 * LinkActorPair makes (the code 0x16 partner is what a mover hits to start
 * it; what the pair is in the game is not identified yet). `state` runs
 * 0 idle, 1 the actor turns about Y by its swing angle while sinking and
 * carries the player that hit it round with it, 2 a short pause, 3 it rises
 * back while the player is launched along its own facing (a walker launch)
 * and 4 it turns back to its starting basis. The durations come from
 * g_actorCode11Config and the actor's event is started at the end of each phase.
 */
void TickActorCode11(Scene *scene, Actor *actor) {
    Mtx44 turnOut;
    Mtx44 turnHome;
    Vec point;
    ActorCode11ExtraData *extra = (ActorCode11ExtraData *) actor->extraData;
    u8 *markerExtra = (u8 *) extra->partner->child->extraData;

    if (*(s16 *) (markerExtra + 0x36) == 0) {
        *(f32 *) (markerExtra + 0x10) = *(f32 *) (markerExtra + 0x14);
    }
    switch (extra->state) {
    case 1: {
        Actor *hitter = extra->hitter;
        f32 t;
        f32 ease;

        extra->timer = extra->timer + scene->frameDt;
        t = extra->timer / g_actorCode11Config.unk10;
        if (t >= 1.0f) {
            if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                StartActorEvent(g_scene->eventRecords, actor->eventIndex, actor, 2);
            }
            extra->timer = 0.0f;
            extra->state = 2;
            return;
        }
        ease = EvaluateEasingCurve(3, extra->timer, g_actorCode11Config.unk10);
        actor->pos.y = -(g_actorCode11Config.unk00[3] * ease - extra->unk2C);
        hitter->pos.y = -(g_actorCode11Config.unk00[3] * ease - extra->unk2C);
        RotYToMtx44(turnOut, extra->unk28 * ease);
        RotateVectors(turnOut, actor->rot, extra->basis, 3);
        actor->pos.y = -(g_actorCode11Config.unk00[3] * ease - extra->unk2C);
        SubVec(&point, &extra->hitPos, &actor->pos);
        RotatePoint(&point, &point, turnOut);
        AddVec(&point, &point, &actor->pos);
        hitter->pos = point;
        RotateVectors(turnOut, hitter->rot, extra->hitBasis, 3);
        hitter->pos.y = -(g_actorCode11Config.unk00[3] * ease - extra->unk2C);
        return;
    }
    case 2:
        extra->timer = extra->timer + scene->frameDt;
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

        extra->timer = extra->timer + scene->frameDt;
        t = extra->timer / g_actorCode11Config.unk14;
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
                StartActorEvent(g_scene->eventRecords, actor->eventIndex, actor, 3);
            }
            actor->pos.y = extra->unk2C;
            extra->timer = 0.0f;
            extra->state = 4;
            return;
        }
        ease = 1.0f - EvaluateEasingCurve(2, extra->timer, g_actorCode11Config.unk14);
        actor->pos.y = -(g_actorCode11Config.unk00[3] * ease - extra->unk2C);
        hitter->pos.y = -(g_actorCode11Config.unk00[3] * ease - extra->unk2C);
        return;
    }
    case 4: {
        f32 t;

        extra->timer = extra->timer + scene->frameDt;
        t = extra->timer / g_actorCode11Config.unk18;
        if (t >= 1.0f) {
            if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                StartActorEvent(g_scene->eventRecords, actor->eventIndex, actor, 4);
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
        t = EvaluateEasingCurve(1, extra->timer, g_actorCode11Config.unk18);
        RotYToMtx44(turnHome, extra->unk28 * (1.0f - t));
        RotateVectors(turnHome, actor->rot, extra->basis, 3);
        break;
    }
    }
}

/**
 * @note Address: 0x8004F478
 * @note Size: 0x200
 * @note Match: 100.00% (fuzzy)
 *
 * `a` is a dead parameter, never read. `b`/`c` are raw `g_actorTable[]`-
 * table actor handles; `d` is a float. Wires up a linked pair of actors
 * `b`/`c` and spawns 2 child "marker" actors off them, all via the same
 * `actor+0x74` extra-data idiom used throughout this cluster:
 *  - Dispatches InitCtxSubtypeAndAllocExtraData(b, ACTOR_CODE_11) and InitCtxSubtypeAndAllocExtraData(c, ACTOR_CODE_16).
 *  - `extraData = b`'s own +0x74 extra-data pointer. Clears its +0x20
 *    byte and +0x22 halfword, copies a 3x3-matrix-shaped block of 9
 *    floats from `b`+0x44..+0x64 into `extraData`+0x30..+0x50, plus one
 *    more float from `b`+0x3c into `extraData`+0x2c, and stores `c` and
 *    `d` into `extraData`+0x84/+0x88.
 *  - Links `c`'s own field 0 to `b` (`*(s32*)c = b`), and installs the
 *    per-actor "bind texture from nested extra-data field 0x32" pointer
 *    (game/BindTextureFromNestedActorExtraDataField0x32.c) into each
 *    actor's own +0x78 callback slot - the `_2` (double-indirection)
 *    variant on `b`, the plain `_1` variant on `c` - then ORs 0x20 into
 *    each actor's own +0x10 flag word.
 *  - Allocates 2 new type-8 actors via AllocActorWithBytes (one parented
 *    to `b`, one to `c`), runs each through AddTextureKeyframe, and configures
 *    each via 2 (for the `b`-child) or 3 (for the `c`-child)
 *    AppendTextureKeyframe(actor, kind, scale, 0) calls whose `kind`/`scale` args
 *    come from g_actorCode11Config (each actor's param2, with the shared
 *    scale - unscaled for the first of each pair, times 2.0/3.0 for
 *    the rest). The 2 new actor
 *    pointers are stored into `extraData`+0x90/+0x94, then each is
 *    re-read straight back out of those same fields and passed to
 *    SetTextureKeyframeFlags(actor, 1).
 *  - Returns `b` (unused by both real callers).
 */
Actor *LinkActorPair(Actor *a, Actor *b, Actor *c, f32 d) {
    u8 *extraData;
    Actor *newActor1;

    InitCtxSubtypeAndAllocExtraData(b, ACTOR_CODE_11);
    extraData = (u8 *) b->extraData;
    InitCtxSubtypeAndAllocExtraData(c, ACTOR_CODE_16);

    c->parent = b;

    *(u8 *) (extraData + 0x20) = 0;
    *(u16 *) (extraData + 0x22) = 0;

    *(f32 *) (extraData + 0x30) = b->rot[0].x;
    *(f32 *) (extraData + 0x34) = b->rot[0].y;
    *(f32 *) (extraData + 0x38) = b->rot[0].z;
    *(f32 *) (extraData + 0x3c) = b->rot[1].x;
    *(f32 *) (extraData + 0x40) = b->rot[1].y;
    *(f32 *) (extraData + 0x44) = b->rot[1].z;
    *(f32 *) (extraData + 0x48) = b->rot[2].x;
    *(f32 *) (extraData + 0x4c) = b->rot[2].y;
    *(f32 *) (extraData + 0x50) = b->rot[2].z;
    *(f32 *) (extraData + 0x2c) = b->pos.y;

    *(Actor **) (extraData + 0x84) = c;
    *(f32 *) (extraData + 0x88) = d;

    b->callback = BindTextureFromNestedActorExtraDataField0x32_2;
    c->callback = BindTextureFromNestedActorExtraDataField0x32_1;

    b->flags |= 0x20;
    c->flags |= 0x20;

    newActor1 = AllocActorWithBytes(b, 0x11, 0);
    AddTextureKeyframe(newActor1);
    AppendTextureKeyframe(newActor1, g_actorCode11Config.actors[0]->param2, g_actorCode11Config.scale, 0);
    AppendTextureKeyframe(newActor1, g_actorCode11Config.actors[1]->param2,
                2.0f * g_actorCode11Config.scale, 0);
    *(Actor **) (extraData + 0x90) = newActor1;

    c = AllocActorWithBytes(c, 0x11, 0);
    AddTextureKeyframe(c);
    AppendTextureKeyframe(c, g_actorCode11Config.actors[2]->param2, g_actorCode11Config.scale, 0);
    AppendTextureKeyframe(c, g_actorCode11Config.actors[3]->param2,
                2.0f * g_actorCode11Config.scale, 0);
    AppendTextureKeyframe(c, g_actorCode11Config.actors[4]->param2,
                3.0f * g_actorCode11Config.scale, 0);
    *(Actor **) (extraData + 0x94) = c;

    SetTextureKeyframeFlags(*(Actor **) (extraData + 0x90), 1);
    SetTextureKeyframeFlags(*(Actor **) (extraData + 0x94), 1);

    return b;
}
