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
#include "game/HitComboTarget.h"
#include "game/fn_8008E9C0.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif


#include "game/fn_8008EA04.h"
#include "game/ActorCode.h"
#include "game/RenderSlotFlags.h"
#include "game/InitActorCode3B.h"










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
 * done (flag 8) it waits 0.3f seconds and runs event 6. Until then
 * the distance travelled grows from `dist` toward `range` as the held actor
 * is moved along `aim`; while it still has range to go the aim is turned (an
 * eased fraction of the yaw and the pitch, as a rotation about X then Y)
 * and the held actor basis follows it. When the range is covered the
 * held actor is launched along `aim` by StartWalkerLaunch with a speed and
 * angle worked out from the aim, its part launch angle is set from the
 * pitch, event 7 runs and the cannon goes to state 5. Each part that is level
 * with the held actor and has a zero counter byte hits it (HitComboTarget).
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
        if (ctx->timer >= 0.3f && (actor->flags & 0x800000)) {
            StartActorEvent(g_scene->eventRecords, actor->unk18, actor, 6);
        }
    } else {
        f32 left = ctx->range - ctx->dist;

        if (left <= lbl_8029BD7C) {
            f32 frac = left / lbl_8029BD7C;

            if (frac < 0.0f) {
                frac = 0.0f;
            }
            scale = scale * (frac * 0.5f) + 0.5f * scale;
            RotXToMtx44(pitch.m, 3.1415927f * (f32) (s32) ((f32) -ctx->pitch * frac) / 180.0f);
            RotYToMtx44(yaw.m, 3.1415927f * (f32) ctx->yaw / 180.0f);
            ConcatMtx44(turn.m, pitch.m, yaw.m);
            RotatePoint(&ctx->aim, &g_unitAxes[2], turn.m);
            BuildSideBasisFromDirection((DirectionBasis *) &held->rot[0], &ctx->aim);
        }
        if (ctx->dist >= ctx->range) {
            f32 factor = scale * 0.5f;
            f32 dot = DotVec(&ctx->aim, &g_unitAxes[1]);
            f32 length;

            fire.x = ctx->aim.x;
            fire.y = 0.0f;
            fire.z = ctx->aim.z;
            length = factor * ComputeDistance3D(&fire.x);
            NormalizeVec3(&fire);
            StartWalkerLaunch(held, &fire, 1.5f * length, -(factor * dot));
            ((CarriedExtraData0x110 *) held->extraData)->part->angle = 3.1415927f * (f32) -ctx->pitch / 180.0f;
            if (actor->flags & 0x800000) {
                StartActorEvent(g_scene->eventRecords, actor->unk18, actor, 7);
            }
            ctx->timer = 0.0f;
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
            HitComboTarget(part, held, &held->pos);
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
                        ctx->event = StartActorEvent(g_scene->eventRecords, actor->unk18, actor, 0);
                    }
                    for (i = 0; i < ctx->partCount; i++) {
                        *(s16 *) ((u8 *) ctx->parts[i]->extraData + 0x1C) = ctx->partValues[i];
                    }
                    FireActorMovementEvent(player, 8);
                    ctx->held = player;
                    SeekAnimChannel(player, 4, 0x2D4);
                    pitchDeg = ctx->pitch;
                    yawDeg = ctx->yaw;
                    RotXToMtx44(pitch.m, 3.1415927f * (f32) -pitchDeg / 180.0f);
                    RotYToMtx44(yaw.m, 3.1415927f * (f32) yawDeg / 180.0f);
                    ConcatMtx44(turn.m, pitch.m, yaw.m);
                    RotatePoint(&ctx->aim, &g_unitAxes[2], turn.m);
                    BuildSideBasisFromDirection((DirectionBasis *) &player->rot[0], &ctx->aim);
                    aim = ctx->aim;
                    aim.y = 0.0f;
                    NormalizeVec3(&aim);
                    player->pos = actor->pos;
                    player->pos.y = actor->pos.y - 0.5f;
                    ScaleAddVec(&player->pos, &aim, -1.0f, &player->pos);
                    ctx->timer = 0.0f;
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
 * 0.1f seconds apart (a sound and the part counter reset for the
 * first) and goes to 2 when all are done, waiting for the event started on
 * taking hold to finish first. 2 runs events 1 to 3 at three times, then event
 * 4 and a sound and goes to 3. 3 runs event 5, puts the held player on the
 * cannon, plays a sound and goes to 4 (CannonAimAndFire). 5 waits
 * 0.3f seconds, drops the player and goes to 6; 6 waits for the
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
            if (ctx->timer >= 0.1f * (f32) ctx->partIndex && (f32) ctx->partIndex < ctx->timer / 0.1f) {
                if (ctx->partIndex == 0) {
                    PlaySfxAtPositionB(0x115, &ctx->parts[ctx->partIndex]->pos, 30.0f);
                }
                ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(ctx->parts[ctx->partIndex]);
                ctx->partIndex = ctx->partIndex + 1;
            }
            if (ctx->partIndex >= ctx->partCount) {
                ctx->timer = 0.0f;
                ctx->state = 2;
            }
        }
        break;
    case 2:
        ctx->timer = ctx->timer + tick->dt;
        if (1.0f < ctx->timer && !(ctx->flags & 1)) {
            if (actor->flags & 0x800000) {
                StartActorEvent(g_scene->eventRecords, actor->unk18, actor, 1);
            }
            ctx->flags |= 1;
        } else if (2.0f < ctx->timer && !(ctx->flags & 2)) {
            if (actor->flags & 0x800000) {
                StartActorEvent(g_scene->eventRecords, actor->unk18, actor, 2);
            }
            ctx->flags |= 2;
        } else if (3.0f < ctx->timer && !(ctx->flags & 4)) {
            if (actor->flags & 0x800000) {
                StartActorEvent(g_scene->eventRecords, actor->unk18, actor, 3);
            }
            ctx->flags |= 4;
        } else if (4.0f < ctx->timer) {
            if (actor->flags & 0x800000) {
                StartActorEvent(g_scene->eventRecords, actor->unk18, actor, 4);
            }
            PlaySfxAtPositionB(0x114, &actor->pos, 20.0f);
            ctx->timer = 0.0f;
            ctx->state = 3;
        }
        break;
    case 3: {
        Actor *held = ctx->held;

        if (actor->flags & 0x800000) {
            StartActorEvent(g_scene->eventRecords, actor->unk18, actor, 5);
        }
        ctx->dist = 0.0f;
        PlaySfxAtPositionB(0x15E, &actor->pos, 40.0f);
        held->pos.x = actor->pos.x;
        held->pos.y = actor->pos.y;
        held->pos.z = actor->pos.z;
        ctx->timer = 0.0f;
        ctx->state = 4;
        break;
    }
    case 4:
        CannonAimAndFire(tick, actor, ctx);
        break;
    case 5:
        ctx->timer = ctx->timer + tick->dt;
        if (ctx->timer >= 0.3f) {
            ctx->held = NULL;
            ctx->timer = 0.0f;
            ctx->state = 6;
        }
        break;
    case 6:
        if (g_levelData->player == NULL) {
            if (actor->flags & 0x800000) {
                StartActorEvent(g_scene->eventRecords, actor->unk18, actor, 8);
            }
            ctx->timer = 0.0f;
            ctx->state = 7;
        }
        break;
    case 7: {
        s32 i;
        ActorCode3BExtraData *self;

        ctx->timer = 0.0f;
        ctx->event = NULL;
        ctx->flags = ctx->flags & 0xFFF8;
        ctx->flags = ctx->flags | 8;
        ctx->partIndex = 0;
        ctx->timer = 0.0f;
        ctx->state = 0;
        self = actor->extraData;
        for (i = 0; i < self->partCount; i++) {
            self->parts[i]->flags |= 0x20000040;
        }
        break;
    }
    }
}

