#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ActorCode1CExtraData.h"
#include "game/ActorTick.h"
#include "game/CompareConfigStateWords.h"
#include "game/ConfigState.h"
#include "game/FastSqrt.h"
#include "game/GameState.h"
#include "game/MTRandom.h"
#include "game/PoolNodeList.h"
#include "game/Scene.h"
#include "game/SetConfigStateWord.h"
#include "game/SharedConstants.h"
#include "game/SinCosPoly.h"
#include "game/SpawnSfxEmitterActor.h"
#include "game/StartWalkerLaunch.h"
#include "game/SceneCamera.h"
#include "game/TickActorCode1C.h"
#include "game/TickActorCode1CIdle.h"
#include "game/TickActorCode1CSwirl.h"
#include "game/UpdateWobbleSpring.h"
#include "game/fn_80134C74.h"

/**
 * @note Address: 0x80058454
 * @note Size: 0x45C
 *
 * Per-frame update of the Blizzard Monster (actor code 0x1C). Its state
 * byte picks what it is doing: 0 waits for the player (TickActorCode1CIdle),
 * 1 wobbles it (UpdateWobbleSpring), 2 swirls it around (the function
 * below), 3 keeps the sound going and blows until the player leaves its
 * range and 4 rests. Every frame the funnel layers then spin by turning
 * their basis, and the monster is turned to face the camera.
 */
s32 TickActorCode1C(ActorTick *tick, Actor *actor) {
    f32 sinA;
    f32 cosA;
    u8 *extra = (u8 *) actor->extraData;
    ActorCode1CBody *body = (ActorCode1CBody *) (extra + 0x1C);
    Actor *player;
    Actor *layer;
    f32 dt;

    if (body->paused == 0) {
        switch (body->state) {
        case 0:
            TickActorCode1CIdle(tick, actor, body);
            break;
        case 1:
            UpdateWobbleSpring(tick, actor, body);
            break;
        case 2:
            TickActorCode1CSwirl(tick, actor, body);
            break;
        case 3:
            player = g_levelData->player;
            if (body->sfx != NULL) {
                ReleasePoolNode(g_scene->actorPool, body->sfx);
            }
            body->sfx = SpawnSfxEmitterActor(0xE6, actor, 20.0f);
            if (body->unkC4 > kWobbleResetZero) {
                body->unkC4 -= tick->dt;
            } else if (player == NULL) {
                body->state = 4;
                body->face.step = 0;
                body->funnelB.step = 0;
                body->funnelA.step = 0;
                body->unkCC = 5.0f;
                fn_80134C74(g_scene->eventRecords, body->param, actor, (void *) 4);
            } else {
                s32 near;
                f32 groundY = actor->pos.y;
                f32 playerY = player->pos.y;
                f32 dx = player->pos.x - actor->pos.x;
                f32 dz = player->pos.z - actor->pos.z;

                if (playerY < groundY - 0.5f) {
                    near = 0;
                } else if (playerY > 14.0f + groundY) {
                    near = 0;
                } else {
                    f32 distSq = dx * dx + dz * dz;
                    f32 dist = FastSqrt(distSq);

                    if (dist < 4.5f * ((1.0f / 14.0f) * (playerY - groundY)) + 4.0f) {
                        near = 1;
                    } else {
                        near = 0;
                    }
                }
                if (near == 0) {
                    body->state = 4;
                    body->face.step = 0;
                    body->funnelB.step = 0;
                    body->funnelA.step = 0;
                    body->unkCC = 5.0f;
                    fn_80134C74(g_scene->eventRecords, body->param, actor, (void *) 4);
                }
            }
            break;
        case 4:
            if (g_levelData->player != NULL) {
                body->unkCC -= tick->dt;
                if (body->unkCC > kWobbleResetZero) {
                    break;
                }
            }
            body->state = 0;
            break;
        }
    }
    {
        SceneCamera *camera = tick->camera;
        f32 fwdX = camera->forward.x;
        f32 fwdZ = camera->forward.z;
        Actor *face = body->face.copy;
        f32 distSq = fwdZ * fwdZ + fwdX * fwdX;
        f32 inv;
        f32 nz;
        f32 nx;

        if (!(distSq < 0.0001f)) {
            inv = FastInvSqrt(distSq);
            nz = fwdZ * inv;
            nx = fwdX * inv;
            face->rot[0].x = nz;
            face->rot[0].y = kWobbleResetZero;
            face->rot[0].z = -nx;
            face->rot[1].x = kWobbleResetZero;
            face->rot[1].y = 1.0f;
            face->rot[1].z = kWobbleResetZero;
            face->rot[2].x = nx;
            face->rot[2].y = kWobbleResetZero;
            face->rot[2].z = nz;
        }
    }
    dt = tick->dt;
    layer = body->funnelB.copy;
    SinCosPoly(&sinA, &cosA, 17.0f * dt);
    {
        f32 z = layer->rot[0].z;
        f32 x = layer->rot[0].x;

        layer->rot[0].x = x * cosA + z * sinA;
        layer->rot[0].z = z * cosA - x * sinA;
        z = layer->rot[2].z;
        x = layer->rot[2].x;
        layer->rot[2].x = x * cosA + z * sinA;
        layer->rot[2].z = z * cosA - x * sinA;
    }
    layer = body->funnelA.copy;
    SinCosPoly(&sinA, &cosA, 11.0f * dt);
    {
        f32 z = layer->rot[0].z;
        f32 x = layer->rot[0].x;

        layer->rot[0].x = x * cosA + z * sinA;
        layer->rot[0].z = z * cosA - x * sinA;
        z = layer->rot[2].z;
        x = layer->rot[2].x;
        layer->rot[2].x = x * cosA + z * sinA;
        layer->rot[2].z = z * cosA - x * sinA;
    }
    body->unk02 = 0;
    if (body->unk08 != 0) {
        ((u8 *) g_levelData->player->extraData)[0x7A] = 8;
    }
    return 0;
}

