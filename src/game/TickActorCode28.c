#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/ActorCode28ExtraData.h"
#include "game/Actor.h"
#include "game/ActorTick.h"
#include "game/AlignedMtx44.h"
#include "game/BuildRotationMatrices.h"
#include "game/ComputeNormalizedDelta.h"
#include "game/EvaluateEasingCurve.h"
#include "game/GameState.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/JitteredWaves.h"
#include "game/MtxRowConcat.h"
#include "game/MTRandom.h"
#include "game/PoolNodeList.h"
#include "game/PoseActorCode28Swing.h"
#include "game/PsVec.h"
#include "game/RenderSlotAnim.h"
#include "game/RenderSlotExtraData.h"
#include "game/ResetWalkerForLaunch.h"
#include "game/RotatePoint.h"
#include "game/RotateVectors.h"
#include "game/Scene.h"
#include "game/SetActorStateAndForward.h"
#include "game/SharedConstants.h"
#include "game/SpawnSfxEmitterActor.h"
#include "game/StartActorEvent.h"
#include "game/TickActorCode28.h"
#include "game/UnitAxes.h"

extern f32 noise2(f32 x, f32 y);

/* Starts event `index` of the actor's script, if it has one. */
static inline void FireActorCode28Event(Actor *actor, s32 index) {
    if (actor->flags & 0x800000) {
        StartActorEvent((s32) g_scene->eventRecords, actor->eventIndex, actor, index);
    }
}

/**
 * @note Address: 0x80078E10
 * @note Size: 0x6E0
 *
 * Tick callback of a code 0x28 actor. In state 0 it waits until the player
 * is walking within two units of `home`, then takes hold of it (event 0) and
 * starts the creature's animation 1. When that has played (event 1) the
 * state steps on through 1-11 as animations end or `timer` runs out: it
 * pulls the held player to `target` (4), launches it at a random angle by
 * ResetWalkerForLaunch (6), and goes back to waiting (10, 11). States 7-9
 * leave the swing as it is. Every frame PoseActorCode28Swing poses the two
 * swing nodes, and the creature's animation advances.
 *
 * NonMatching: the distance test's float registers (retail loads `home.x`
 * straight into f3) and the int-to-float bias constant, which waits on a unit
 * owning that .sdata2 range.
 */
