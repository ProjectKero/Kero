#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <stddef.h>

#include "game/Actor.h"
#include "game/SquareTargetExtraData.h"
#include "game/BonusBubbleExtraData.h"
#include "game/PlainMtx44.h"
#include "game/ModelNodeDraw.h"
#include "game/EasingAndBasis.h"
#include "game/GameState.h"
#include "game/ModelExtraData.h"
#include "game/BillboardNumberActor.h"
#include "game/Scene.h"
#include "game/FrogMovement.h"
#include "game/KeroVM.h"
#include "game/SquareTarget.h"
#include "game/ActorCode.h"
#include "game/DispatchActorHit.h"
#include "game/Mtx44.h"
#include "game/ActorEvent.h"

f32 g_squareTargetHeightRange = 0.5f;

static inline BOOL SquareTargetInBox(f32 x, f32 z, f32 minX, f32 maxX, f32 minZ, f32 maxZ) {
    if (minX <= x && x < maxX && minZ <= z && z < maxZ) {
        return TRUE;
    }
    return FALSE;
}

static inline BOOL SquareTargetContains(Actor *actor, Actor *player) {
    if (actor->pos.y - g_squareTargetHeightRange <= player->pos.y && player->pos.y < actor->pos.y + g_squareTargetHeightRange) {
        PlainMtx44 toLocal;
        Vec local;

        BuildNodeWorldToLocalMtx(toLocal.m, actor);
        TransformPoint(&local, &player->pos, toLocal.m);
        if (SquareTargetInBox(local.x, local.z, actor->extentMin.x, actor->extentMax.x, actor->extentMin.z, actor->extentMax.z)) {
            return TRUE;
        }
    }
    return FALSE;
}

/**
 * @note Address: 0x80099C50
 * @note Size: 0x50
 *
 * Makes `actor` a square target (ACTOR_CODE_SQUARE_TARGET): stores `param` and starts it in
 * SQUARE_TARGET_STATE_RESET, so its first tick resets it. Returns `actor`.
 */
Actor *InitSquareTarget(Actor *actor, s32 param) {
    SquareTargetExtraData *extra;

    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_SQUARE_TARGET);
    extra = actor->extraData;
    extra->param = param;
    extra->state = SQUARE_TARGET_STATE_RESET;
    return actor;
}

/**
 * @note Address: 0x80099C44
 * @note Size: 0xC
 *
 * Gives the square target the bonus bubble it raises for a caught frog.
 */
void SetSquareTargetBubble(Actor *actor, Actor *bubble) {
    SquareTargetExtraData *extra = actor->extraData;

    extra->bubble = bubble;
}

/* TickSquareTarget, SQUARE_TARGET_STATE_WAITING. */
static inline void TickSquareTargetWaiting(Scene *scene, Actor *actor, SquareTargetExtraData *extra) {
    Actor *player = g_levelData->player;

    if (player != NULL) {
        ModelExtraData *playerExtra = player->extraData;

        if (playerExtra->pose == MOVEMENT_POSE_RESTING && !(playerExtra->flags & MODEL_REWOUND)) {
            if (SquareTargetContains(actor, player)) {
                StartActorEventFiber(actor, SQUARE_TARGET_EVENT_CATCH, &extra->event);
                extra->state = SQUARE_TARGET_STATE_WAIT_EVENT;
                GrabFrog(player, -1, 1);
                extra->held = player;
            }
        }
    }
}

/* TickSquareTarget, SQUARE_TARGET_STATE_WAIT_EVENT. */
static inline void TickSquareTargetWaitEvent(Scene *scene, Actor *actor, SquareTargetExtraData *extra) {
    if (extra->event == NULL) {
        ChooseGroundPose(extra->held, extra->held->extraData);
        extra->held = NULL;
        extra->state = SQUARE_TARGET_STATE_WAIT_PLAYER_GONE;
        return;
    }
    if (extra->event->waitFlags & KERO_WAIT_ENDED) {
        if (extra->bubble != NULL) {
            Actor *held;
            BonusBubbleExtraData *bubbleExtra;

            held = extra->held;
            bubbleExtra = extra->bubble->extraData;
            ResetBonusBubble(extra->bubble);
            bubbleExtra->base.x = held->pos.x;
            bubbleExtra->base.y = held->pos.y - extra->bubble->extentMax.y * extra->bubble->scale.y;
            bubbleExtra->base.z = held->pos.z;
            extra->state = SQUARE_TARGET_STATE_RAISE_BUBBLE;
            return;
        }
        ChooseGroundPose(extra->held, extra->held->extraData);
        extra->state = SQUARE_TARGET_STATE_WAIT_PLAYER_GONE;
        return;
    }
}

