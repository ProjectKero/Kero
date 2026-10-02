#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/ActorCode.h"
#include "game/ActorStateContext.h"
#include "game/ActorTick.h"
#include "game/AllocActor.h"
#include "game/AllocParticleTask.h"
#include "game/ChainedField.h"
#include "game/FadeOrbitExtraData.h"
#include "game/FastSqrt.h"
#include "game/GameState.h"
#include "game/InitActorSubStateType3.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/LaunchFromOrbit.h"
#include "game/MTRandom.h"
#include "game/RenderSlotAnim.h"
#include "game/RenderSlotExtraData.h"
#include "game/ResetWalkerForLaunch.h"
#include "game/Scene.h"
#include "game/SharedConstants.h"
#include "game/SinCosPoly.h"
#include "game/SpawnPositionedEmitter.h"
#include "game/StartActorEvent.h"
#include "game/TickActorCode12.h"
#include "game/TickFadeInOrbitEffect.h"
#include "game/fn_80134C74.h"

/**
 * @note Address: 0x800512D0
 * @note Size: 0x554
 * @note Match: 93.28% (fuzzy)
 *
 * Per-frame update of the pad that spins the frog around itself and flings it
 * to a target (ACTOR_CODE_12). Its state (FadeOrbitExtraData.mode) runs:
 * wait for the frog to land on it while armed (the frog's pose 7), start an
 * orbit emitter and take hold of the frog (pose 8); sink the frog to the
 * pad's height and set its orbit going; turn the frog around the pad, easing
 * it to the pad's level, until it gets there and the fade-in begins; the
 * fade-in (TickFadeInOrbitEffect); the launch (LaunchFromOrbit); and a short
 * cooldown that ends with the pad's last event. The arming flag is cleared
 * every frame, and the frog is kept held while the pad has it. Returns 0.
 */
s32 TickActorCode12(ActorTick *tick, Actor *actor) {
    ActorCode12ExtraData *extra = actor->extraData;
    FadeOrbitExtraData *fade = &extra->fade;
    Actor *player;
    Actor *marker;
    Actor *carrier;
    RenderSlotExtraData *playerExtra;
    f32 limit;
    f32 turn;
    f32 sine;
    f32 cosine;

    if (fade->paused == 0) {
        switch (fade->mode) {
        case FADE_ORBIT_WAIT:
            player = g_levelData->player;
            if (player != NULL && !(g_levelData->flags & 0x820) && fade->armed != 0) {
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
                    if ((s32) fade->courseGroup == 1) {
                        PlaySfxAtPositionB(0x14E, &actor->pos, lbl_8029D92C);
                    }
                    playerExtra->pose = 8;
                    fade->mode = FADE_ORBIT_DESCEND;
                    fade->launched = 1;
                }
            }
            break;
        case FADE_ORBIT_DESCEND:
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
                fade->dirX = dx;
                fade->dirZ = dz;
                fade->radius = fade->orbitRadius;
                fade->progress = kFadeZero;
                fade->spinAngle = kFadeZero;
                player->pos.x = dx * fade->orbitRadius + actor->pos.x;
                player->pos.z = dz * fade->orbitRadius + actor->pos.z;
                player->rot[0].x = dz;
                player->rot[0].y = kFadeZero;
                player->rot[0].z = -dx;
                player->rot[1].x = -dx;
                player->rot[1].y = kFadeZero;
                player->rot[1].z = -dz;
                player->rot[2].x = kFadeZero;
                player->rot[2].y = kFadeOne;
                player->rot[2].z = kFadeZero;
                fade->mode = FADE_ORBIT_SPIN_UP;
            } else {
                player->pos.y = player->pos.y - tick->dt;
            }
            break;
        case FADE_ORBIT_SPIN_UP:
            player = g_levelData->player;
            turn = lbl_8029D934 * tick->dt;
            if (player->pos.y >= actor->pos.y - lbl_8029D938) {
                player->pos.y = actor->pos.y;
                fade->startY = player->pos.y;
                marker = SpawnPositionedEmitter(actor, player->pos.x - actor->pos.x, lbl_8029D924, player->pos.z - actor->pos.z);
                marker->flags &= 0xDFFFFFBF;
                marker->flags |= 0x100000;
                carrier = AllocActor(5, (u32) marker, -1);
                carrier->particleItems[0] = AllocParticleTask(carrier, 4, 0x200, &marker->pos, marker);
                carrier->flags &= 0xDFFFFFBF;
                carrier->flags |= 0x100000;
                fade->follower = marker;
                fade->mode = FADE_ORBIT_FADE_IN;
                SwitchAnimChannel(player, 0x10);
                switch ((s32) fade->courseGroup) {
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
                fn_80134C74(g_scene->eventRecords, fade->eventIndex, actor, (void *) 1);
            } else {
                f32 x = fade->dirX;
                f32 z = fade->dirZ;

                SinCosPoly(&sine, &cosine, turn);
                fade->dirX = x * cosine + z * sine;
                fade->dirZ = z * cosine - x * sine;
                player->pos.x = fade->dirX * fade->orbitRadius + actor->pos.x;
                player->pos.z = fade->dirZ * fade->orbitRadius + actor->pos.z;
                player->pos.y = kFadeJitterScale * (actor->pos.y - player->pos.y) + player->pos.y;
            }
            break;
        case FADE_ORBIT_FADE_IN:
            TickFadeInOrbitEffect(tick, actor, fade);
            break;
        case FADE_ORBIT_LAUNCH:
            LaunchFromOrbit(tick, actor, fade);
            break;
        case FADE_ORBIT_COOLDOWN:
            fade->timer = fade->timer - tick->dt;
            if (g_levelData->player == NULL || fade->timer < kFadeZero) {
                fade->mode = FADE_ORBIT_WAIT;
                fn_80134C74(g_scene->eventRecords, fade->eventIndex, actor, (void *) 3);
            }
            break;
        }
    }
    fade->armed = 0;
    if (fade->launched != 0) {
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
void LaunchFromOrbit(ActorTick *tick, Actor *actor, FadeOrbitExtraData *fade) {
    Actor *pad = fade->pad;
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
    dz = fade->targetZ - player->pos.z;
    dx = fade->targetX - player->pos.x;
    inv = FastInvSqrt(dz * dz + dx * dx);
    dx = dx * inv;
    dz = dz * inv;
    SinCosPoly(&sine, &cosine, (fade->aimSpread / lbl_8029D93C) * (f32) ((MTRandom() & 0x7FFF) - 0x4000));
    part->dropPoint.x = dx * cosine - dz * sine;
    part->dropPoint.y = kFadeZero;
    part->dropPoint.z = dz * cosine + dx * sine;
    speedExtra = (fade->speedSpread / lbl_8029D93C) * (f32) ((MTRandom() & 0x7FFF) - 0x4000);
    angleRandom = (f32) ((MTRandom() & 0x7FFF) - 0x4000);
    ResetWalkerForLaunch(player, 0, fade->launchSpeed + speedExtra, fade->launchAngle + fade->angleSpread / lbl_8029D93C * angleRandom);
    fade->launched = 0;
    switch ((s32) fade->courseGroup) {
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
    if (fade->follower != NULL) {
        InitActorSubStateType3(fade->follower, kFadeOne, SetChainedFieldFlag, IsChainedFieldClear);
        fade->follower = NULL;
    }
    fade->timer = lbl_8029D940;
    fade->mode = FADE_ORBIT_COOLDOWN;
}
