#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/LaunchPadExtraData.h"
#include "game/BonusBubbleExtraData.h"
#include "game/ActorStateContext.h"
#include "game/CameraMatrices.h"
#include "game/BuildSideBasisFromDirection.h"
#include "game/BillboardNumberActor.h"
#include "game/Vec3Math.h"
#include "game/ActorMovement.h"
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/NowLoadingState.h"
#include "game/SfxEmitters.h"
#include "game/MtxRowConcat.h"
#include "game/PlainMtx44.h"
#include "game/PsVec.h"
#include "game/ShapeSkinning.h"
#include "game/RenderSlotExtraData.h"
#include "game/RotatePoint.h"
#include "game/Scene.h"
#include "game/SharedConstants.h"
#include "game/BlizzardMonster.h"
#include "game/KeroVM.h"
#include "game/LaunchPad.h"
#include "game/UnitAxes.h"

#include "game/ActorCode.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"

f32 g_launchPadPitchScale = 15.0f;
f32 g_launchPadAimEaseRange = 2.5f;

static s32 LaunchPadAimAndFire(Scene *scene, Actor *actor, LaunchPadExtraData *ctx);
static s32 LaunchPadCatchPlayer(Scene *scene, Actor *actor, LaunchPadExtraData *ctx);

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
 * @note Address: 0x8008EA6C
 * @note Size: 0x108
 * @note Match: 100%
 *
 * Makes `actor` a Launch Pad (code 0x3B) with the 0x20 flag, and fills its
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
    actor->flags |= 0x20;
    extra->radius = value;
    extra->timer = 0.0f;
    extra->timer = 0.0f;
    extra->state = 7;
    extra->partCount = 0;
    extra->range = 0.0f;
    extra->yaw = yaw;
    extra->pitch = pitch;
    storedPitch = extra->pitch;
    storedYaw = extra->yaw;
    RotXToMtx44(pitchMtx, 3.1415927f * (f32) -storedPitch / 180.0f);
    RotYToMtx44(yawMtx, 3.1415927f * (f32) storedYaw / 180.0f);
    ConcatMtx44(combined, pitchMtx, yawMtx);
    RotatePoint(&extra->aim, &g_unitAxes[2], combined);
    return actor;
}

/**
 * @note Address: 0x8008EA04
 * @note Size: 0x68
 * @note Match: 100%
 *
 * Blends `a`'s own extraData substruct's own +0x70/+0x78 paired-float fields
 * with `a`'s own +0x38/+0x40 fields, scaled by `c` and added (`entry->0x70 *
 * c + a->0x38`, `entry->0x78 * c + a->0x40`, paired- single throughout),
 * storing the results into `b`'s own extraData substruct's own +0x20/+0x28
 * fields. Also stores `b` (the raw int value) at `a`'s own extraData `+ idx*4
 * + 0x20`, and copies a halfword from `b`'s own extraData+0x1c into `a`'s own
 * extraData `+ idx*2 + 0x4c` (idx is a running signed-byte counter at `a`'s
 * own extraData+0x64, incremented at the end). Was previously unclaimed,
 * address-contiguous right after this file's own function; confirmed 1 real
 * caller (game/ KeroNatives_8002C040.c's OpAddLaunchPadPart).
 */
void AddLaunchPadPart(register s32 a, register s32 b, register f32 c) {
    Actor *aBytes = (Actor *) a;
    LaunchPadExtraData *extraData = aBytes->extraData;
    s8 idx = extraData->partCount;
    BonusBubbleExtraData *bExtraData;

    extraData->parts[idx] = (Actor *) b;

    bExtraData = ((Actor *) b)->extraData;

    ScaleAddVec(&bExtraData->base, &extraData->aim, c, &aBytes->pos);

    idx = extraData->partCount;
    extraData->partValues[idx] = bExtraData->points;

    extraData->partCount += 1;
}

/**
 * @note Address: 0x8008E9C0
 * @note Size: 0x44
 * @note Match: 100%
 *
 * Gives the launch pad a new aim turn distance (`range`) and clears its
 * aim-done flag, with a sound (0x160).
 */
void SetLaunchPadRange(Actor *pad, f32 range) {
    LaunchPadExtraData *ctx = pad->extraData;

    ctx->flags &= ~0x8;
    ctx->range = range;

    PlaySfxAtPositionB(0x160, &pad->pos, 40.0f);
}

/* The squared ground-plane (XZ) distance between `a` and `b`. */
static inline f32 DistSqXZ(Vec *a, Vec *b) {
    f32 dx = a->x - b->x;
    f32 dz = a->z - b->z;

    return dz * dz + dx * dx;
}

/**
 * @note Address: 0x8008E708
 * @note Size: 0x2B8
 *
 * The launch pad waiting step (state 0). When the level player is below the
 * launch pad, not in state 0x80, in an airborne pose (9 to 0x15) and within
 * `radius` of it on the ground, the launch pad takes it: event 0 runs (kept in
 * `event`), each part extra data is given its value, the player is held
 * (SetMovementPose 8, anim 4 at time 0x2D4), the aim is built from the
 * yaw and pitch, the player is put just under the launch pad along it, and the
 * state becomes 1. Returns 1.
 *
 * NonMatching: FPR numbering in the distance test; retail subtracts and
 * squares x in the register it loaded the launch pad's x into.
 * @note Match: 99.83% (fuzzy) 5 (objcmp) 5 (rawdiff)
 */
