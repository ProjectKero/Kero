#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorCode3BExtraData.h"
#include "game/ActorStateContext.h"
#include "game/ActorTick.h"
#include "game/BuildRotationMatrices.h"
#include "game/BuildSideBasisFromDirection.h"
#include "game/CheckAndSetActorExtraDataFields0x1C0x1E0x1F.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/FireActorMovementEvent.h"
#include "game/GameState.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/MtxRowConcat.h"
#include "game/PlainMtx44.h"
#include "game/PsVec.h"
#include "game/RenderSlotAnim.h"
#include "game/RenderSlotExtraData.h"
#include "game/RotatePoint.h"
#include "game/Scene.h"
#include "game/SharedConstants.h"
#include "game/StartActorEvent.h"
#include "game/StartWalkerLaunch.h"
#include "game/TickActorCode3B.h"
#include "game/UnitAxes.h"
#include "game/Vec3NormalizeH.h"
#include "game/fn_80062350.h"

/* Whether `actor` is a live actor in one of the airborne poses 9 to 0x15. */
static inline s32 IsInAirbornePose(Actor *actor) {
    s32 result;

    if (actor != NULL) {
        RenderSlotExtraData *extra = actor->extraData;

        result = 0;
        if ((s32) extra->pose >= 9 && (s32) extra->pose <= 0x15) {
            result = 1;
        }
    } else {
        result = 0;
    }
    return result;
}

/**
 * @note Address: 0x8008E380
 * @note Size: 0x388
 *
 * The cannon firing step (state 4). The time counts on. Once the aim is
 * done (flag 8) it waits lbl_8029E81C seconds and runs event 6. Until then
 * the distance travelled grows from `dist` toward `range` as the held actor
 * is moved along `aim`; while it still has range to go the aim is turned (an
 * eased fraction of the yaw and the pitch, as a rotation about X then Y)
 * and the held actor basis follows it. When the range is covered the
 * held actor is launched along `aim` by StartWalkerLaunch with a speed and
 * angle worked out from the aim, its part launch angle is set from the
 * pitch, event 7 runs and the cannon goes to state 5. Each part that is level
 * with the held actor and has a zero counter byte hits it (fn_80062350).
 * Returns 0.
 *
 * NonMatching: first cut.
 */
static s32 CannonAimAndFire(ActorTick *tick, Actor *actor, ActorCode3BExtraData *ctx) {
    PlainMtx44 yaw;
    PlainMtx44 pitch;
    PlainMtx44 turn;
    Vec fire;
    Vec step;
    Actor *held = ctx->held;
    f32 scale = lbl_8029BD78;
    s32 i;

    ctx->timer = ctx->timer + tick->dt;
    if (ctx->flags & 8) {
        if (ctx->timer >= lbl_8029E81C && (actor->flags & 0x800000)) {
            StartActorEvent((s32) g_scene->eventRecords, actor->unk18, actor, 6);
        }
    } else {
        f32 left = ctx->range - ctx->dist;

        if (left <= lbl_8029BD7C) {
            f32 frac = left / lbl_8029BD7C;

            if (frac < lbl_8029E800) {
                frac = lbl_8029E800;
            }
            scale = scale * (frac * lbl_8029E828) + lbl_8029E828 * scale;
            RotXToMtx44(pitch.m, lbl_8029E82C * (f32) (s32) ((f32) -ctx->pitch * frac) / lbl_8029E830);
            RotYToMtx44(yaw.m, lbl_8029E82C * (f32) ctx->yaw / lbl_8029E830);
            ConcatMtx44(turn.m, pitch.m, yaw.m);
            RotatePoint(&ctx->aim, &g_unitAxes[2], turn.m);
            BuildSideBasisFromDirection((DirectionBasis *) &held->rot[0], &ctx->aim);
        }
        if (ctx->dist >= ctx->range) {
            f32 factor = scale * lbl_8029E828;
            f32 dot = DotVec(&ctx->aim, &g_unitAxes[1]);
            f32 length;

            fire.x = ctx->aim.x;
            fire.y = lbl_8029E800;
            fire.z = ctx->aim.z;
            length = factor * ComputeDistance3D(&fire.x);
            NormalizeVec3(&fire);
            StartWalkerLaunch(held, &fire, lbl_8029E834 * length, -(factor * dot));
            ((CarriedExtraData0x110 *) held->extraData)->part->angle = lbl_8029E82C * (f32) -ctx->pitch / lbl_8029E830;
            if (actor->flags & 0x800000) {
                StartActorEvent((s32) g_scene->eventRecords, actor->unk18, actor, 7);
            }
            ctx->timer = lbl_8029E800;
            ctx->state = 5;
            return 0;
        }
    }
    scale = scale * tick->dt;
    ScaleAddVec(&held->pos, &ctx->aim, scale, &held->pos);
    SubVec(&step, &held->pos, &actor->pos);
    ctx->dist = ComputeDistance3D(&step.x);
    for (i = 0; i < ctx->partCount; i++) {
        Actor *part = ctx->parts[i];

        if (part->pos.y + part->vecA.y <= held->pos.y && IsActorCounterByte0x1EZero(part)) {
            fn_80062350(part, held, &held->pos);
        }
    }
    return 0;
}

