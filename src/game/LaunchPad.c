#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <stddef.h>

#include "game/AirbornePose.h"
#include "game/Actor.h"
#include "game/LaunchPadExtraData.h"
#include "game/BonusBubbleExtraData.h"
#include "game/CameraMatrices.h"
#include "game/BuildSideBasisFromDirection.h"
#include "game/BonusBubble.h"
#include "game/Vec3Math.h"
#include "game/FrogMovement.h"
#include "game/GameState.h"
#include "game/SoundPlayback.h"
#include "game/Mtx44.h"
#include "game/PlainMtx44.h"
#include "game/PsVec.h"
#include "game/ShapeSkinning.h"
#include "game/ModelExtraData.h"
#include "game/Scene.h"
#include "game/KeroVM.h"
#include "game/LaunchPad.h"
#include "game/UnitAxes.h"
#include "game/ActorCode.h"
#include "game/DispatchActorHit.h"
#include "game/MotionSweep.h"
#include "game/ActorEvent.h"
#include "game/SfxIds.h"
#include "game/MathConstants.h"
#include "game/ModelAnim.h"

f32 g_launchPadPitchScale = 15.0f;
f32 g_launchPadAimEaseRange = 2.5f;

static s32 LaunchPadAimAndFire(Scene *scene, Actor *actor, LaunchPadExtraData *ctx);
static s32 LaunchPadCatchPlayer(Scene *scene, Actor *actor, LaunchPadExtraData *ctx);


/**
 * @note Address: 0x8008EA6C
 * @note Size: 0x108
 *
 * Makes `actor` a Launch Pad (ACTOR_CODE_LAUNCH_PAD) with the 0x20 flag, and fills its
 * extra data: `value` (+0x6C), zeroes (+0x68, +0x7C, +0x64), 7 at +0x65 and
 * the two angles in degrees (+0x84 `yaw`, +0x86 `pitch`, both s16). The
 * direction at +0x70 is the third world axis turned by the pitch about X
 * (negated) and then the yaw about Y. Returns `actor`.
 */
Actor *InitLaunchPad(Actor *actor, f32 value, s32 yaw, s32 pitch) {
    Mtx44 yawMtx;
    Mtx44 pitchMtx;
    Mtx44 combined;
    s16 storedPitch;
    s16 storedYaw;
    LaunchPadExtraData *extra;

    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_LAUNCH_PAD);
    extra = actor->extraData;
    actor->flags |= ACTOR_FLAG_NO_FADE;
    extra->radius = value;
    extra->timer = 0.0f;
    extra->timer = 0.0f;
    extra->state = LAUNCH_PAD_STATE_RESET;
    extra->bubbleCount = 0;
    extra->range = 0.0f;
    extra->yaw = yaw;
    extra->pitch = pitch;
    storedPitch = extra->pitch;
    storedYaw = extra->yaw;
    RotXToMtx44(pitchMtx, DEG_TO_RAD(-storedPitch));
    RotYToMtx44(yawMtx, DEG_TO_RAD(storedYaw));
    ConcatMtx44(combined, pitchMtx, yawMtx);
    RotatePoint(&extra->aim, &g_unitAxes[2], combined);
    return actor;
}

/**
 * @note Address: 0x8008EA04
 * @note Size: 0x68
 *
 * Appends `bubble` to the launch pad's `bubbles` list: places the bubble's base
 * at the pad's position plus `offset` along the pad's aim, and records the
 * bubble's point value in `bubbleValues`. Called by the script native
 * OpAddLaunchPadBubble.
 */
void AddLaunchPadBubble(Actor *actor, Actor *bubble, f32 offset) {
    LaunchPadExtraData *extraData = actor->extraData;
    s8 idx = extraData->bubbleCount;
    BonusBubbleExtraData *bExtraData;

    extraData->bubbles[idx] = bubble;

    bExtraData = bubble->extraData;

    ScaleAddVec(&bExtraData->base, &extraData->aim, offset, &actor->pos);

    idx = extraData->bubbleCount;
    extraData->bubbleValues[idx] = bExtraData->points;

    extraData->bubbleCount += 1;
}

