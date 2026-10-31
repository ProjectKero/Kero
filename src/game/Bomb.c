#include <dolphin/types.h>
#include <stddef.h>

#include "game/Scene.h"
#include "game/Bomb.h"
#include "game/ActorMovement.h"
#include "game/KeroVM.h"
#include "game/Actor.h"
#include "game/BombExtraData.h"
#include "game/CarryExtraData.h"
#include "game/ResetLevelExitGlobals.h"
#include "game/GameState.h"
#include "game/SfxEmitters.h"
#include "game/PsVec.h"
#include "game/Vec3Math.h"
#include "game/ActorCode.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/MotionSweep.h"
#include "game/RenderPipeline.h"
#include "game/RenderPipelineState.h"
#include "game/RenderSlotExtraData.h"
#include "game/ActorEvent.h"
#include "game/SfxIds.h"

static BOOL IsPlayerReadyToBeHeld(Actor *player, Actor *actor, BombExtraData *extra);

/**
 * @note Address: 0x8005B3BC
 * @note Size: 0xA0
 * @note Match: 100%
 *
 * Subtype-0x1D init. Allocates the extra-data substruct also used by
 * DisableBombHold/RestoreActorScaleAndFlags (whose reset undoes this
 * init): sets +0x40 to `launchSpeed`, clears
 * the +0x28 linked-actor pointer, clears +0x20, resets the +0x24 timer
 * to 0.0f, ORs bit 0x2 into the +0x22 flags halfword,
 * caches ctx's own current scale into +0x30/+0x34/+0x38, clears +0x3E,
 * installs ApplyBombGlowColor as ctx's own callback
 * (+0x78), and ORs flag bit 0x20 into ctx's own flags word.
 *
 * Called by OpInitBomb (forwards an actor-event's
 * stack[-2]/stack[-1]-as-float pair).
 */
void InitBomb(Actor *ctx, f32 launchSpeed) {
    BombExtraData *extra;

    InitCtxSubtypeAndAllocExtraData(ctx, ACTOR_CODE_BOMB);
    extra = ctx->extraData;

    extra->launchSpeed = launchSpeed;
    extra->linked = NULL;
    extra->state = BOMB_STATE_IDLE;
    extra->timer = 0.0f;
    extra->flags |= BOMB_FLAG_CAN_GRAB;

    extra->baseScale = ctx->scale;
    extra->unused3E = 0;

    ctx->callback = ApplyBombGlowColor;
    ctx->flags |= ACTOR_FLAG_ARRAY_TABLE;
}

/**
 * @note Address: 0x8005B354
 * @note Size: 0x68
 * @note Match: 100%
 *
 * Resets `actor`'s own extraData substruct: clears its own +0x20 byte,
 * copies its own +0x30/+0x34/+0x38 cached-scale words into `actor`'s own
 * scaleX/scaleY/scaleZ (+0x68/+0x6C/+0x70), resets its own +0x24 timer
 * float to `0.0f`, clears its own +0x22 halfword.
 * Clears bits 0x20000000|0x40 on `actor`'s own flags, and if the
 * substruct's own +0x28 pointer (another Actor-like object) is
 * non-NULL, clears the same 2 bits on ITS flags too. Finally clears
 * the substruct's own +0x21 byte. Called by TickBubbleTower.
 */
