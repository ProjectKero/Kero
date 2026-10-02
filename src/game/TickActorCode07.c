#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ActorCode7ExtraData.h"
#include "game/ActorTick.h"
#include "game/FastSqrt.h"
#include "game/GameState.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/MTRandom.h"
#include "game/MotionSweep.h"
#include "game/PoolNodeList.h"
#include "game/RenderSlotAnim.h"
#include "game/ResetWalkerForLaunch.h"
#include "game/Scene.h"
#include "game/SinCosPoly.h"
#include "game/SpawnSfxEmitterActor.h"
#include "game/TickActorCode07.h"
#include "game/BindActorEventRecord.h"

/* Whether `player` is within `radiusSq` (squared) of `actor` in the ground
 * plane. */
static inline s32 IsNearActorCode7(Actor *player, Actor *actor, f32 radiusSq) {
    if (player == NULL) {
        return 0;
    } else if (actor == NULL) {
        return 0;
    } else {
        f32 dz = player->pos.z - actor->pos.z;
        f32 dx = player->pos.x - actor->pos.x;

        if (dx * dx + dz * dz < radiusSq) {
            return 1;
        }
        return 0;
    }
}

/* The actor swells while the player stays near it and shrinks back once it
 * leaves. */
static inline void SwellActorCode7(ActorTick *tick, Actor *actor, ActorCode7Body *body, s32 near) {
    if (near) {
        if (body->unk24 < 1.0f) {
            body->unk24 = 2.0f * tick->dt + body->unk24;
            if (body->unk24 > 1.0f) {
                body->unk24 = 1.0f;
            }
            actor->scale.y = 1.0f + body->unk24 * body->unk24;
        }
    } else if (1.0f != actor->scale.y) {
        if (actor->scale.y < 1.0f) {
            actor->scale.y = 1.0f;
        } else {
            actor->scale.y = actor->scale.y - tick->dt;
        }
        body->unk24 = 0.0f;
    }
}

/**
 * @note Address: 0x80037710
 * @note Size: 0x38C
 *
 * State 1 of a code 7 actor: the player is held (its state 7) and eased
 * towards the actor (or, while the actor's child is in its state 3, towards
 * the next actor of the list). When it gets near the next actor the actor
 * hands it on (state 4, the next actor goes to its state 1). With no next
 * actor the player is eased in until it is within a tenth of a unit and the
 * actor goes to state 2.
 */
void TickActorCode07State1(ActorTick *tick, Actor *actor, ActorCode7Body *body) {
    Actor *player = g_levelData->player;
    f32 dt = tick->dt;
    Actor *next = body->next;

    ((u8 *) player->extraData)[0x7A] = 7;
    SwellActorCode7(tick, actor, body, IsNearActorCode7(g_levelData->player, actor, 0.09f));
    if (next != NULL) {
        ActorCode7Body *nextBody = (ActorCode7Body *) ((u8 *) next->extraData + 0x1C);

        if (IsNearActorCode7(player, next, 0.09f)) {
            body->state = 4;
            nextBody->state = 1;
            nextBody->armed = 1;
            BindActorEventRecord(g_scene->eventRecords, body->event, actor, (void *) 2);
            if (lbl_8029C0A4 == NULL) {
                lbl_8029C0A4 = SpawnSfxEmitterActor(0x124, player, 20.0f);
            }
        } else if (((u8 *) body->child->extraData)[0x24] != 3) {
            player->pos.x = dt * (6.0f * (actor->pos.x - player->pos.x)) + player->pos.x;
            player->pos.z = dt * (6.0f * (actor->pos.z - player->pos.z)) + player->pos.z;
            player->pos.y = dt * (6.0f * ((0.4f * actor->scale.y + actor->pos.y) - player->pos.y)) + player->pos.y;
        } else {
            player->pos.x = dt * (6.0f * (next->pos.x - player->pos.x)) + player->pos.x;
            player->pos.z = dt * (6.0f * (next->pos.z - player->pos.z)) + player->pos.z;
            player->pos.y = dt * (6.0f * ((0.4f * actor->scale.y + actor->pos.y) - player->pos.y)) + player->pos.y;
        }
        AdvanceAnimTimerAndEvaluate(player, tick->dt);
    } else {
        f32 dz = actor->pos.z - player->pos.z;
        f32 dx = actor->pos.x - player->pos.x;

        if (FastSqrt(dx * dx + dz * dz) > 0.1f) {
            player->pos.x = dt * (6.0f * dx) + player->pos.x;
            player->pos.z = dt * (6.0f * (actor->pos.z - player->pos.z)) + player->pos.z;
            player->pos.y = dt * (6.0f * ((0.4f * actor->scale.y + actor->pos.y) - player->pos.y)) + player->pos.y;
            return;
        }
        body->state = 2;
    }
}

