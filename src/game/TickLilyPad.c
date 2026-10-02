#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/ActorCode.h"
#include "game/ActorStateContext.h"
#include "game/ActorTick.h"
#include "game/AllocActor.h"
#include "game/AllocParticleTask.h"
#include "game/ChainedField.h"
#include "game/LilyPadState.h"
#include "game/FastSqrt.h"
#include "game/GameState.h"
#include "game/InitActorSubStateType3.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/LaunchFromLilyPad.h"
#include "game/MTRandom.h"
#include "game/RenderSlotAnim.h"
#include "game/RenderSlotExtraData.h"
#include "game/ResetWalkerForLaunch.h"
#include "game/Scene.h"
#include "game/SharedConstants.h"
#include "game/SinCosPoly.h"
#include "game/SpawnPositionedEmitter.h"
#include "game/StartActorEvent.h"
#include "game/TickLilyPad.h"
#include "game/TickLilyPadSpiral.h"
#include "game/BindActorEventRecord.h"

/**
 * @note Address: 0x800512D0
 * @note Size: 0x554
 * @note Match: 93.28% (fuzzy)
 *
 * Per-frame update of a lily pad, which works like a see-saw: the frog lands
 * on one end and is flung from it (ACTOR_CODE_LILY_PAD). Its state
 * (LilyPadState.mode) runs: wait for the frog to land on it while armed (the
 * frog's pose 7), start an effect emitter and take hold of the frog (pose 8);
 * settle the frog onto the pad and turn it tangent to the pad's orbit; tilt the
 * pad forward with the frog on it (the visible cue that the launch is coming)
 * until the frog is at the pad's height; the turn around the pad
 * (TickLilyPadSpiral); the launch (LaunchFromLilyPad); and a short cooldown
 * that ends with the pad's last event. The arming flag is cleared
 * every frame, and the frog is kept held while the pad has it. Returns 0.
 */
s32 TickLilyPad(ActorTick *tick, Actor *actor) {
    LilyPadExtraData *extra = actor->extraData;
    LilyPadState *state = &extra->state;
    Actor *player;
    Actor *marker;
    Actor *carrier;
    RenderSlotExtraData *playerExtra;
    f32 limit;
    f32 turn;
    f32 sine;
    f32 cosine;

    if (state->paused == 0) {
        switch (state->mode) {
        case LILY_PAD_WAIT:
            player = g_levelData->player;
            if (player != NULL && !(g_levelData->flags & 0x820) && state->armed != 0) {
                playerExtra = player->extraData;
                if (playerExtra->pose == 7) {
                    marker = SpawnPositionedEmitter(actor, player->pos.x - actor->pos.x, lbl_8029D924, player->pos.z - actor->pos.z);
                    marker->flags &= 0xDFFFFFBF;
                    marker->flags |= 0x100000;
                    carrier = AllocActor(5, (u32) marker, -1);
                    carrier->particleItems[0] = AllocParticleTask(carrier, 2, 0x200, &marker->pos, marker);
                    carrier->flags &= 0xDFFFFFBF;
                    carrier->flags |= 0x100000;
                    InitActorSubStateType3(marker, kFadeOne, SetChainedFieldFlag3, IsChainedFieldClear3);
                    if ((s32) state->courseGroup == 1) {
                        PlaySfxAtPositionB(0x14E, &actor->pos, lbl_8029D92C);
                    }
                    playerExtra->pose = 8;
                    state->mode = LILY_PAD_SETTLE;
                    state->launched = 1;
                }
            }
            break;
        case LILY_PAD_SETTLE:
            player = g_levelData->player;
            limit = actor->pos.y - lbl_8029D930;
            if (player->pos.y <= limit) {
                f32 dz = actor->pos.z - player->pos.z;
                f32 dx = actor->pos.x - player->pos.x;
                f32 inv;

                player->pos.y = limit;
                inv = FastInvSqrt(dx * dx + dz * dz);
                dx = dx * inv;
                dz = dz * inv;
                state->dirX = dx;
                state->dirZ = dz;
                state->radius = state->orbitRadius;
                state->progress = kFadeZero;
                state->spinAngle = kFadeZero;
                player->pos.x = dx * state->orbitRadius + actor->pos.x;
                player->pos.z = dz * state->orbitRadius + actor->pos.z;
                /* The frog is turned a quarter turn from the direction to the pad: its
                 * first basis row becomes the tangent of the orbit. */
                player->rot[0].x = dz;
                player->rot[0].y = kFadeZero;
                player->rot[0].z = -dx;
                player->rot[1].x = -dx;
                player->rot[1].y = kFadeZero;
                player->rot[1].z = -dz;
                player->rot[2].x = kFadeZero;
                player->rot[2].y = kFadeOne;
                player->rot[2].z = kFadeZero;
                state->mode = LILY_PAD_TILT;
            } else {
                player->pos.y = player->pos.y - tick->dt;
            }
            break;
        case LILY_PAD_TILT:
            player = g_levelData->player;
            turn = lbl_8029D934 * tick->dt;
            if (player->pos.y >= actor->pos.y - lbl_8029D938) {
                player->pos.y = actor->pos.y;
                state->startY = player->pos.y;
                marker = SpawnPositionedEmitter(actor, player->pos.x - actor->pos.x, lbl_8029D924, player->pos.z - actor->pos.z);
                marker->flags &= 0xDFFFFFBF;
                marker->flags |= 0x100000;
                carrier = AllocActor(5, (u32) marker, -1);
                carrier->particleItems[0] = AllocParticleTask(carrier, 4, 0x200, &marker->pos, marker);
                carrier->flags &= 0xDFFFFFBF;
                carrier->flags |= 0x100000;
                state->follower = marker;
                state->mode = LILY_PAD_SPIRAL;
                SwitchAnimChannel(player, 0x10);
                switch ((s32) state->courseGroup) {
                case 1:
                    PlaySfxAtPositionB(0xFA, &actor->pos, lbl_8029D92C);
                    break;
                case 2:
                    PlaySfxAtPositionB(0xE8, &actor->pos, lbl_8029D92C);
                    break;
                case 3:
                    PlaySfxAtPositionB(0xDC, &actor->pos, lbl_8029D92C);
                    break;
                default:
                    PlaySfxAtPositionB(0x11A, &actor->pos, lbl_8029D92C);
                    break;
                }
                BindActorEventRecord(g_scene->eventRecords, state->eventIndex, actor, (void *) 1);
            } else {
                f32 x = state->dirX;
                f32 z = state->dirZ;

                SinCosPoly(&sine, &cosine, turn);
                state->dirX = x * cosine + z * sine;
                state->dirZ = z * cosine - x * sine;
                player->pos.x = state->dirX * state->orbitRadius + actor->pos.x;
                player->pos.z = state->dirZ * state->orbitRadius + actor->pos.z;
                player->pos.y = kFadeJitterScale * (actor->pos.y - player->pos.y) + player->pos.y;
            }
            break;
        case LILY_PAD_SPIRAL:
            TickLilyPadSpiral(tick, actor, state);
            break;
        case LILY_PAD_LAUNCH:
            LaunchFromLilyPad(tick, actor, state);
            break;
        case LILY_PAD_COOLDOWN:
            state->timer = state->timer - tick->dt;
            if (g_levelData->player == NULL || state->timer < kFadeZero) {
                state->mode = LILY_PAD_WAIT;
                BindActorEventRecord(g_scene->eventRecords, state->eventIndex, actor, (void *) 3);
            }
            break;
        }
    }
    state->armed = 0;
    if (state->launched != 0) {
        ((RenderSlotExtraData *) g_levelData->player->extraData)->pose = 8;
    }
    return 0;
}

