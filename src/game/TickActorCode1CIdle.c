#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ActorCode1CExtraData.h"
#include "game/ActorTick.h"
#include "game/GameState.h"
#include "game/FastSqrt.h"
#include "game/MTRandom.h"
#include "game/PoolNodeList.h"
#include "game/Scene.h"
#include "game/SpawnSfxEmitterActor.h"
#include "game/fn_80134C74.h"
#include "game/TickActorCode1CIdle.h"

/**
 * @note Address: 0x80058D90
 * @note Size: 0x2D8
 *
 * State 0 of the Blizzard Monster: waits for the player (in one of its
 * states 9-29) to come within a cone that widens with the player's height
 * above the monster. When it does, the monster notices it: state 1 with the
 * player locked into its state 8, a sound emitter, the direction and distance
 * to the player saved, and one of its launch parameter rows (or a sideways
 * default) picked for later.
 */
void TickActorCode1CIdle(ActorTick *tick, Actor *actor, ActorCode1CBody *body) {
    Actor *player;

    player = g_levelData->player;
    if (player != NULL && !(g_levelData->flags & 0x820)) {
        s32 playerReady;
        s32 near;

        if (player != NULL) {
            s32 playerState;

            playerReady = 0;
            playerState = ((u8 *) player->extraData)[0x7A];
            if (playerState >= 9 && playerState <= 0x1D) {
                playerReady = 1;
            }
        } else {
            playerReady = 0;
        }
        if (playerReady) {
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
            if (near) {
                f32 ox;
                f32 oz;
                f32 inv;

                ((u8 *) player->extraData)[0x7A] = 8;
                body->state = 1;
                body->mode = 1;
                body->unk08 = 1;
                if (body->sfx != NULL) {
                    ReleasePoolNode(g_scene->actorPool, body->sfx);
                }
                body->sfx = SpawnSfxEmitterActor(0xE7, actor, 50.0f);
                ox = player->pos.x - actor->pos.x;
                oz = player->pos.z - actor->pos.z;
                inv = FastInvSqrt(ox * ox + oz * oz);
                body->dirX = ox * inv;
                body->dirZ = oz * inv;
                body->invDist = inv;
                body->dist = 1.0f / inv;
                body->riseRate = (player->pos.y - actor->pos.y) / 14.0f;
                body->unkBC = 1.0f;
                body->unkC0 = 1.0f;
                body->unk04 = 0;
                if (body->launchCount != 0) {
                    s32 row = MTRandom() % body->launchCount;

                    body->unk54 = body->launch[row].a;
                    body->unk58 = body->launch[row].b;
                    body->unk5C = body->launch[row].c;
                    body->unk60 = body->launch[row].d;
                } else {
                    body->unk54 = -(oz * inv);
                    body->unk58 = ox * inv;
                    body->unk5C = 5.0f;
                    body->unk60 = -1.3f;
                }
                fn_80134C74(g_scene->eventRecords, body->param, actor, (void *) 1);
            }
        }
    }
}
