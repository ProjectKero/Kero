#include <dolphin/types.h>
#include "game/Scene.h"
#include "game/game.h"
#include "game/SetActorExtraDataByteAsTevColor0.h"
#include "game/SetActorStateAndForward.h"
#include "game/StartHitReaction.h"
#include "game/StartActorEvent.h"
#include "game/Actor.h"
#include "game/ActorCode1DExtraData.h"
#include "game/SharedConstants.h"
#include "game/ActorEventRecord.h"
#include "game/ActorStateContext.h"
#include "game/ActorTick.h"
#include "game/CarryExtraData.h"
#include "game/EvaluateEasingCurve.h"
#include "game/GameState.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/PsVec.h"
#include "game/ResetWalkerForLaunch.h"
#include "game/TickActorCode1D.h"
#include "game/Vec3NormalizeH.h"


#include "game/RestoreActorScaleAndFlags.h"
#include "game/ActorCode.h"
#include "game/RenderSlotFlags.h"
#include "game/fn_8005B3BC.h"






















/**
 * @note Address: 0x8005AE28
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Sets RenderOptionCode RENDER_OPTION_TEV_COLOR0_ALIAS (0x3C, "direct
 * shorthand for RENDER_OPTION_TEV_COLOR0 - writes tevColorCache[0]",
 * see include/game/RenderPipelineState.h) from the actor's own
 * extra-data +0x21 byte. Always returns 1.
 */
s32 SetActorExtraDataByteAsTevColor0(void *actor) {
    ActorCode1DExtraData *extra = ((Actor *) actor)->extraData;
    SetRenderOption(RENDER_OPTION_TEV_COLOR0_ALIAS, extra->tevColor);
    return 1;
}

/**
 * @note Address: 0x8005AE5C
 * @note Size: 0x8C
 * @note Match: 100% (fuzzy)
 *
 * `ctx` is a real `Actor *` (game/Actor.h). Plausible counterpart to
 * FinishHitReaction (game/FinishHitReaction.c): same extra-data
 * sub-struct, same g_scene->{0x44,0x48} access shape, and the same
 * StartActorEvent(g_scene->0x44, ctx->unk18, ctx, N) dispatch (N=1 here vs
 * Finish's N=2), suggesting a Start/Finish event pair. Field offsets touched
 * here (0x1C/0x20/0x22/0x24/0x2C) do not overlap with the ones Finish touches
 * (0x26/0x28/0x40), consistent with a constructor initializing state a
 * destructor doesn't need to clear - but this pairing is a plausible
 * hypothesis, not confirmed. Real extra-data struct/field names and
 * SetActorStateAndForward/StartActorEvent's own semantics are still unconfirmed.
 *
 * Sets sub->0x20 = 1, sub->0x24 = 0.0f (a real 0.0f .sdata2
 * constant address lbl_8029DB5C - declared as `extern const f32` with a
 * descriptive name rather than a bare non-const `extern f32 lbl_8029DB5C`,
 * which avoids a load-scheduling change; the missing `const` is what causes
 * MWCC to reschedule the load). If `ctx->flags` bit 0x800000 is set,
 * dispatches via StartActorEvent and stores its result into sub->0x2C. Always
 * sets sub->0x1C = source (arg1), calls SetActorStateAndForward(source, -1, 1),
 * then ORs bit 0x1 into sub->0x22.
 */
void StartHitReaction(Actor *ctx, Actor *source) {
    ActorCode1DExtraData *sub = ctx->extraData;

    sub->state = 1;
    sub->timer = 0.0f;
    if (ctx->flags & 0x800000) {
        sub->event = StartActorEvent(g_scene->eventRecords, ctx->unk18, ctx, 1);
    }
    sub->target = source;
    SetActorStateAndForward(source, -1, 1);
    sub->flags |= 1;
}

/* Whether the level's player is close enough for the actor to take hold of
 * it: allowed by the level flags, a kind-6 carriable, within 9.0f
 * squared of the actor, and the actor ready (flag 2). */
