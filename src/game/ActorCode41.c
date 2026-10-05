#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorCode41ExtraData.h"
#include "game/ActorCode1FExtraData.h"
#include "game/PlainMtx44.h"
#include "game/BuildNodeWorldToLocalMtx.h"
#include "game/EvaluateEasingCurve.h"
#include "game/GameState.h"
#include "game/RenderSlotExtraData.h"
#include "game/CheckAndSetActorExtraDataFields0x1C0x1E0x1F.h"
#include "game/Scene.h"
#include "game/GrabFrog.h"
#include "game/SharedConstants.h"
#include "game/StartActorEvent.h"
#include "game/ActorCode41.h"
#include "game/ActorCode.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/TransformPoint.h"
#include "game/AbandonGroundMovement.h"
#include "game/HitComboTarget.h"

/**
 * @note Address: 0x80099944
 * @note Size: 0x300
 *
 * Tick callback of a code 0x41 actor, a pad that catches the player and
 * hands it to a second actor. State 0 waits for the level player, standing
 * (frog state 6) and not in state 0x80, to be within half a unit of the
 * actor's height and, in the actor's own space, inside its box (`vecA` to
 * `vecB` on x and z): event 0 runs and the player is taken hold of. State 1
 * waits for that event to be over, then, if there is a `catcher` actor, gives
 * the catcher's extra data the player's position (its y lowered by the
 * catcher's height) and goes to 2; with no catcher the player is let go and
 * the state goes to 3. State 2 raises the catcher's y over 2.5f
 * seconds and then hits the catcher with the player (HitComboTarget) and lets
 * the player go. State 3 waits for the player to be gone and 4 resets.
 *
 * NonMatching: the box test is scheduled differently and retail calls HitComboTarget with the catcher, the player and its position (the body reads only the first).
 */
static inline BOOL ActorCode41InBox(f32 x, f32 z, f32 minX, f32 maxX, f32 minZ, f32 maxZ) {
    if (minX <= x && x < maxX && minZ <= z && z < maxZ) {
        return TRUE;
    }
    return FALSE;
}

static inline BOOL ActorCode41Contains(Actor *actor, Actor *player) {
    if (actor->pos.y - g_actorCode41HeightRange <= player->pos.y && player->pos.y < actor->pos.y + g_actorCode41HeightRange) {
        PlainMtx44 toLocal;
        Vec local;

        BuildNodeWorldToLocalMtx(toLocal.m, actor);
        TransformPoint(&local, &player->pos, toLocal.m);
        if (ActorCode41InBox(local.x, local.z, actor->vecA.x, actor->vecB.x, actor->vecA.z, actor->vecB.z)) {
            return TRUE;
        }
    }
    return FALSE;
}

void TickActorCode41(Scene *scene, Actor *actor) {
    ActorCode41ExtraData *extra = actor->extraData;

    switch (extra->state) {
    case 0: {
        Actor *player = g_levelData->player;

        if (player != NULL) {
            RenderSlotExtraData *playerExtra = player->extraData;

            if (playerExtra->pose == 6 && !(playerExtra->flags & 0x80)) {
                if (ActorCode41Contains(actor, player)) {
                    if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                        extra->event = StartActorEvent(g_scene->eventRecords, actor->eventIndex, actor, 0);
                    }
                    extra->state = 1;
                    GrabFrog(player, -1, 1);
                    extra->held = player;
                }
            }
        }
        break;
    }
    case 1:
        if (extra->event == NULL) {
            AbandonGroundMovement(extra->held, extra->held->extraData);
            extra->held = NULL;
            extra->state = 3;
            return;
        }
        if (extra->event->flags1 & 0x80) {
            if (extra->catcher != NULL) {
                Actor *held = extra->held;
                ActorCode1FExtraData *catcherExtra = extra->catcher->extraData;

                ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(extra->catcher);
                catcherExtra->base.x = held->pos.x;
                catcherExtra->base.y = held->pos.y - extra->catcher->vecB.y * extra->catcher->scale.y;
                catcherExtra->base.z = held->pos.z;
                extra->state = 2;
                return;
            }
            AbandonGroundMovement(extra->held, extra->held->extraData);
            extra->state = 3;
            return;
        }
        break;
    case 2: {
        Actor *held = extra->held;
        ActorCode1FExtraData *catcherExtra;

        extra->timer = extra->timer + scene->frameDt;
        if (extra->timer / 2.5f >= 1.0f) {
            HitComboTarget(extra->catcher, held, &held->pos);
            AbandonGroundMovement(held, held->extraData);
            extra->state = 3;
            return;
        }
        {
            f32 ease = EvaluateEasingCurve(2, extra->timer, 2.5f);

            catcherExtra = extra->catcher->extraData;

            catcherExtra->base.y = held->pos.y - extra->catcher->vecB.y * extra->catcher->scale.y;
            catcherExtra->base.y = (2.0f * extra->catcher->vecB.y + 0.6f) * ease + catcherExtra->base.y;
        }
        return;
    }
    case 3:
        if (g_levelData->player == NULL) {
            extra->state = 4;
            return;
        }
        break;
    case 4:
        extra->timer = 0.0f;
        extra->event = NULL;
        extra->catcher = NULL;
        extra->held = NULL;
        extra->state = 0;
        break;
    }
}

/**
 * @note Address: 0x80099C44
 * @note Size: 0xC
 *
 * Sets the actor the pad hands the player to. Reached through
 * OpSetActorCode41Catcher in g_actorEventOpcodeTable.
 */
void SetActorCode41Catcher(Actor *actor, Actor *catcher) {
    ActorCode41ExtraData *extra = actor->extraData;

    extra->catcher = catcher;
}

/**
 * @note Address: 0x80099C50
 * @note Size: 0x50
 *
 * Makes `actor` a code 0x41 pad: allocates its extra data, stores `param`
 * and starts it in state 4, so its first tick resets it. Returns `actor`.
 * Reached through OpInitActorCode41 in g_actorEventOpcodeTable.
 */
Actor *InitActorCode41(Actor *actor, s32 param) {
    ActorCode41ExtraData *extra;

    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_41);
    extra = actor->extraData;
    extra->param = param;
    extra->state = 4;
    return actor;
}