/**
 * @note Address: 0x80051824
 * @note Size: 0x368
 * @note Match: 90.17% (fuzzy)
 *
 * The launch step of the pad: puts the frog on the pad (a little above it) and
 * flings it toward the target. The throw direction is the flat direction to
 * the target turned by a random share of aimSpread, its speed and angle the
 * pad's own plus random shares of speedSpread and angleSpread. Then it plays
 * the course group's sound, starts a launch emitter at the pad, hands the
 * orbit emitter (if any) its clearing hooks and sets the cooldown going.
 */
void LaunchFromLilyPad(ActorTick *tick, Actor *actor, LilyPadState *state) {
    Actor *pad = state->pad;
    Actor *player = g_levelData->player;
    CarriedPart *part = ((RenderSlotExtraData *) player->extraData)->part;
    Actor *marker;
    Actor *carrier;
    f32 dx;
    f32 dz;
    f32 inv;
    f32 cosine;
    f32 sine;
    f32 speedExtra;
    f32 angleRandom;

    player->pos = pad->pos;
    player->pos.y = player->pos.y + lbl_8029D930;
    dz = state->targetZ - player->pos.z;
    dx = state->targetX - player->pos.x;
    inv = FastInvSqrt(dz * dz + dx * dx);
    dx = dx * inv;
    dz = dz * inv;
    SinCosPoly(&sine, &cosine, (state->aimSpread / lbl_8029D93C) * (f32) ((MTRandom() & 0x7FFF) - 0x4000));
    part->dropPoint.x = dx * cosine - dz * sine;
    part->dropPoint.y = kFadeZero;
    part->dropPoint.z = dz * cosine + dx * sine;
    speedExtra = (state->speedSpread / lbl_8029D93C) * (f32) ((MTRandom() & 0x7FFF) - 0x4000);
    angleRandom = (f32) ((MTRandom() & 0x7FFF) - 0x4000);
    ResetWalkerForLaunch(player, 0, state->launchSpeed + speedExtra, state->launchAngle + state->angleSpread / lbl_8029D93C * angleRandom);
    state->launched = 0;
    switch ((s32) state->courseGroup) {
    case 1:
        PlaySfxAtPositionB(0xFB, &pad->pos, lbl_8029D92C);
        break;
    case 2:
        PlaySfxAtPositionB(0xE9, &pad->pos, lbl_8029D92C);
        break;
    case 3:
        PlaySfxAtPositionB(0xDD, &pad->pos, lbl_8029D92C);
        break;
    default:
        PlaySfxAtPositionB(0x11B, &pad->pos, lbl_8029D92C);
        break;
    }
    marker = SpawnPositionedEmitter(pad, player->pos.x - pad->pos.x, lbl_8029D924, player->pos.z - pad->pos.z);
    marker->flags &= 0xDFFFFFBF;
    marker->flags |= 0x100000;
    carrier = AllocActor(5, (u32) marker, -1);
    carrier->particleItems[0] = AllocParticleTask(carrier, 3, 0x200, &marker->pos, marker);
    carrier->flags &= 0xDFFFFFBF;
    carrier->flags |= 0x100000;
    InitActorSubStateType3(marker, kFadeOne, SetChainedFieldFlag2, IsChainedFieldClear2);
    if (state->follower != NULL) {
        InitActorSubStateType3(state->follower, kFadeOne, SetChainedFieldFlag, IsChainedFieldClear);
        state->follower = NULL;
    }
    state->timer = lbl_8029D940;
    state->mode = LILY_PAD_COOLDOWN;
}