/**
 * @note Address: 0x8008E708
 * @note Size: 0x2B8
 *
 * The cannon waiting step (state 0). When the level player is below the
 * cannon, not in state 0x80, in an airborne pose (9 to 0x15) and within
 * `radius` of it on the ground, the cannon takes it: event 0 runs (kept in
 * `event`), each part extra data is given its value, the player is held
 * (FireActorMovementEvent 8, anim 4 at time 0x2D4), the aim is built from the
 * yaw and pitch, the player is put just under the cannon along it, and the
 * state becomes 1. Returns 1.
 *
 * NonMatching: first cut.
 */
static s32 CannonCatchPlayer(ActorTick *tick, Actor *actor, ActorCode3BExtraData *ctx) {
    Actor *player = g_levelData->player;

    if (player != NULL) {
        if (g_levelData->flags & 0x820) {
            return 1;
        }
        if (player->pos.y < actor->pos.y && !(((RenderSlotExtraData *) player->extraData)->flags & 0x80)) {
            if (IsInAirbornePose(player)) {
                f32 dx = actor->pos.x - player->pos.x;
                f32 dz = actor->pos.z - player->pos.z;

                if (dz * dz + dx * dx < ctx->radius * ctx->radius) {
                    PlainMtx44 yaw;
                    PlainMtx44 pitch;
                    PlainMtx44 turn;
                    Vec aim;
                    s32 i;
                    s16 yawDeg;
                    s16 pitchDeg;

                    if (actor->flags & 0x800000) {
                        ctx->event = (ActorEventRecord *) StartActorEvent((s32) g_scene->eventRecords, actor->unk18, actor, 0);
                    }
                    for (i = 0; i < ctx->partCount; i++) {
                        *(s16 *) ((u8 *) ctx->parts[i]->extraData + 0x1C) = ctx->partValues[i];
                    }
                    FireActorMovementEvent(player, 8);
                    ctx->held = player;
                    SeekAnimChannel(player, 4, 0x2D4);
                    pitchDeg = ctx->pitch;
                    yawDeg = ctx->yaw;
                    RotXToMtx44(pitch.m, lbl_8029E82C * (f32) -pitchDeg / lbl_8029E830);
                    RotYToMtx44(yaw.m, lbl_8029E82C * (f32) yawDeg / lbl_8029E830);
                    ConcatMtx44(turn.m, pitch.m, yaw.m);
                    RotatePoint(&ctx->aim, &g_unitAxes[2], turn.m);
                    BuildSideBasisFromDirection((DirectionBasis *) &player->rot[0], &ctx->aim);
                    aim = ctx->aim;
                    aim.y = lbl_8029E800;
                    NormalizeVec3(&aim);
                    player->pos = actor->pos;
                    player->pos.y = actor->pos.y - lbl_8029E828;
                    ScaleAddVec(&player->pos, &aim, lbl_8029E840, &player->pos);
                    ctx->timer = lbl_8029E800;
                    ctx->state = 1;
                    return 1;
                }
            }
        }
    }
    return 1;
}

/**
 * @note Address: 0x8008DF74
 * @note Size: 0x40C
 *
 * Tick callback of a code 0x3B actor, a cannon that takes the level player
 * and fires it. The state byte picks the step. 0 waits for the player
 * (CannonCatchPlayer). 1 closes the cannon parts one after another at
 * lbl_8029E7F8 seconds apart (a sound and the part counter reset for the
 * first) and goes to 2 when all are done, waiting for the event started on
 * taking hold to finish first. 2 runs events 1 to 3 at three times, then event
 * 4 and a sound and goes to 3. 3 runs event 5, puts the held player on the
 * cannon, plays a sound and goes to 4 (CannonAimAndFire). 5 waits
 * lbl_8029E81C seconds, drops the player and goes to 6; 6 waits for the
 * player to be gone, runs event 8 and goes to 7; 7 resets the cannon, sets the
 * parts flag 0x20000040 and goes back to 0.
 *
 * NonMatching: first cut.
 */