/**
 * @note Address: 0x8008E9C0
 * @note Size: 0x44
 *
 * Gives the launch pad a new aim turn distance (`range`) and clears its
 * aim-done flag, with SFX_HOLD_RELEASE.
 */
void SetLaunchPadRange(Actor *pad, f32 range) {
    LaunchPadExtraData *ctx = pad->extraData;

    ctx->flags &= ~LAUNCH_PAD_FLAG_AIM_DONE;
    ctx->range = range;

    PlaySfxAtPositionB(SFX_HOLD_RELEASE, &pad->pos, 40.0f);
}

/**
 * @note Address: 0x8008E708
 * @note Size: 0x2B8
 *
 * The launch pad waiting step (LAUNCH_PAD_STATE_WAITING). When the level player is below the
 * launch pad, not MODEL_REWOUND, in an airborne pose (MOVEMENT_POSE_LAUNCH_LOCKED
 * to MOVEMENT_POSE_HOP_OUT_RISE) and within
 * `radius` of it on the ground, the launch pad takes it: LAUNCH_PAD_EVENT_CATCH runs (kept in
 * `event`), each bubble's extra data is given its value, the player is held
 * (SetMovementPose 8, anim 4 at time 0x2D4), the aim is built from the
 * yaw and pitch, the player is put just under the launch pad along it, and the
 * state becomes 1. Returns 1.
 */
static s32 LaunchPadCatchPlayer(Scene *scene, Actor *actor, LaunchPadExtraData *ctx) {
    Actor *player = g_levelData->player;

    if (player != NULL) {
        ModelExtraData *extra;

        if (g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING) {
            return 1;
        }
        extra = player->extraData;
        if (player->pos.y < actor->pos.y && !(extra->flags & MODEL_REWOUND)) {
            if (IsInAirbornePose(player)) {
                if (SquareDistXZ(&actor->pos, &player->pos) < ctx->radius * ctx->radius) {
                    PlainMtx44 yaw;
                    PlainMtx44 pitch;
                    PlainMtx44 turn;
                    Vec aim;
                    s32 i;
                    s16 yawDeg;
                    s16 pitchDeg;

                    StartActorEventFiber(actor, LAUNCH_PAD_EVENT_CATCH, &ctx->event);
                    for (i = 0; i < ctx->bubbleCount; i++) {
                        ((BonusBubbleExtraData *) ctx->bubbles[i]->extraData)->points = ctx->bubbleValues[i];
                    }
                    SetMovementPose(player, MOVEMENT_POSE_CARRIED);
                    ctx->held = player;
                    SeekAnimChannel(player, FROG_ANIM_JUMP, 0x2D4);
                    pitchDeg = ctx->pitch;
                    yawDeg = ctx->yaw;
                    RotXToMtx44(pitch.m, DEG_TO_RAD(-pitchDeg));
                    RotYToMtx44(yaw.m, DEG_TO_RAD(yawDeg));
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
                    ctx->state = LAUNCH_PAD_STATE_CLOSING;
                    return 1;
                }
            }
        }
    }
    return 1;
}

/* Pops each unpopped bubble whose bottom is at or below `held`. */
static inline void PopLaunchPadBubblesBelow(LaunchPadExtraData *ctx, Actor *held) {
    s32 i;

    for (i = 0; i < ctx->bubbleCount; i++) {
        if (ctx->bubbles[i]->pos.y + ctx->bubbles[i]->extentMin.y <= held->pos.y && IsBonusBubbleUnpopped(ctx->bubbles[i])) {
            HitBonusBubble(ctx->bubbles[i], held, &held->pos);
        }
    }
}

/* Moves on to state `next` with event `event`, the timer restarted. */
static inline void StartLaunchPadStep(Actor *actor, s32 event, LaunchPadExtraData *ctx, s32 next) {
    StartActorEvent(actor, event);
    ctx->timer = 0.0f;
    ctx->state = next;
}

/* Eases the aim in over the last stretch of the range: scales the pitch by how far along it is and
 * builds the pitch and yaw matrices. */