/* TickSquareTarget, SQUARE_TARGET_STATE_RAISE_BUBBLE. */
static inline void TickSquareTargetRaiseBubble(Scene *scene, Actor *actor, SquareTargetExtraData *extra) {
    BonusBubbleExtraData *bubbleExtra;
    Actor *held;
    BOOL finished;

    extra->timer += scene->frameDt;
    finished = extra->timer / 2.5f >= 1.0f;
    held = extra->held;
    if (finished) {
        HitBonusBubble(extra->bubble, held, &held->pos);
        ChooseGroundPose(held, held->extraData);
        extra->state = SQUARE_TARGET_STATE_WAIT_PLAYER_GONE;
        return;
    }
    {
        f32 ease = EvaluateEasingCurve(2, extra->timer, 2.5f);

        bubbleExtra = extra->bubble->extraData;

        bubbleExtra->base.y = held->pos.y - extra->bubble->extentMax.y * extra->bubble->scale.y;
        bubbleExtra->base.y = (2.0f * extra->bubble->extentMax.y + 0.6f) * ease + bubbleExtra->base.y;
    }
}

/* TickSquareTarget, SQUARE_TARGET_STATE_WAIT_PLAYER_GONE. */
static inline void TickSquareTargetWaitPlayerGone(Scene *scene, Actor *actor, SquareTargetExtraData *extra) {
    if (g_levelData->player == NULL) {
        extra->state = SQUARE_TARGET_STATE_RESET;
        return;
    }
}

/* TickSquareTarget, SQUARE_TARGET_STATE_RESET. */
static inline void TickSquareTargetReset(Scene *scene, Actor *actor, SquareTargetExtraData *extra) {
    extra->timer = 0.0f;
    extra->event = NULL;
    extra->bubble = NULL;
    extra->held = NULL;
    extra->state = SQUARE_TARGET_STATE_WAITING;
}

/**
 * @note Address: 0x80099944
 * @note Size: 0x300
 *
 * Tick of a square target (ACTOR_CODE_SQUARE_TARGET). SQUARE_TARGET_STATE_WAITING waits for the level player,
 * standing (MOVEMENT_POSE_RESTING) and not MODEL_REWOUND, to be within its height
 * range and, in the target's own space, inside its box (`vecA` to `vecB` on
 * x and z): SQUARE_TARGET_EVENT_CATCH runs and the frog is held. SQUARE_TARGET_STATE_WAIT_EVENT waits for that event
 * to be over; with a bonus bubble it brings the bubble back under the frog
 * and goes to RAISE_BUBBLE, without one it lets the frog go (WAIT_PLAYER_GONE).
 * RAISE_BUBBLE raises the bubble through the frog over 2.5 seconds, then pops
 * it for the frog and lets it go. WAIT_PLAYER_GONE waits for the player to be
 * gone and RESET resets.
 */
void TickSquareTarget(Scene *scene, Actor *actor) {
    SquareTargetExtraData *extra = actor->extraData;

    switch (extra->state) {
    case SQUARE_TARGET_STATE_WAITING:
        TickSquareTargetWaiting(scene, actor, extra);
        break;
    case SQUARE_TARGET_STATE_WAIT_EVENT:
        TickSquareTargetWaitEvent(scene, actor, extra);
        break;
    case SQUARE_TARGET_STATE_RAISE_BUBBLE:
        TickSquareTargetRaiseBubble(scene, actor, extra);
        break;
    case SQUARE_TARGET_STATE_WAIT_PLAYER_GONE:
        TickSquareTargetWaitPlayerGone(scene, actor, extra);
        break;
    case SQUARE_TARGET_STATE_RESET:
        TickSquareTargetReset(scene, actor, extra);
        break;
    }
}