/**
 * @note Address: 0x8008E9C0
 * @note Size: 0x44
 * @note Match: 100.00% (fuzzy)
 *
 * Clears bit 0x8 of `a`'s own extraData substruct's +0x62 flags
 * field, stores `b` into that substruct's own +0x7c float field, then
 * plays sound 0x160 at `a`'s own +0x38 position via PlaySfxAtPositionB
 * (with a fixed extraFloat constant). Was previously unclaimed;
 * confirmed 1 real caller (game/ActorEventHandlerCluster_8002C040.c's
 * OpForwardValueAndFloat1). Real struct/field/sound-id names
 * unconfirmed - kept as raw offsets.
 */
void fn_8008E9C0(s32 a, f32 b) {
    u8 *ctx = (u8 *) a;
    u8 *extraData = *(void **) (ctx + 0x74);

    *(u16 *) (extraData + 0x62) &= ~0x8;
    *(f32 *) (extraData + 0x7c) = b;

    PlaySfxAtPositionB(0x160, ctx + 0x38, 40.0f);
}

/**
 * @note Address: 0x8008EA04
 * @note Size: 0x68
 * @note Match: 99.15% (fuzzy)
 *
 * Blends `a`'s own extraData substruct's own +0x70/+0x78 paired-float
 * fields with `a`'s own +0x38/+0x40 fields, scaled by `c` and added
 * (`entry->0x70 * c + a->0x38`, `entry->0x78 * c + a->0x40`, paired-
 * single throughout), storing the results into `b`'s own extraData
 * substruct's own +0x20/+0x28 fields. Also stores `b` (the raw int
 * value) at `a`'s own extraData `+ idx*4 + 0x20`, and copies a halfword
 * from `b`'s own extraData+0x1c into `a`'s own extraData
 * `+ idx*2 + 0x4c` (idx is a running signed-byte counter at `a`'s own
 * extraData+0x64, incremented at the end). Confirmed via ground-truth
 * disasm. Was previously unclaimed, address-contiguous right after
 * this file's own function; confirmed 1 real caller (game/
 * ActorEventHandlerCluster_8002C040.c's OpForwardParams3_6). Real
 * struct/field names unconfirmed - kept as raw offsets.
 *
 * NonMatching: the scheduler swaps two of the paired-single loads (f2 and f0)
 * in the ASM block whichever order they are written in.
 */
