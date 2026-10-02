#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorTick.h"
#include "game/GameState.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/MTRandom.h"
#include "game/ProximityGadgetContext.h"
#include "game/PsVec.h"
#include "game/RenderSlotAnim.h"
#include "game/RenderSlotExtraData.h"
#include "game/Scene.h"
#include "game/SetActorStateAndForward.h"
#include "game/SharedConstants.h"
#include "game/StartActorEvent.h"
#include "game/UnitAxes.h"
#include "game/UpdateProximityGadgetState.h"
#include "game/Vec3NormalizeH.h"

/**
 * @note Address: 0x80073D8C
 * @note Size: 0x3B8
 *
 * A state handler (returns 1 when the state is over) of a gadget that waits
 * for the level player. When the player is standing (pose 6), not in state
 * 0x80, no round is ending (level flags 0x820) and within
 * g_proximityTierRadii[0] of the gadget on the ground, it is caught: held by
 * SetActorStateAndForward, its position noted, the visual actor turned to face
 * `lookAt` and put just past the player (by lbl_8029E100 along the way it faces,
 * raised by lbl_8029E104), the tier worked out (the last of the three radii the player is
 * still inside, 0 if it is only inside the first) and its value taken from `tierValues`, the
 * visual's animation 1 and flag 0x40000000, event 1 and a sound. Otherwise a
 * sound timer counts to lbl_8029E108 seconds and plays a sound on a coin
 * flip. Returns 0 until a catch.
 *
 * NonMatching: the float registers of the distance tests are numbered differently (retail keeps the first difference in f3 and the radius in f4).
 */
s32 UpdateProximityGadgetState(ActorTick *tick, void *unused, ProximityGadgetContext *ctx) {
    Actor *player = g_levelData->player;
    Vec dir;
    f32 timer;

    if (player != NULL && !(g_levelData->flags & 0x820)) {
        RenderSlotExtraData *playerExtra = player->extraData;

        if (!(playerExtra->flags & 0x80) && playerExtra->pose == 6) {
            f32 dx = ctx->x - player->pos.x;
            f32 dz = ctx->z - player->pos.z;

            if (dz * dz + dx * dx <= g_proximityTierRadii[0] * g_proximityTierRadii[0]) {
                Actor *visual;
                s32 i;

                SetActorStateAndForward(player, -1, 1);
                ctx->player = player;
                ctx->caughtPos = player->pos;
                ctx->caughtPos2 = ctx->caughtPos;
                SubVecXZ(&dir, &ctx->lookAt, &player->pos);
                NormalizeVec3(&dir);
                ctx->visual->rot[2] = dir;
                ctx->visual->rot[1] = g_unitAxes[1];
                CrossVec(&ctx->visual->rot[1], &ctx->visual->rot[2], &ctx->visual->rot[0]);
                NormalizeVec3(&ctx->visual->rot[0]);
                dir.x = -dir.x;
                dir.y = -dir.y;
                dir.z = -dir.z;
                ScaleAddVec(&ctx->visual->pos, &dir, lbl_8029E100, &player->pos);
                ctx->visual->pos.y = ctx->visual->pos.y + lbl_8029E104;
                ctx->tier = 0;
                for (i = 0; i < 3; i++) {
                    dx = ctx->x - player->pos.x;
                    dz = ctx->z - player->pos.z;
                    if (!(dz * dz + dx * dx < g_proximityTierRadii[i] * g_proximityTierRadii[i])) {
                        break;
                    }
                    ctx->tier = i;
                }
                ctx->tierValue = ctx->tierValues[ctx->tier];
                SwitchAnimChannel(ctx->visual, 1);
                ((RenderSlotExtraData *) ctx->visual->extraData)->flags |= 0x40000000;
                ctx->flags &= ~2;
                ctx->state = 1;
                visual = ctx->visual;
                if (visual->flags & 0x800000) {
                    StartActorEvent((s32) g_scene->eventRecords, visual->unk18, visual, 1);
                }
                PlaySfxAtPositionB(0xEC, &ctx->visual->pos, lbl_8029E0EC);
                return 1;
            }
        }
    }
    timer = ctx->soundTimer + tick->dt;
    ctx->soundTimer = timer;
    if (timer != lbl_8029E0E0) {
        if (ctx->soundTimer >= lbl_8029E108) {
            if (MTRandomSmall() & 1) {
                PlaySfxAtPositionB(0xED, &ctx->visual->pos, lbl_8029E10C);
            }
            ctx->soundTimer = lbl_8029E0E0;
        }
    }
    return 0;
}