static s32 LaunchPadCatchPlayer(Scene *scene, Actor *actor, LaunchPadExtraData *ctx) {
    Actor *player = g_levelData->player;

    if (player != NULL) {
        RenderSlotExtraData *extra;

        if (g_levelData->flags & 0x820) {
            return 1;
        }
        extra = player->extraData;
        if (player->pos.y < actor->pos.y && !(extra->flags & 0x80)) {
            if (IsInAirbornePose(player)) {
                if (DistSqXZ(&actor->pos, &player->pos) < ctx->radius * ctx->radius) {
                    PlainMtx44 yaw;
                    PlainMtx44 pitch;
                    PlainMtx44 turn;
                    Vec aim;
                    s32 i;
                    s16 yawDeg;
                    s16 pitchDeg;

                    if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                        ctx->event = StartKeroEvent(g_scene->vm, actor->eventIndex, actor, 0);
                    }
                    for (i = 0; i < ctx->partCount; i++) {
                        ((BonusBubbleExtraData *) ctx->parts[i]->extraData)->points = ctx->partValues[i];
                    }
                    SetMovementPose(player, 8);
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

/* Pops each unpopped part bubble whose bottom is at or below `held`. */
static inline void PopLaunchPadPartsBelow(LaunchPadExtraData *ctx, Actor *held) {
    s32 i;

    for (i = 0; i < ctx->partCount; i++) {
        if (ctx->parts[i]->pos.y + ctx->parts[i]->extentMin.y <= held->pos.y && IsBonusBubbleUnpopped(ctx->parts[i])) {
            HitBonusBubble(ctx->parts[i], held, &held->pos);
        }
    }
}

/**
 * @note Address: 0x8008E380
 * @note Size: 0x388
 *
 * The launch pad firing step (state 4). The time counts on. Once the aim is
 * done (flag 8) it waits 0.3f seconds and runs event 6. Until then
 * the distance travelled grows from `dist` toward `range` as the held actor
 * is moved along `aim`; while it still has range to go the aim is turned (an
 * eased fraction of the yaw and the pitch, as a rotation about X then Y)
 * and the held actor basis follows it. When the range is covered the
 * held actor is launched along `aim` by StartWalkerLaunch with a speed and
 * angle worked out from the aim, its part launch angle is set from the
 * pitch, event 7 runs and the launch pad goes to state 5. Each part that is level
 * with the held actor and has a zero counter byte hits it (HitBonusBubble).
 * Returns 0.
 *
 * NonMatching: register numbering only (the parts cursor of the pop loop).
 * @note Match: 99.89% (fuzzy) 4 (objcmp) 4 (rawdiff)
 */
static s32 LaunchPadAimAndFire(Scene *scene, Actor *actor, LaunchPadExtraData *ctx) {
    PlainMtx44 yaw;
    PlainMtx44 pitch;
    PlainMtx44 turn;
    Vec fire;
    Vec step;
    f32 scale = g_launchPadPitchScale;
    Actor *held;
    s32 i;

    ctx->timer += scene->frameDt;
    held = ctx->held;
    if (ctx->flags & 8) {
        if (ctx->timer >= 0.3f && (actor->flags & ACTOR_FLAG_HAS_EVENT)) {
            StartKeroEvent(g_scene->vm, actor->eventIndex, actor, 6);
        }
    } else {
        f32 left = ctx->range - ctx->dist;

        if (left <= g_launchPadAimEaseRange) {
            f32 frac = left / g_launchPadAimEaseRange;
            s32 yawDeg;

            if (frac < 0.0f) {
                frac = 0.0f;
            }
            scale = scale * (frac / 2.0f) + 0.5f * scale;
            yawDeg = ctx->yaw;
            RotXToMtx44(pitch.m, 3.1415927f * (f32) (s32) ((f32) -ctx->pitch * frac) / 180.0f);
            RotYToMtx44(yaw.m, 3.1415927f * (f32) yawDeg / 180.0f);
            ConcatMtx44(turn.m, pitch.m, yaw.m);
            RotatePoint(&ctx->aim, &g_unitAxes[2], turn.m);
            BuildSideBasisFromDirection((DirectionBasis *) &held->rot[0], &ctx->aim);
        }
        if (ctx->dist >= ctx->range) {
            f32 factor = scale / 2.0f;
            f32 dot = DotVec(&ctx->aim, &g_unitAxes[1]);
            f32 length;

            fire.x = ctx->aim.x;
            fire.y = 0.0f;
            fire.z = ctx->aim.z;
            length = factor * ComputeDistance3D(&fire.x);
            NormalizeVec3(&fire);
            StartWalkerLaunch(held, &fire, 1.5f * length, -(factor * dot));
            ((RenderSlotExtraData *) held->extraData)->sweep->angle = 3.1415927f * (f32) -ctx->pitch / 180.0f;
            if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                StartKeroEvent(g_scene->vm, actor->eventIndex, actor, 7);
            }
            ctx->timer = 0.0f;
            ctx->state = 5;
            return 0;
        }
    }
    ScaleAddVec(&held->pos, &ctx->aim, scale * scene->frameDt, &held->pos);
    SubVec(&step, &held->pos, &actor->pos);
    ctx->dist = ComputeDistance3D(&step.x);
    PopLaunchPadPartsBelow(ctx, held);
    return 0;
}

/* Hides each of the launch pad's parts (flags 0x20000040). */
static inline void HideLaunchPadParts(Actor *actor) {
    s32 i;
    LaunchPadExtraData *self = actor->extraData;

    for (i = 0; i < self->partCount; i++) {
        self->parts[i]->flags |= 0x20000040;
    }
}

/**
 * @note Address: 0x8008DF74
 * @note Size: 0x40C
 * @note Match: 100%
 *
 * Per-frame update of a Launch Pad (code 0x3B), which takes the frog and
 * fires it. The state byte picks the step. 0 waits for the player
 * (LaunchPadCatchPlayer). 1 closes the launch pad parts one after another at
 * 0.1f seconds apart (a sound and the part counter reset for the
 * first) and goes to 2 when all are done, waiting for the event started on
 * taking hold to finish first. 2 runs events 1 to 3 at three times, then event
 * 4 and a sound and goes to 3. 3 runs event 5, puts the held player on the
 * launch pad, plays a sound and goes to 4 (LaunchPadAimAndFire). 5 waits
 * 0.3f seconds, drops the player and goes to 6; 6 waits for the
 * player to be gone, runs event 8 and goes to 7; 7 resets the launch pad, sets the
 * parts flag 0x20000040 and goes back to 0.
 */
void TickLaunchPad(Scene *scene, Actor *actor) {
    LaunchPadExtraData *ctx = actor->extraData;

    switch (ctx->state) {
    case 0:
        LaunchPadCatchPlayer(scene, actor, ctx);
        break;
    case 1:
        if (!(actor->flags & ACTOR_FLAG_HAS_EVENT) || (ctx->event->waitFlags & 0x80)) {
            ctx->timer += scene->frameDt;
            if (ctx->timer >= 0.1f * (f32) ctx->partIndex && (f32) ctx->partIndex < ctx->timer / 0.1f) {
                if (ctx->partIndex == 0) {
                    PlaySfxAtPositionB(0x115, &ctx->parts[ctx->partIndex]->pos, 30.0f);
                }
                ResetBonusBubble(ctx->parts[ctx->partIndex]);
                ctx->partIndex += 1;
            }
            if (ctx->partIndex >= ctx->partCount) {
                ctx->timer = 0.0f;
                ctx->state = 2;
            }
        }
        break;
    case 2:
        ctx->timer += scene->frameDt;
        if (1.0f < ctx->timer && !(ctx->flags & 1)) {
            if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                StartKeroEvent(g_scene->vm, actor->eventIndex, actor, 1);
            }
            ctx->flags |= 1;
        } else if (2.0f < ctx->timer && !(ctx->flags & 2)) {
            if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                StartKeroEvent(g_scene->vm, actor->eventIndex, actor, 2);
            }
            ctx->flags |= 2;
        } else if (3.0f < ctx->timer && !(ctx->flags & 4)) {
            if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                StartKeroEvent(g_scene->vm, actor->eventIndex, actor, 3);
            }
            ctx->flags |= 4;
        } else if (4.0f < ctx->timer) {
            if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                StartKeroEvent(g_scene->vm, actor->eventIndex, actor, 4);
            }
            PlaySfxAtPositionB(0x114, &actor->pos, 20.0f);
            ctx->timer = 0.0f;
            ctx->state = 3;
        }
        break;
    case 3: {
        Actor *held = ctx->held;

        if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
            StartKeroEvent(g_scene->vm, actor->eventIndex, actor, 5);
        }
        ctx->dist = 0.0f;
        PlaySfxAtPositionB(0x15E, &actor->pos, 40.0f);
        held->pos = actor->pos;
        ctx->timer = 0.0f;
        ctx->state = 4;
        break;
    }
    case 4:
        LaunchPadAimAndFire(scene, actor, ctx);
        break;
    case 5:
        ctx->timer += scene->frameDt;
        if (ctx->timer >= 0.3f) {
            ctx->held = NULL;
            ctx->timer = 0.0f;
            ctx->state = 6;
        }
        break;
    case 6:
        if (g_levelData->player == NULL) {
            if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                StartKeroEvent(g_scene->vm, actor->eventIndex, actor, 8);
            }
            ctx->timer = 0.0f;
            ctx->state = 7;
        }
        break;
    case 7:
        ctx->timer = 0.0f;
        ctx->event = NULL;
        ctx->flags &= 0xFFF8;
        ctx->flags |= 8;
        ctx->partIndex = 0;
        ctx->timer = 0.0f;
        ctx->state = 0;
        HideLaunchPadParts(actor);
        break;
    }
}