/**
 * @note Address: 0x80037240
 * @note Size: 0x4D0
 *
 * Per-frame update of a code 7 actor, one of a list of them that hand the
 * player on. `state` runs 0 waiting (the actor swells while the player is
 * near and takes it, once armed, into state 1), 1 holding it
 * (TickActorCode07State1), 2 throwing it (a walker launch along the actor's
 * direction turned by a random spread), 3 a one second rest, 4 waiting for
 * the player to leave before it can take it again. While it is the
 * current one of the list its own clock starts the next event every second.
 */
s32 TickActorCode07(ActorTick *tick, Actor *actor) {
    f32 sinV;
    f32 cosV;
    u8 *extra = (u8 *) actor->extraData;
    ActorCode7Body *body = (ActorCode7Body *) (extra + 0x1C);

    if (extra[0x32] == 0) {
        switch (body->state) {
        case 0: {
            Actor *player = g_levelData->player;

            if (player != NULL && !(g_levelData->flags & 0x820)) {
                SwellActorCode7(tick, actor, body, IsNearActorCode7(player, actor, 0.09f));
                if (body->armed != 0) {
                    u8 *playerExtra = (u8 *) player->extraData;

                    if (playerExtra[0x7A] != 4 && body->used == 0) {
                        body->state = 1;
                        playerExtra[0x7A] = 7;
                        body->used = 1;
                        PlaySfxAtPositionB(0x123, &actor->pos, 20.0f);
                        lbl_8029C0A0 = body;
                        body->unk1C = 0.0f;
                        BindActorEventRecord(g_scene->eventRecords, body->event, actor, (void *) 1);
                    }
                }
            }
            break;
        }
        case 1:
            TickActorCode07State1(tick, actor, body);
            break;
        case 2: {
            Actor *player = g_levelData->player;
            u8 *playerExtra = (u8 *) player->extraData;
            MotionSweep *sweep = *(MotionSweep **) (playerExtra + 0x110);
            f32 spreadA;
            f32 spreadB;

            playerExtra[0x7A] = 7;
            if (0.0f != body->unk24) {
                body->unk24 = body->unk24 - 2.0f * tick->dt;
            }
            SinCosPoly(&sinV, &cosV, (body->unk3C / 16384.0f) * (f32) ((MTRandom() & 0x7FFF) - 0x4000));
            sweep->anchor.x = body->dirX * cosV - body->dirZ * sinV;
            sweep->anchor.y = 0.0f;
            sweep->anchor.z = body->dirZ * cosV + body->dirX * sinV;
            spreadA = (body->unk40 / 16384.0f) * (f32) ((MTRandom() & 0x7FFF) - 0x4000);
            spreadB = (body->unk44 / 16384.0f) * (f32) ((MTRandom() & 0x7FFF) - 0x4000);
            ResetWalkerForLaunch(player, 0, body->unk34 + spreadA, body->unk38 + spreadB);
            body->state = 3;
            body->unk20 = 1.0f;
            actor->flags &= ~4;
            if (lbl_8029C0A4 != NULL) {
                ReleasePoolNode(g_scene->actorPool, lbl_8029C0A4);
                lbl_8029C0A4 = NULL;
            }
            lbl_8029C0A0 = NULL;
            BindActorEventRecord(g_scene->eventRecords, body->event, actor, (void *) 3);
            break;
        }
        case 3:
            body->unk20 = body->unk20 - tick->dt;
            if (!(body->unk20 > 0.0f)) {
                body->state = 4;
                BindActorEventRecord(g_scene->eventRecords, body->event, actor, (void *) 4);
            }
            break;
        case 4: {
            Actor *player = g_levelData->player;

            if (player == NULL) {
                body->armed = 0;
                actor->flags |= 4;
                body->state = 0;
            }
            if (!IsNearActorCode7(player, actor, 1.0f)) {
                body->armed = 0;
                actor->flags |= 4;
                body->state = 0;
            }
            break;
        }
        }
    }
    if (body == lbl_8029C0A0) {
        body->unk1C = body->unk1C + tick->dt;
        if (body->unk1C >= 1.0f) {
            body->unk1C = body->unk1C - 1.0f;
            BindActorEventRecord(g_scene->eventRecords, body->event, actor, (void *) 5);
        }
    }
    return 0;
}