static inline void EaseLaunchPadAim(f32 left, f32 *scale, LaunchPadExtraData *ctx, PlainMtx44 *pitch, PlainMtx44 *yaw) {
    f32 frac = left / g_launchPadAimEaseRange;
    s32 yawDeg;

    if (frac < 0.0f) {
        frac = 0.0f;
    }
    (*scale) = (*scale) * (frac / 2.0f) + 0.5f * (*scale);
    yawDeg = ctx->yaw;
    RotXToMtx44(pitch->m, DEG_TO_RAD((s32) (-ctx->pitch * frac)));
    RotYToMtx44(yaw->m, DEG_TO_RAD(yawDeg));
}

/* Inside the ease range, turns the held actor's basis onto the eased aim direction. */
static inline void AimLaunchPadHeld(LaunchPadExtraData *ctx, f32 *scale, PlainMtx44 *pitch, PlainMtx44 *yaw, PlainMtx44 *turn, Actor *held) {
    f32 left = ctx->range - ctx->dist;

    if (left <= g_launchPadAimEaseRange) {
        EaseLaunchPadAim(left, scale, ctx, pitch, yaw);
        ConcatMtx44(turn->m, pitch->m, yaw->m);
        RotatePoint(&ctx->aim, &g_unitAxes[2], turn->m);
        BuildSideBasisFromDirection((DirectionBasis *) &held->rot[0], &ctx->aim);
    }
}

/**
 * @note Address: 0x8008E380
 * @note Size: 0x388
 *
 * The launch pad firing step (LAUNCH_PAD_STATE_AIM_AND_FIRE). The time counts on. Once the aim is
 * done (flag 8) it waits 0.3f seconds and runs LAUNCH_PAD_EVENT_AIMED. Until then
 * the distance travelled grows from `dist` toward `range` as the held actor
 * is moved along `aim`; while it still has range to go the aim is turned (an
 * eased fraction of the yaw and the pitch, as a rotation about X then Y)
 * and the held actor basis follows it. When the range is covered the
 * held actor is launched along `aim` by LaunchFrogAlong with a speed and
 * angle worked out from the aim, its bubbles' launch angle is set from the
 * pitch, LAUNCH_PAD_EVENT_FIRE runs and the launch pad goes to LAUNCH_PAD_STATE_LET_GO. Each bubble that is level
 * with the held actor and has a zero counter byte hits it (HitBonusBubble).
 * Returns 0.
 */
static s32 LaunchPadAimAndFire(Scene *scene, Actor *actor, LaunchPadExtraData *ctx) {
    PlainMtx44 yaw;
    PlainMtx44 pitch;
    PlainMtx44 turn;
    Vec fire;
    Vec step;
    f32 scale = g_launchPadPitchScale;
    Actor *held;

    ctx->timer += scene->frameDt;
    held = ctx->held;
    if (ctx->flags & LAUNCH_PAD_FLAG_AIM_DONE) {
        if (ctx->timer >= 0.3f && (actor->flags & ACTOR_FLAG_HAS_EVENT)) {
            StartKeroEvent(g_scene->vm, actor->eventIndex, KERO_VALUE_FROM_PTR(actor), LAUNCH_PAD_EVENT_AIMED);
        }
    } else {
        AimLaunchPadHeld(ctx, &scale, &pitch, &yaw, &turn, held);
        if (ctx->dist >= ctx->range) {
            f32 factor = scale / 2.0f;
            f32 dot = DotVec(&ctx->aim, &g_unitAxes[1]);
            f32 length;

            fire.x = ctx->aim.x;
            fire.y = 0.0f;
            fire.z = ctx->aim.z;
            length = factor * ComputeDistance3D(&fire.x);
            NormalizeVec3(&fire);
            LaunchFrogAlong(held, &fire, 1.5f * length, -(factor * dot));
            ((ModelExtraData *) held->extraData)->sweep->angle = DEG_TO_RAD(-ctx->pitch);
            StartLaunchPadStep(actor, LAUNCH_PAD_EVENT_FIRE, ctx, LAUNCH_PAD_STATE_LET_GO);
            return 0;
        }
    }
    ScaleAddVec(&held->pos, &ctx->aim, scale * scene->frameDt, &held->pos);
    SubVec(&step, &held->pos, &actor->pos);
    ctx->dist = ComputeDistance3D(&step.x);
    PopLaunchPadBubblesBelow(ctx, held);
    return 0;
}