void TickActorCode28(ActorTick *tick, Actor *actor) {
    RenderSlotExtraData *creature;
    Actor *player;
    ActorCode28ExtraData *extra = actor->extraData;

    switch (extra->state) {
    case 0: {
        player = g_levelData->player;
        creature = extra->creature->extraData;

        if (!(g_levelData->flags & 0x820) && extra->flags == 0) {
            if (player != NULL) {
                RenderSlotExtraData *playerExtra = player->extraData;

                if (playerExtra->pose == 6 && !(playerExtra->flags & 0x80)) {
                    f32 dz = extra->home.z - player->pos.z;
                    f32 dx = extra->home.x - player->pos.x;

                    if (dz * dz + dx * dx < lbl_8029E308) {
                        FireActorCode28Event(actor, 0);
                        SetActorStateAndForward(player, -1, 1);
                        extra->held = player;
                        creature->pendingAnim = 1;
                    }
                }
            }
            if (extra->held != NULL && creature->animIndex == 1) {
                FireActorCode28Event(actor, 1);
                creature->flags |= RENDER_SLOT_ANIM_HOLD;
                extra->target = player->pos;
                extra->timer = lbl_8029E2E8;
                extra->state = 1;
            }
        }
        break;
    }
    case 1: {
        creature = extra->creature->extraData;

        if (creature->flags & RENDER_SLOT_ANIM_DONE) {
            creature->pendingAnim = 2;
            creature->flags &= ~RENDER_SLOT_ANIM_HOLD;
            extra->timer = lbl_8029E2E8;
            extra->state = 2;
        }
        break;
    }
    case 2:
        extra->timer = extra->timer + tick->dt;
        if (extra->timer >= lbl_8029E30C) {
            Actor *markerActor;

            extra->timer = lbl_8029E2E8;
            extra->state = 3;
            markerActor = extra->marker;
            if (markerActor != NULL) {
                u8 *marker;

                markerActor->flags &= ~(0x20000000 | 0x40);
                marker = markerActor->extraData;
                *(u8 *) (marker + 0x24) = 0;
                *(f32 *) (marker + 0x38) = lbl_8029E2E8;
            }
        }
        break;
    case 3: {
        Actor *held = extra->held;

        extra->timer = extra->timer + tick->dt;
        if (extra->timer >= lbl_8029E30C) {
            Mtx44 mtx;

            extra->timer = lbl_8029E2E8;
            extra->state = 4;
            extra->sfx = SpawnSfxEmitterActor(0xCC, extra->partA, lbl_8029E310);
            SwitchAnimChannel(held, 0x10);
            AxisAngleToMtx44(mtx, &held->rot[0], lbl_8029E314);
            RotateVectors(mtx, &held->rot[0], &held->rot[0], 3);
        }
        break;
    }
    case 4:
        extra->timer = extra->timer + tick->dt;
        if (extra->timer >= lbl_8029E318) {
            Actor *markerActor;

            FireActorCode28Event(actor, 2);
            if (extra->sfx != NULL) {
                ReleasePoolNode(g_scene->actorPool, extra->sfx);
            }
            extra->timer = lbl_8029E2E8;
            extra->state = 5;
            PlaySfxAtPositionB(0xCD, &extra->partA->pos, lbl_8029E31C);
            markerActor = extra->marker;
            if (markerActor != NULL) {
                u8 *marker = markerActor->extraData;

                *(f32 *) (marker + 0x38) = lbl_8029E2E8;
                *(u8 *) (marker + 0x24) = 2;
            }
        } else {
            f32 ease = EvaluateEasingCurve(0, extra->timer, lbl_8029E318);
            Vec dir;
            f32 dist = ComputeNormalizedDelta(&dir, &extra->target, &extra->pos);

            ScaleAddVec(&extra->held->pos, &dir, dist * ease, &extra->target);
        }
        break;
    case 5:
        extra->timer = extra->timer + tick->dt;
        if (extra->timer >= lbl_8029E2D8) {
            ((RenderSlotExtraData *) extra->creature->extraData)->pendingAnim = 3;
            extra->timer = lbl_8029E2E8;
            extra->state = 6;
        }
        break;
    case 6: {
        creature = extra->creature->extraData;

        if (creature->animIndex == 3) {
            creature->flags |= RENDER_SLOT_ANIM_HOLD;
            if (creature->flags & RENDER_SLOT_ANIM_DONE) {
                Actor *held = extra->held;
                u8 *walker = held->extraData;
                s32 walkerMtx = *(s32 *) (walker + 0x110);

                extra->partA->flags &= ~4;
                extra->partB->flags &= ~4;
                if (extra->launchAngle < 0) {
                    extra->launchAngle = MTRandomSmall() % 360;
                }
                {
                    Mtx44 rot;

                    RotYToMtx44(rot, lbl_8029E320 * (f32) extra->launchAngle / lbl_8029E324);
                    RotatePoint((void *) (walkerMtx + 0x24), &g_unitAxes[2], rot);
                }
                ResetWalkerForLaunch(held, 0, extra->launchSpeed, lbl_8029E328);
                extra->held = NULL;
                extra->timer = lbl_8029E2E8;
                extra->state = 10;
                FireActorCode28Event(actor, 3);
                FireActorCode28Event(actor, 4);
            }
        }
        break;
    }
    case 7: {
        creature = extra->creature->extraData;

        if (creature->animIndex == 4) {
            creature->flags |= RENDER_SLOT_ANIM_HOLD;
            extra->state = 8;
        }
        break;
    }
    case 8: {
        creature = extra->creature->extraData;

        if (creature->flags & RENDER_SLOT_ANIM_DONE) {
            extra->timer = lbl_8029E2E8;
            creature->flags &= ~RENDER_SLOT_ANIM_HOLD;
            creature->pendingAnim = 5;
            extra->state = 9;
            FireActorCode28Event(actor, 7);
        }
        break;
    }
    case 9:
        if (extra->held != NULL && (extra->flags & 2)) {
            f32 speed = extra->launchSpeed;

            extra->partA->flags &= ~4;
            extra->partB->flags &= ~4;
            ResetWalkerForLaunch(extra->held, 0, speed, lbl_8029E328);
            extra->held = NULL;
        }
        break;
    case 10:
        if (g_levelData->player == NULL) {
            extra->partA->flags |= 4;
            extra->partB->flags |= 4;
            extra->state = 11;
        }
        break;
    case 11: {
        creature = extra->creature->extraData;

        extra->timer = lbl_8029E2E8;
        extra->flags = 0;
        extra->state = 0;
        creature->flags &= ~RENDER_SLOT_ANIM_HOLD;
        SwitchAnimChannel(extra->creature, 0);
        break;
    }
    }

    if (extra->state != 7 && extra->state != 8 && extra->state != 9) {
        PoseActorCode28Swing(actor, extra, &extra->pos, tick);
    }
    AdvanceAnimTimerAndEvaluate(extra->creature, tick->dt);
}