void RestoreActorScaleAndFlags(Actor *actor) {
    BombExtraData *extra = actor->extraData;
    Actor *other;
    f32 timerZero = 0.0f;

    extra->state = BOMB_STATE_IDLE;

    actor->scale = extra->baseScale;

    extra->timer = timerZero;
    extra->flags = 0;

    actor->flags &= ~(ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);

    other = extra->linked;
    if (other != NULL) {
        other->flags &= ~(ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
    }

    extra->tevColor = 0;
}

/**
 * @note Address: 0x8005B340
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Stops the bomb from taking hold of the player: clears its "can take
 * hold" flag (0x2). No caller found yet.
 */
void DisableBombHold(Actor *actor) {
    BombExtraData *extra = actor->extraData;
    extra->flags &= ~BOMB_FLAG_CAN_GRAB;
}

/* Starts event 1 and takes hold of `player`. */
static inline void GrabBombTarget(Actor *actor, BombExtraData *extra, Actor *player) {
    StartActorEventFiber(actor, 1, &extra->event);
    extra->target = player;
    GrabFrog(player, -1, 1);
    extra->flags |= GRABBER_FLAG_HOLDING;
}

/**
 * @note Address: 0x8005AEE8
 * @note Size: 0x458
 * @note Match: 100%
 *
 * Tick of a Bomb (actor code 0x1D, Bottle Cap #39; InitBomb; the course script runs the timing countdown around it): it takes hold of the level's player
 * when the player gets close (state 0: runs event 1, shows its linked actor,
 * state 1), waits for that event (1) and runs event 2 (2), swells and flashes
 * for 3.0f seconds, easing from its rest scale (running events 3, 4
 * and 5 on the way, and 6 with a sound at the end) and then waits for the
 * hold flag (3: runs event 7, hides itself, state 4). State 4 lets the player
 * go, aimed away from the actor at `launchSpeed` (state 5). The byte at +0x3E
 * is cleared on the way out of every state but 5.
 *
 */
void TickBomb(Scene *scene, Actor *actor) {
    BombExtraData *extra = actor->extraData;
    Actor *player;

    switch (extra->state) {
    case BOMB_STATE_IDLE:
        player = g_levelData->player;
        if (player != NULL) {
            if (IsPlayerReadyToBeHeld(player, actor, extra)) {
                GrabBombTarget(actor, extra, player);
                if (extra->linked != NULL) {
                    extra->linked->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
                }
                extra->timer = 0.0f;
                extra->state = BOMB_STATE_GRABBED;
            }
        }
        break;
    case BOMB_STATE_GRABBED:
        if (extra->event != NULL) {
            if (extra->event->waitFlags & KERO_WAIT_ENDED) {
                extra->event = NULL;
            }
        } else {
            extra->event = StartKeroEvent(g_scene->vm, actor->eventIndex, (s32) actor, 2);
            extra->flags &= ~BOMB_FLAG_UNUSED_4;
            extra->state = BOMB_STATE_SWELL;
            extra->timer = 0.0f;
        }
        break;
    case BOMB_STATE_SWELL:
        if (extra->event != NULL) {
            if (extra->event->waitFlags & KERO_WAIT_ENDED) {
                extra->event = NULL;
            }
        } else {
            extra->timer += scene->frameDt;
            if (extra->timer >= 3.0f) {
                extra->state = BOMB_STATE_WAIT_HOLD;
                extra->timer = 0.0f;
                StartKeroEvent(g_scene->vm, actor->eventIndex, (s32) actor, 6);
                PlaySfxAtPositionB(SFX_HIT_BOMB_LAUNCH_PAD_UFO, &actor->pos, 50.0f);
            } else {
                f32 swell = EvaluateEasingCurve(0, extra->timer, 4.0f);
                f32 grow;

                extra->tevColor = (255.0f * swell);
                grow = 1.8f * swell;
                actor->scale.x = extra->baseScale.x + grow;
                actor->scale.y = 1.5f * swell + extra->baseScale.y;
                actor->scale.z = extra->baseScale.z + grow;
                actor->flags |= ACTOR_FLAG_SCALED;
                if (!(extra->flags & BOMB_FLAG_SWELL_BEGUN)) {
                    StartKeroEvent(g_scene->vm, actor->eventIndex, (s32) actor, 3);
                    extra->flags |= BOMB_FLAG_SWELL_BEGUN;
                }
                if (extra->timer >= 1.0f && !(extra->flags & BOMB_FLAG_SWELL_MID)) {
                    StartKeroEvent(g_scene->vm, actor->eventIndex, (s32) actor, 4);
                    extra->flags |= BOMB_FLAG_SWELL_MID;
                }
                if (extra->timer >= 2.0f && !(extra->flags & BOMB_FLAG_SWELL_END)) {
                    StartKeroEvent(g_scene->vm, actor->eventIndex, (s32) actor, 5);
                    extra->flags |= BOMB_FLAG_SWELL_END;
                }
            }
        }
        break;
    case BOMB_STATE_WAIT_HOLD:
        if (extra->flags & GRABBER_FLAG_HOLDING) {
            StartActorEvent(actor, 7);
            actor->flags |= ACTOR_FLAG_HIDDEN;
            extra->state = BOMB_STATE_LAUNCH;
            extra->timer = 0.0f;
        }
        break;
    case BOMB_STATE_LAUNCH: {
        MotionSweep *part = ((RenderSlotExtraData *) extra->target->extraData)->sweep;

        SubVecXZ(&part->anchor, &extra->target->pos, &actor->pos);
        NormalizeVec3(&part->anchor);
        ResetWalkerForLaunch(extra->target, 0, extra->launchSpeed, -0.7853982f);
        extra->target = NULL;
        actor->flags |= ACTOR_FLAG_DISABLED;
        extra->flags &= ~GRABBER_FLAG_HOLDING;
        extra->state = BOMB_STATE_SPENT;
        break;
    }
    case BOMB_STATE_SPENT:
        return;
    }
    extra->unused3E = 0;
}

/**
 * @note Address: 0x8005AE5C
 * @note Size: 0x8C
 * @note Match: 100%
 *
 * Probably the start half of a Start/Finish event pair with EatFly: same
 * extra-data sub-struct and the same StartKeroEvent(g_scene->0x44,
 * ctx->eventIndex, (s32) ctx, N) dispatch (N=1 here vs EatFly's N=2).
 *
 * Sets sub->0x20 = 1, sub->0x24 = 0.0f. If `ctx->flags` bit 0x800000 is set,
 * dispatches via StartKeroEvent and stores its result into sub->0x2C. Always
 * sets sub->0x1C = source (arg1), calls GrabFrog(source, -1, 1),
 * then ORs bit 0x1 into sub->0x22.
 */
void StartHitReaction(Actor *ctx, Actor *source) {
    BombExtraData *sub = ctx->extraData;

    sub->state = BOMB_STATE_GRABBED;
    sub->timer = 0.0f;
    GrabBombTarget(ctx, sub, source);
}

/* Whether the level's player is close enough for the actor to take hold of
 * it: allowed by the level flags, a kind-6 carriable, within 9.0f
 * squared of the actor, and the actor ready (flag 2). */
static BOOL IsPlayerReadyToBeHeld(Actor *player, Actor *actor, BombExtraData *extra) {
    CarriedExtraData *playerExtra;

    if (player != NULL) {
        if (g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING) {
            return FALSE;
        }
        playerExtra = (CarriedExtraData *) player->extraData;
        if (playerExtra->flags & CARRIED_FLAG_NO_PICKUP) {
            return FALSE;
        }
        if (playerExtra->kind == 6 && SquareDistVec(&actor->pos, &player->pos) < 9.0f && (extra->flags & BOMB_FLAG_CAN_GRAB)) {
            return TRUE;
        }
    }
    return FALSE;
}

/**
 * @note Address: 0x8005AE28
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Sets RenderOptionCode RENDER_OPTION_TEV_COLOR0_ALIAS (0x3C, "direct
 * shorthand for RENDER_OPTION_TEV_COLOR0 - writes tevColorCache[0]",
 * see include/game/RenderPipelineState.h) from the actor's own
 * extra-data +0x21 byte. Always returns 1.
 */
BOOL ApplyBombGlowColor(Actor *actor, void *item) {
    BombExtraData *extra = ((Actor *) actor)->extraData;
    SetRenderOption(RENDER_OPTION_TEV_COLOR0_ALIAS, extra->tevColor);
    return 1;
}