/* Hides each of the launch pad's bubbles (flags 0x20000040). */
static inline void HideLaunchPadBubbles(Actor *actor) {
    s32 i;
    LaunchPadExtraData *self = actor->extraData;

    for (i = 0; i < self->bubbleCount; i++) {
        self->bubbles[i]->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
    }
}

/* TickLaunchPad, LAUNCH_PAD_STATE_CLOSING. */
static inline void TickLaunchPadClosing(Scene *scene, Actor *actor, LaunchPadExtraData *ctx) {
    if (!(actor->flags & ACTOR_FLAG_HAS_EVENT) || (ctx->event->waitFlags & KERO_WAIT_ENDED)) {
        ctx->timer += scene->frameDt;
        if (ctx->timer >= 0.1f * ctx->bubbleIndex && ctx->bubbleIndex < ctx->timer / 0.1f) {
            if (ctx->bubbleIndex == 0) {
                PlaySfxAtPositionB(SFX_LAUNCH_PAD_BUBBLES_START, &ctx->bubbles[ctx->bubbleIndex]->pos, 30.0f);
            }
            ResetBonusBubble(ctx->bubbles[ctx->bubbleIndex]);
            ctx->bubbleIndex += 1;
        }
        if (ctx->bubbleIndex >= ctx->bubbleCount) {
            ctx->timer = 0.0f;
            ctx->state = LAUNCH_PAD_STATE_SEQUENCE;
        }
    }
}

/* TickLaunchPad, LAUNCH_PAD_STATE_SEQUENCE. */
static inline void TickLaunchPadSequence(Scene *scene, Actor *actor, LaunchPadExtraData *ctx) {
    ctx->timer += scene->frameDt;
    if (1.0f < ctx->timer && !(ctx->flags & LAUNCH_PAD_FLAG_EVENT_1_RAN)) {
        StartActorEvent(actor, LAUNCH_PAD_EVENT_SEQUENCE_1S);
        ctx->flags |= LAUNCH_PAD_FLAG_EVENT_1_RAN;
    } else if (2.0f < ctx->timer && !(ctx->flags & LAUNCH_PAD_FLAG_EVENT_2_RAN)) {
        StartActorEvent(actor, LAUNCH_PAD_EVENT_SEQUENCE_2S);
        ctx->flags |= LAUNCH_PAD_FLAG_EVENT_2_RAN;
    } else if (3.0f < ctx->timer && !(ctx->flags & LAUNCH_PAD_FLAG_EVENT_3_RAN)) {
        StartActorEvent(actor, LAUNCH_PAD_EVENT_SEQUENCE_3S);
        ctx->flags |= LAUNCH_PAD_FLAG_EVENT_3_RAN;
    } else if (4.0f < ctx->timer) {
        StartActorEvent(actor, LAUNCH_PAD_EVENT_SEQUENCE_END);
        PlaySfxAtPositionB(SFX_LAUNCH_PAD_FINISH, &actor->pos, 20.0f);
        ctx->timer = 0.0f;
        ctx->state = LAUNCH_PAD_STATE_LOAD;
    }
}

/* TickLaunchPad, LAUNCH_PAD_STATE_LOAD. */
static inline void TickLaunchPadLoad(Scene *scene, Actor *actor, LaunchPadExtraData *ctx) {
    Actor *held = ctx->held;

    StartActorEvent(actor, LAUNCH_PAD_EVENT_LOAD);
    ctx->dist = 0.0f;
    PlaySfxAtPositionB(SFX_HIT_BOMB_LAUNCH_PAD_UFO, &actor->pos, 40.0f);
    held->pos = actor->pos;
    ctx->timer = 0.0f;
    ctx->state = LAUNCH_PAD_STATE_AIM_AND_FIRE;
}