static inline BOOL IsPlayerReadyToBeHeld(Actor *player, Actor *actor, ActorCode1DExtraData *extra) {
    CarriedExtraData *playerExtra;

    if (player != NULL) {
        if (g_levelData->flags & 0x820) {
            return FALSE;
        }
        playerExtra = (CarriedExtraData *) player->extraData;
        if (playerExtra->flags & 0x80) {
            return FALSE;
        }
        if (playerExtra->kind == 6 && SquareDistVec(&actor->pos, &player->pos) < 9.0f && (extra->flags & 2)) {
            return TRUE;
        }
    }
    return FALSE;
}

/**
 * @note Address: 0x8005AEE8
 * @note Size: 0x458
 * @note Match: 99.84% (fuzzy)
 *
 * Tick of a code 0x1D actor (fn_8005B3BC): it takes hold of the level's player
 * when the player gets close (state 0: runs event 1, shows its linked actor,
 * state 1), waits for that event (1) and runs event 2 (2), swells and flashes
 * for 3.0f seconds, easing from its rest scale (running events 3, 4
 * and 5 on the way, and 6 with a sound at the end) and then waits for the
 * hold flag (3: runs event 7, hides itself, state 4). State 4 lets the player
 * go, aimed away from the actor at `launchSpeed` (state 5). The byte at +0x3E
 * is cleared on the way out of every state but 5.
 *
 * NonMatching: the swell's three constants are loaded in a different order and
 * float registers.
 */
void TickActorCode1D(ActorTick *tick, Actor *actor) {
    ActorCode1DExtraData *extra = actor->extraData;
    Actor *player;

    switch (extra->state) {
    case 0:
        player = g_levelData->player;
        if (player != NULL) {
            if (IsPlayerReadyToBeHeld(player, actor, extra)) {
                if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                    extra->event = StartActorEvent(g_scene->eventRecords, actor->eventIndex, actor, 1);
                }
                extra->target = player;
                SetActorStateAndForward(player, -1, 1);
                extra->flags |= 1;
                if (extra->linked != NULL) {
                    extra->linked->flags |= 0x20000000 | 0x40;
                }
                extra->timer = 0.0f;
                extra->state = 1;
            }
        }
        break;
    case 1:
        if (extra->event != NULL) {
            if (extra->event->flags1 & 0x80) {
                extra->event = NULL;
            }
        } else {
            extra->event = StartActorEvent(g_scene->eventRecords, actor->eventIndex, actor, 2);
            extra->flags &= ~4;
            extra->state = 2;
            extra->timer = 0.0f;
        }
        break;
    case 2:
        if (extra->event != NULL) {
            if (extra->event->flags1 & 0x80) {
                extra->event = NULL;
            }
        } else {
            extra->timer = extra->timer + tick->dt;
            if (extra->timer >= 3.0f) {
                extra->state = 3;
                extra->timer = 0.0f;
                StartActorEvent(g_scene->eventRecords, actor->eventIndex, actor, 6);
                PlaySfxAtPositionB(0x15E, &actor->pos, 50.0f);
            } else {
                f32 swell = EvaluateEasingCurve(0, extra->timer, 4.0f);
                f32 grow;

                grow = 1.8f * swell;
                extra->tevColor = (u8) (255.0f * swell);
                actor->scale.x = extra->baseScale.x + grow;
                actor->scale.y = 1.5f * swell + extra->baseScale.y;
                actor->scale.z = extra->baseScale.z + grow;
                actor->flags |= 0x10000000;
                if (!(extra->flags & 8)) {
                    StartActorEvent(g_scene->eventRecords, actor->eventIndex, actor, 3);
                    extra->flags |= 8;
                }
                if (extra->timer >= 1.0f && !(extra->flags & 0x10)) {
                    StartActorEvent(g_scene->eventRecords, actor->eventIndex, actor, 4);
                    extra->flags |= 0x10;
                }
                if (extra->timer >= 2.0f && !(extra->flags & 0x20)) {
                    StartActorEvent(g_scene->eventRecords, actor->eventIndex, actor, 5);
                    extra->flags |= 0x20;
                }
            }
        }
        break;
    case 3:
        if (extra->flags & 1) {
            if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                StartActorEvent(g_scene->eventRecords, actor->eventIndex, actor, 7);
            }
            actor->flags |= 0x40;
            extra->state = 4;
            extra->timer = 0.0f;
        }
        break;
    case 4: {
        CarriedPart *part = ((CarriedExtraData0x110 *) extra->target->extraData)->part;

        SubVecXZ(&part->dropPoint, &extra->target->pos, &actor->pos);
        NormalizeVec3(&part->dropPoint);
        ResetWalkerForLaunch(extra->target, 0, extra->launchSpeed, -0.7853982f);
        extra->target = NULL;
        actor->flags |= 0x20000000;
        extra->flags &= ~1;
        extra->state = 5;
        break;
    }
    case 5:
        return;
    }
    extra->unk3E = 0;
}