/**
 * @note Address: 0x800588B0
 * @note Size: 0x34C
 *
 * State 2 of the Blizzard Monster: swirls the player around itself while
 * lifting it, pulling its distance towards 1 and turning its direction by
 * the swirl. Once it has gone round long enough, or the config word's
 * fraction is nearly whole, it flings the player off along a direction
 * turned a little at random (a walker launch with randomly spread speeds)
 * and goes to state 3.
 */
void TickActorCode1CSwirl(ActorTick *tick, Actor *actor, ActorCode1CBody *body) {
    Vec launchDir;
    f32 cosV;
    f32 sinV;
    f32 cosR;
    f32 sinR;
    Actor *player = g_levelData->player;
    f32 dt = tick->dt;
    f32 step;
    f32 ring;
    f32 frac;
    f32 oldDirX;
    f32 oldDirZ;

    if (body->unk04 == 0) {
        body->unk04 = CompareConfigStateWords((s8) lbl_8029BD28);
        SetConfigStateWord((s8) lbl_8029BD28, (s32) body->unkC8);
    }
    step = 2.0f * dt;
    body->dist = 0.05f * (1.0f - body->dist) + body->dist;
    ring = body->dist;
    body->unkC8 += step;
    oldDirX = body->dirX;
    oldDirZ = body->dirZ;
    SinCosPoly(&sinV, &cosV, 6.2831855f * step);
    body->dirX = oldDirX * cosV + oldDirZ * sinV;
    body->dirZ = oldDirZ * cosV - oldDirX * sinV;
    body->unkB8 += step;
    player->pos.y = 1.6f * dt + player->pos.y;
    {
        f32 scale = 3.0f * ((player->pos.y - actor->pos.y) * 0.0625f) * ring + 2.0f;

        player->pos.x = body->dirX * scale + actor->pos.x;
        player->pos.z = body->dirZ * scale + actor->pos.z;
    }
    if (body->unk04 != 0) {
        frac = body->unkC8 - (f32) (s32) body->unkC8;
        if (frac < kWobbleResetZero) {
            frac = -frac;
        }
    } else {
        frac = 1.0f;
    }
    if (body->unkB8 > 20.0f || frac < 0.08f) {
        f32 az;
        f32 nx;
        f32 spreadA;
        f32 spreadB;

        SinCosPoly(&sinR, &cosR, (body->unk64 / 16384.0f) * (f32) ((MTRandom() & 0x7FFF) - 0x4000));
        az = body->dirZ;
        nx = -body->dirX;
        body->state = 3;
        body->unkC4 = 3.0f;
        launchDir.y = kWobbleResetZero;
        launchDir.x = az * cosR - nx * sinR;
        launchDir.z = nx * cosR + az * sinR;
        body->mode = 3;
        spreadA = (body->unk68 / 16384.0f) * (f32) ((MTRandom() & 0x7FFF) - 0x4000);
        spreadB = (body->unk6C / 16384.0f) * (f32) ((MTRandom() & 0x7FFF) - 0x4000);
        StartWalkerLaunch(player, &launchDir, body->unk5C + spreadA, body->unk60 + spreadB);
        fn_80134C74(g_scene->eventRecords, body->param, actor, (void *) 3);
        body->unk08 = 0;
    }
}