/* TickLaunchPad, LAUNCH_PAD_STATE_LET_GO. */
static inline void TickLaunchPadLetGo(Scene *scene, Actor *actor, LaunchPadExtraData *ctx) {
    ctx->timer += scene->frameDt;
    if (ctx->timer >= 0.3f) {
        ctx->held = NULL;
        ctx->timer = 0.0f;
        ctx->state = LAUNCH_PAD_STATE_WAIT_PLAYER_GONE;
    }
}

/* TickLaunchPad, LAUNCH_PAD_STATE_WAIT_PLAYER_GONE. */
static inline void TickLaunchPadWaitPlayerGone(Scene *scene, Actor *actor, LaunchPadExtraData *ctx) {
    if (g_levelData->player == NULL) {
        StartLaunchPadStep(actor, LAUNCH_PAD_EVENT_RESET, ctx, LAUNCH_PAD_STATE_RESET);
    }
}

/* TickLaunchPad, LAUNCH_PAD_STATE_RESET. */
static inline void TickLaunchPadReset(Scene *scene, Actor *actor, LaunchPadExtraData *ctx) {
    ctx->timer = 0.0f;
    ctx->event = NULL;
    ctx->flags &= ~(LAUNCH_PAD_FLAG_EVENT_1_RAN | LAUNCH_PAD_FLAG_EVENT_2_RAN | LAUNCH_PAD_FLAG_EVENT_3_RAN);
    ctx->flags |= LAUNCH_PAD_FLAG_AIM_DONE;
    ctx->bubbleIndex = 0;
    ctx->timer = 0.0f;
    ctx->state = LAUNCH_PAD_STATE_WAITING;
    HideLaunchPadBubbles(actor);
}

/**
 * @note Address: 0x8008DF74
 * @note Size: 0x40C
 *
 * Per-frame update of a Launch Pad (ACTOR_CODE_LAUNCH_PAD), which takes the frog and
 * fires it. The state picks the step. WAITING waits for the player
 * (LaunchPadCatchPlayer). CLOSING closes the launch pad bubbles one after
 * another at 0.1f seconds apart (a sound and the bubble counter reset for the
 * first) and goes to SEQUENCE when all are done, waiting for the event
 * started on taking hold to finish first. SEQUENCE runs
 * LAUNCH_PAD_EVENT_SEQUENCE_1S to _3S at three times, then _SEQUENCE_END and
 * a sound and goes to LOAD. LOAD runs LAUNCH_PAD_EVENT_LOAD, puts the held
 * player on the launch pad, plays a sound and goes to AIM_AND_FIRE
 * (LaunchPadAimAndFire). LET_GO waits 0.3f seconds, drops the player and goes
 * to WAIT_PLAYER_GONE, which waits for the player to be gone, runs
 * LAUNCH_PAD_EVENT_RESET and goes to RESET. RESET resets the launch pad, sets
 * the bubbles flag 0x20000040 and goes back to WAITING.
 */
void TickLaunchPad(Scene *scene, Actor *actor) {
    LaunchPadExtraData *ctx = actor->extraData;

    switch (ctx->state) {
    case LAUNCH_PAD_STATE_WAITING:
        LaunchPadCatchPlayer(scene, actor, ctx);
        break;
    case LAUNCH_PAD_STATE_CLOSING:
        TickLaunchPadClosing(scene, actor, ctx);
        break;
    case LAUNCH_PAD_STATE_SEQUENCE:
        TickLaunchPadSequence(scene, actor, ctx);
        break;
    case LAUNCH_PAD_STATE_LOAD:
        TickLaunchPadLoad(scene, actor, ctx);
        break;
    case LAUNCH_PAD_STATE_AIM_AND_FIRE:
        LaunchPadAimAndFire(scene, actor, ctx);
        break;
    case LAUNCH_PAD_STATE_LET_GO:
        TickLaunchPadLetGo(scene, actor, ctx);
        break;
    case LAUNCH_PAD_STATE_WAIT_PLAYER_GONE:
        TickLaunchPadWaitPlayerGone(scene, actor, ctx);
        break;
    case LAUNCH_PAD_STATE_RESET:
        TickLaunchPadReset(scene, actor, ctx);
        break;
    }
}