/**
 * @note Address: 0x8005B340
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Clears bit 0x2 of a u16 field at the actor's own extra-data buffer
 * +0x22. No decompiled `bl` caller found yet - real field meaning
 * unconfirmed beyond the offset/width.
 */
void ClearActorExtraDataFlag0x2At0x22(Actor *actor) {
    ActorCode1DExtraData *extra = actor->extraData;
    extra->flags &= 0xFFFFFFFD;
}

/**
 * @note Address: 0x8005B354
 * @note Size: 0x68
 * @note Match: 100% (TRUE)
 *
 * Resets `a`'s own extraData substruct: clears its own +0x20 byte,
 * copies its own +0x30/+0x34/+0x38 cached-scale words into `a`'s own
 * scaleX/scaleY/scaleZ (+0x68/+0x6C/+0x70), resets its own +0x24 timer
 * float to `0.0f`, clears its own +0x22 halfword.
 * Clears bits 0x20000000|0x40 on `a`'s own flags, and if the
 * substruct's own +0x28 pointer (another Actor-like object) is
 * non-NULL, clears the same 2 bits on ITS flags too. Finally clears
 * the substruct's own +0x21 byte. Was previously unclaimed, address-
 * contiguous right after this file's own
 * ClearActorExtraDataFlag0x2At0x22; sole real caller at
 * 0x80067d24, itself still fully unclaimed.
 */
void RestoreActorScaleAndFlags(Actor *actor) {
    ActorCode1DExtraData *extra = actor->extraData;
    Actor *other;
    f32 timerZero = 0.0f;

    extra->state = 0;

    actor->scale = extra->baseScale;

    extra->timer = timerZero;
    extra->flags = 0;

    actor->flags &= ~0x20000040;

    other = extra->linked;
    if (other != NULL) {
        other->flags &= ~0x20000040;
    }

    extra->tevColor = 0;
}

/**
 * @note Address: 0x8005B3BC
 * @note Size: 0xA0
 * @note Match: 100.00% (fuzzy)
 *
 * Subtype-0x1D init. Allocates the extra-data substruct also used by
 * this file's own siblings (game/ClearActorExtraDataFlag0x2At0x22.c's
 * ClearActorExtraDataFlag0x2At0x22/RestoreActorScaleAndFlags - same +0x20/+0x22/
 * +0x24/+0x28/+0x30-0x38 fields, confirmed by that file's own reset
 * logic being this function's exact inverse): sets +0x40 to `b`, clears
 * the +0x28 linked-actor pointer, clears +0x20, resets the +0x24 timer
 * to 0.0f, ORs bit 0x2 into the +0x22 flags halfword,
 * caches ctx's own current scale into +0x30/+0x34/+0x38, clears +0x3E,
 * installs SetActorExtraDataByteAsTevColor0 as ctx's own callback
 * (+0x78), and ORs flag bit 0x20 into ctx's own flags word.
 *
 * Only confirmed caller: game/ActorEventHandlers_8002C040.c (forwards
 * an actor-event's stack[-2]/stack[-1]-as-float pair).
 */
void fn_8005B3BC(s32 a, f32 b) {
    Actor *ctx = (Actor *) a;
    ActorCode1DExtraData *extra;

    InitCtxSubtypeAndAllocExtraData(ctx, ACTOR_CODE_1D);
    extra = ctx->extraData;

    extra->launchSpeed = b;
    extra->linked = NULL;
    extra->state = 0;
    extra->timer = 0.0f;
    extra->flags |= 0x2;

    extra->baseScale = ctx->scale;
    extra->unk3E = 0;

    ctx->callback = SetActorExtraDataByteAsTevColor0;
    ctx->flags |= 0x20;
}