void TickActorCode3B(ActorTick *tick, Actor *actor) {
    ActorCode3BExtraData *ctx = actor->extraData;

    switch (ctx->state) {
    case 0:
        CannonCatchPlayer(tick, actor, ctx);
        break;
    case 1:
        if (!(actor->flags & 0x800000) || (ctx->event->flags1 & 0x80)) {
            ctx->timer = ctx->timer + tick->dt;
            if (ctx->timer >= lbl_8029E7F8 * (f32) ctx->partIndex && (f32) ctx->partIndex < ctx->timer / lbl_8029E7F8) {
                if (ctx->partIndex == 0) {
                    PlaySfxAtPositionB(0x115, &ctx->parts[ctx->partIndex]->pos, lbl_8029E7FC);
                }
                ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(ctx->parts[ctx->partIndex]);
                ctx->partIndex = ctx->partIndex + 1;
            }
            if (ctx->partIndex >= ctx->partCount) {
                ctx->timer = lbl_8029E800;
                ctx->state = 2;
            }
        }
        break;
    case 2:
        ctx->timer = ctx->timer + tick->dt;
        if (lbl_8029E804 < ctx->timer && !(ctx->flags & 1)) {
            if (actor->flags & 0x800000) {
                StartActorEvent((s32) g_scene->eventRecords, actor->unk18, actor, 1);
            }
            ctx->flags |= 1;
        } else if (lbl_8029E808 < ctx->timer && !(ctx->flags & 2)) {
            if (actor->flags & 0x800000) {
                StartActorEvent((s32) g_scene->eventRecords, actor->unk18, actor, 2);
            }
            ctx->flags |= 2;
        } else if (lbl_8029E80C < ctx->timer && !(ctx->flags & 4)) {
            if (actor->flags & 0x800000) {
                StartActorEvent((s32) g_scene->eventRecords, actor->unk18, actor, 3);
            }
            ctx->flags |= 4;
        } else if (lbl_8029E810 < ctx->timer) {
            if (actor->flags & 0x800000) {
                StartActorEvent((s32) g_scene->eventRecords, actor->unk18, actor, 4);
            }
            PlaySfxAtPositionB(0x114, &actor->pos, lbl_8029E814);
            ctx->timer = lbl_8029E800;
            ctx->state = 3;
        }
        break;
    case 3: {
        Actor *held = ctx->held;

        if (actor->flags & 0x800000) {
            StartActorEvent((s32) g_scene->eventRecords, actor->unk18, actor, 5);
        }
        ctx->dist = lbl_8029E800;
        PlaySfxAtPositionB(0x15E, &actor->pos, lbl_8029E818);
        held->pos.x = actor->pos.x;
        held->pos.y = actor->pos.y;
        held->pos.z = actor->pos.z;
        ctx->timer = lbl_8029E800;
        ctx->state = 4;
        break;
    }
    case 4:
        CannonAimAndFire(tick, actor, ctx);
        break;
    case 5:
        ctx->timer = ctx->timer + tick->dt;
        if (ctx->timer >= lbl_8029E81C) {
            ctx->held = NULL;
            ctx->timer = lbl_8029E800;
            ctx->state = 6;
        }
        break;
    case 6:
        if (g_levelData->player == NULL) {
            if (actor->flags & 0x800000) {
                StartActorEvent((s32) g_scene->eventRecords, actor->unk18, actor, 8);
            }
            ctx->timer = lbl_8029E800;
            ctx->state = 7;
        }
        break;
    case 7: {
        s32 i;
        ActorCode3BExtraData *self;

        ctx->timer = lbl_8029E800;
        ctx->event = NULL;
        ctx->flags = ctx->flags & 0xFFF8;
        ctx->flags = ctx->flags | 8;
        ctx->partIndex = 0;
        ctx->timer = lbl_8029E800;
        ctx->state = 0;
        self = actor->extraData;
        for (i = 0; i < self->partCount; i++) {
            self->parts[i]->flags |= 0x20000040;
        }
        break;
    }
    }
}