void fn_8008EA04(register s32 a, register s32 b, register f32 c) {
    u8 *aBytes = (u8 *) a;
    u8 *extraData = *(void **) (aBytes + 0x74);
    s8 idx = (s8) extraData[0x64];
    u8 *bExtraData;

    ((s32 *) (extraData + 0x20))[idx] = b;

    bExtraData = *(void **) ((u8 *) b + 0x74);

#ifdef __MWERKS__ // clang-format off
    {
        register u8 *pExtraData = extraData;
        register u8 *pABytes = aBytes;
        register u8 *pBExtraData = bExtraData;
        ASM {
            psq_l      f3, 0x70(pExtraData), 0, 0
            psq_l      f1, 0x38(pABytes), 0, 0
            psq_l      f2, 0x78(pExtraData), 1, 0
            psq_l      f0, 0x40(pABytes), 1, 0
            ps_madds0  f3, f3, c, f1
            ps_madds0  f2, f2, c, f0
            psq_st     f3, 0x20(pBExtraData), 0, 0
            psq_st     f2, 0x28(pBExtraData), 1, 0
        }
    }
#endif // clang-format on

    idx = (s8) extraData[0x64];
    ((s16 *) (extraData + 0x4c))[idx] = *(s16 *) (bExtraData + 0x1c);
    /* deliberately using the same flat-offset expression shape as the
     * +0x20 store above, matching retail's own D-form addressing */

    extraData[0x64] = extraData[0x64] + 1;
}

/**
 * @note Address: 0x8008EA6C
 * @note Size: 0x108
 * @note Match: 99.0% (fuzzy)
 *
 * Gives `actor` extraData subtype 0x3B and the 0x20 flag, and fills its
 * extra data: `value` (+0x6C), zeroes (+0x68, +0x7C, +0x64), 7 at +0x65 and
 * the two angles in degrees (+0x84 `yaw`, +0x86 `pitch`, both s16). The
 * direction at +0x70 is the third world axis turned by the pitch about X
 * (negated) and then the yaw about Y. Returns `actor`. Real struct names
 * past the offsets used here are unconfirmed - kept as raw offset casts.
 */
Actor *InitActorCode3B(Actor *actor, f32 value, s16 yaw, s16 pitch) {
    Mtx44 yawMtx;
    Mtx44 pitchMtx;
    Mtx44 combined;
    u8 *extra;
    s16 storedPitch;
    s16 storedYaw;

    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_3B);
    extra = (u8 *) actor->extraData;
    actor->flags |= 0x20;
    *(f32 *) (extra + 0x6C) = value;
    *(f32 *) (extra + 0x68) = 0.0f;
    *(f32 *) (extra + 0x68) = 0.0f;
    extra[0x65] = 7;
    extra[0x64] = 0;
    *(f32 *) (extra + 0x7C) = 0.0f;
    *(s16 *) (extra + 0x84) = yaw;
    *(s16 *) (extra + 0x86) = pitch;
    storedPitch = *(s16 *) (extra + 0x86);
    storedYaw = *(s16 *) (extra + 0x84);
    RotXToMtx44(pitchMtx, 3.1415927f * (f32) -storedPitch / 180.0f);
    RotYToMtx44(yawMtx, 3.1415927f * (f32) storedYaw / 180.0f);
    ConcatMtx44(combined, pitchMtx, yawMtx);
    RotatePoint(extra + 0x70, &g_unitAxes[2], combined);
    return actor;
}