/**
 * @note Address: 0x800794F0
 * @note Size: 0x3CC
 *
 * Poses code 0x28's two swing nodes about `pos`. Most states shake the first
 * node by noise and tilt it from the same noise; state 5 swings it by a
 * jittered triangle wave and keeps the tilt it ends on in `tiltX` and
 * `tiltZ`; states 3, 4, 6 and 10 reuse that tilt. The second node follows
 * the first, with the tilt turned about the vertical by `spin`, which
 * advances 1.05 radians a second and wraps at a full turn. `actor` is not
 * read; the caller passes it so `extra` lands in r4.
 *
 * NonMatching: the int-to-float bias constant (see TickActorCode28).
 */
void PoseActorCode28Swing(Actor *actor, ActorCode28ExtraData *extra, Vec *pos, ActorTick *tick) {
    AlignedMtx44 tiltX;
    AlignedMtx44 tiltZ;
    AlignedMtx44 turn;

    switch (extra->state) {
    case 0:
    default: {
        f32 nx = noise2(extra->pos.x, tick->time);
        f32 ny = noise2(extra->pos.y, tick->time);
        f32 nz = noise2(extra->pos.z, tick->time);

        extra->partA->pos.x = lbl_8029E2D8 * nx + pos->x;
        extra->partA->pos.y = pos->y + ny;
        extra->partA->pos.z = lbl_8029E2D8 * nz + pos->z;
        extra->partB->pos.x = extra->partA->pos.x;
        extra->partB->pos.y = extra->partA->pos.y;
        extra->partB->pos.z = extra->partA->pos.z;
        RotXToMtx44(tiltX.m, lbl_8029E338 * nx);
        RotZToMtx44(tiltZ.m, lbl_8029E338 * nz);
        ConcatMtx44(turn.m, tiltX.m, tiltZ.m);
        RotateVectors(turn.m, &extra->partA->rot[0], g_unitAxes, 3);
        break;
    }
    case 5: {
        f32 wx = SampleJitteredTriangleWave(lbl_8029E318 * tick->time + extra->pos.x, lbl_8029E2E8, lbl_8029E2DC, lbl_8029E2E8);
        f32 wy = SampleJitteredTriangleWave(lbl_8029E318 * tick->time + extra->pos.y, lbl_8029E2E8, lbl_8029E2DC, lbl_8029E2E8);
        f32 wz = SampleJitteredTriangleWave(lbl_8029E318 * tick->time + extra->pos.z, lbl_8029E2E8, lbl_8029E2DC, lbl_8029E2E8);
        f32 ax;
        f32 az;

        extra->partA->pos.x = lbl_8029E2E4 * wx + pos->x;
        extra->partA->pos.y = lbl_8029E2E4 * wy + pos->y;
        extra->partA->pos.z = lbl_8029E2E4 * wz + pos->z;
        extra->partB->pos.x = extra->partA->pos.x;
        extra->partB->pos.y = extra->partA->pos.y;
        extra->partB->pos.z = extra->partA->pos.z;
        ax = SampleJitteredTriangleWave(lbl_8029E33C * tick->time + extra->pos.x, lbl_8029E2E8, lbl_8029E2DC, lbl_8029E2E8);
        az = SampleJitteredTriangleWave(lbl_8029E33C * tick->time + extra->pos.z, lbl_8029E2E8, lbl_8029E2DC, lbl_8029E2E8);
        ax = lbl_8029E340 * ax;
        extra->tiltX = ax;
        RotXToMtx44(tiltX.m, ax);
        az = lbl_8029E340 * az;
        extra->tiltZ = az;
        RotZToMtx44(tiltZ.m, az);
        ConcatMtx44(turn.m, tiltX.m, tiltZ.m);
        RotateVectors(turn.m, &extra->partA->rot[0], g_unitAxes, 3);
        break;
    }
    case 3:
    case 4:
    case 6:
    case 10:
        RotXToMtx44(tiltX.m, extra->tiltX);
        RotZToMtx44(tiltZ.m, extra->tiltZ);
        ConcatMtx44(turn.m, tiltX.m, tiltZ.m);
        RotateVectors(turn.m, &extra->partA->rot[0], g_unitAxes, 3);
        break;
    }

    extra->spin = lbl_8029E344 * tick->dt + extra->spin;
    if (extra->spin > lbl_8029E2F0) {
        extra->spin = lbl_8029E2E8;
    }
    RotYToMtx44(turn.m, extra->spin);
    ConcatMtx44(turn.m, turn.m, tiltX.m);
    ConcatMtx44(turn.m, turn.m, tiltZ.m);
    RotateVectors(turn.m, &extra->partB->rot[0], g_unitAxes, 3);
    extra->partA->flags |= ACTOR_FLAG_ROTATED;
    extra->partB->flags |= ACTOR_FLAG_ROTATED;
}
