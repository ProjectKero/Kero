#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorCode22ExtraData.h"
#include "game/ActorTick.h"
#include "game/AlignedMtx44.h"
#include "game/BuildRotationMatrices.h"
#include "game/EvaluateEasingCurve.h"
#include "game/GameState.h"
#include "game/Mtx44Identity.h"
#include "game/MtxRowConcat.h"
#include "game/OrbitRing.h"
#include "game/PlainMtx44.h"
#include "game/PsVec.h"
#include "game/RenderSlotExtraData.h"
#include "game/RestoreActorScaleAndFlags.h"
#include "game/RotateVectors.h"
#include "game/Scene.h"
#include "game/StartActorEvent.h"
#include "game/StartHitReaction.h"
#include "game/StepOrbitRingSpin.h"
#include "game/StepOrbitRingSpinDown.h"
#include "game/StepOrbitRingTurn.h"
#include "game/TickActorCode22.h"
#include "game/TransformPoint.h"
#include "game/fn_80062350.h"

extern const f32 lbl_8029DDF8;
extern const f32 lbl_8029DE0C;
extern const f32 lbl_8029DE14;
extern const f32 lbl_8029DE18;
extern const f32 lbl_8029DE1C;

/* The orbit ring's tuning: [0] the angle it turns at, per second, [1] the
 * spin angle StepOrbitRingSpin reaches, [4] how long StepOrbitRingTurn
 * runs; the rest are not read. */
f32 lbl_8016BC20[5] = {0.6108652f, -0.3490659f, 4.5f, 1.5f, 3.5f};

/**
 * @note Address: 0x80067A94
 * @note Size: 0x524
 *
 * Tick callback of a code 0x22 actor, the orbit ring (see OrbitRing.h). First
 * it hits the six sparks against the level player when the player is above
 * the hub and not in the state flagged 0x80: a spark within its own radius of
 * the player runs fn_80062350. Then it runs the ring's state (`unkDA`):
 * 0 idles, turning the ring and, after lbl_8029DE18 seconds, letting the top
 * actor be touched; 2, 3 and 5 are the StepOrbitRing states for turning up,
 * spinning and slowing; 4 waits; 6 ends the catch and puts the actor away;
 * 7 turns the ring while the level player is there; 8 turns it up while
 * carrying the held actor and runs events 5 at the end; 1 resets the ring.
 *
 * NonMatching: retail loads the top actor through the unadvanced extra data
 * pointer, and passes the player and its position to fn_80062350, which reads
 * only the spark.
 */
void TickActorCode22(ActorTick *tick, Actor *actor) {
    ActorCode22ExtraData *extra = actor->extraData;
    Actor *player = g_levelData->player;
    f32 reach = extra->spark[0]->vecB.x * extra->spark[0]->scale.x;
    f32 reachSquared = reach * reach;
    ActorCode22ExtraData *walk = extra;
    s32 i;

    if (player != NULL && lbl_8029DDF8 + extra->top->pos.y < player->pos.y) {
        if (!(((RenderSlotExtraData *) player->extraData)->flags & 0x80)) {
            for (i = 0; i < 6; i++) {
                if (SquareDistVec(&walk->spark[0]->pos, &player->pos) < reachSquared) {
                    fn_80062350(walk->spark[0]);
                }
                walk = (ActorCode22ExtraData *) ((u8 *) walk + 4);
            }
        }
    }
    switch (extra->unkDA) {
    case 0:
        extra->angle = lbl_8016BC20[0] * tick->dt + extra->angle;
        if (extra->angle > lbl_8029DE14) {
            extra->angle = extra->baseAngle = extra->angle - lbl_8029DE14;
        }
        if (!(extra->top->flags & 0x100)) {
            extra->delay = extra->delay + tick->dt;
            if (extra->delay >= lbl_8029DE18) {
                extra->top->flags |= 0x100;
            }
        }
        TurnOrbitRing(extra, extra->angle);
        break;
    case 2:
        StepOrbitRingTurn(tick, actor, extra);
        break;
    case 3:
        StepOrbitRingSpin(tick, actor, extra);
        break;
    case 4:
        extra->timer = extra->timer + tick->dt;
        if (extra->timer >= lbl_8029DE1C) {
            extra->timer = lbl_8029DE0C;
            extra->unkDA = 5;
        }
        break;
    case 5:
        StepOrbitRingSpinDown(tick, actor, extra);
        break;
    case 6:
        extra->timer = extra->timer + tick->dt;
        if (extra->flags & 4) {
            if (extra->spare != NULL) {
                StartHitReaction(extra->spare, extra->held);
            }
            extra->flags &= ~4;
        }
        if (*(u32 *) ((u8 *) extra->spare->extraData + 0x1C) == 0) {
            if (extra->center->flags & 0x800000) {
                StartActorEvent((s32) g_scene->eventRecords, extra->center->eventIndex, extra->center, 3);
            }
            if (extra->center->flags & 0x800000) {
                StartActorEvent((s32) g_scene->eventRecords, extra->center->eventIndex, extra->center, 5);
            }
            if (extra->spare != NULL) {
                RestoreActorScaleAndFlags(extra->spare);
            }
            extra->held = NULL;
            extra->unkDA = 1;
        }
        break;
    case 8:
        extra->timer = extra->timer + tick->dt;
        if (extra->timer >= lbl_8029DE1C) {
            if (extra->center->flags & 0x800000) {
                StartActorEvent((s32) g_scene->eventRecords, extra->center->eventIndex, extra->center, 5);
            }
            extra->unkDA = 1;
        } else {
            Actor *held;

            extra->angle = tick->dt * (lbl_8016BC20[0] * EvaluateEasingCurve(3, extra->timer, lbl_8029DE1C)) + extra->angle;
            TurnOrbitRing(extra, extra->angle);
            held = extra->held;
            if (held != NULL) {
                PlainMtx44 base;
                PlainMtx44 turn;
                PlainMtx44 shift;
                PlainMtx44 orbit;

                Mtx44Identity(shift.m);
                base = shift;
                shift.m[3][0] = -extra->center->pos.x;
                shift.m[3][1] = -extra->center->pos.y;
                shift.m[3][2] = -extra->center->pos.z;
                RotYToMtx44(turn.m, extra->angle - extra->baseAngle);
                base.m[3][0] = extra->center->pos.x;
                base.m[3][1] = extra->center->pos.y;
                base.m[3][2] = extra->center->pos.z;
                ConcatMtx44(orbit.m, shift.m, turn.m);
                ConcatMtx44(orbit.m, orbit.m, base.m);
                TransformPoint(&held->pos, &held->pos, orbit.m);
                RotateVectors(orbit.m, &held->rot[0], &held->rot[0], 3);
                held->flags |= ACTOR_FLAG_ROTATED;
            }
        }
        break;
    case 7:
        if (g_levelData->player == NULL) {
            extra->unkDA = 1;
        } else {
            extra->angle = lbl_8016BC20[0] * tick->dt + extra->angle;
            if (extra->angle > lbl_8029DE14) {
                extra->angle = extra->baseAngle = extra->angle - lbl_8029DE14;
            }
            TurnOrbitRing(extra, extra->angle);
        }
        break;
    case 1:
        extra->timer = lbl_8029DE0C;
        extra->unkDA = 0;
        extra->unk30 = lbl_8029DE0C;
        extra->flags = 0;
        *(s16 *) ((u8 *) extra->shadow->extraData + 0x36) = 0;
        extra->top->flags |= 4;
        break;
    }
    extra->baseAngle = extra->angle;
}
