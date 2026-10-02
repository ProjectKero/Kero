#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/BuildLookAtMtx44.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/PsVec.h"
#include "game/SetActorRotFromMtxColumns.h"
#include "game/SharedConstants.h"
#include "game/StateByte8029C142Cluster.h"
#include "game/UnitAxes.h"
#include "game/AdvanceStrokePlayTurn.h"

/* AimPlayerAtTarget's turn, with the attached parts walked as a loop. */
#pragma inline_max_size(10000)
#pragma inline_max_total_size(100000)
static inline void TurnPlayerTowardTarget(void *ctx_, s32 playerIndex) {
    u8 *ctx = (u8 *) ctx_;
    PlayerRecord *players = (PlayerRecord *) ctx_;
    Actor *frog = players[playerIndex].field0x24;
    Actor *model;
    Mtx44 look;
    Vec toTarget;
    Vec target;
    s32 i;

    target.x = *(f32 *) (ctx + 0x2DC);
    target.y = frog->pos.y;
    target.z = *(f32 *) (ctx + 0x2E4);
    BuildLookAtMtx44(look, &frog->pos, &target, &g_unitAxes[1]);
    SetActorRotFromMtxColumns(frog, look);
    SubVec(&toTarget, (Vec *) (ctx + 0x2DC), &frog->pos);
    players[playerIndex].targetDistance = ComputeDistance3D(&toTarget.x);

    model = players[playerIndex].field0x18[0];
    SetActorRotFromMtxColumns(model, look);
    ScaleAddVec(&model->pos, &model->rot[0], lbl_8029E8C0, &model->pos);
    i = 0;
    while ((model = players[playerIndex].field0x18[i + 1]) != NULL && i < 2) {
        i++;
        SetActorRotFromMtxColumns(model, look);
        ScaleAddVec(&model->pos, &model->rot[0], lbl_8029E8C0, &model->pos);
    }
}

/**
 * @note Address: 0x80091080
 * @note Size: 0x3E0
 * @note Match: 98.66% (fuzzy)
 *
 * `lbl_8016E4BC[4]`, stroke play's "advance to the next turn" phase: the twin
 * of AdvanceChampionTurn. It advances on any pad press, on the 0x800 flag
 * of `ctx->4`, or once `ctx[2]` has counted past 0x5A frames.
 *
 * On advance it drops the player's pending throw from the outcome list,
 * re-flags the player's actor, clears the pending event, bumps the player's
 * turn counter and, when that reaches 8 with the player idle, appends the
 * player to the finished list at `g_levelData+0x10`. It then turns the
 * player's frog and its attached parts toward the target (the same turn
 * AimPlayerAtTarget makes), resets the throw kind and returns 0.
 *
 * NonMatching: the finished-player flag store compiles to an indexed stbx
 * instead of retail's add + stb, and two registers are numbered differently;
 * the switch-free body is otherwise instruction-identical.
 */
s32 AdvanceStrokePlayTurn(void *ctx_, PadSlot *pad) {
    u8 *ctx = (u8 *) ctx_;
    u8 *rec = ctx + (ctx[0xE] * 0xA0) + 0x14; /* the +0x14 sub-record, as in AdvanceChampionTurn */

    if ((pad != NULL && pad->trg != 0) || (*(s32 *) (ctx + 4) & 0x800) || (u8) (ctx[2] = (u8) (ctx[2] + 1)) > 0x5A) {
        s32 count = rec[0x77];

        if (count != 0) {
            if (count == 6) {
                rec[0x76] = 0;
            } else {
                s32 i;
                for (i = count - 1; i < 4; i++) {
                    rec[0x71 + i] = rec[0x72 + i];
                }
                rec[0x75] = 0;
            }
            rec[0x77] = 0;
        }

        *(s32 *) (*(u8 **) (ctx + 0x298) + 0x10) |= 0x20000000 | 0x40;
        *(s32 *) (ctx + 0x29C) = -1;

        {
            if ((u8) (rec[1] = rec[1] + 1) >= 8 && rec[2] == 0) {
                u8 *level = (u8 *) g_levelData;
                PlayerRecord *finished;

                level[0x10 + level[0xD]] = level[0xE];
                finished = &((PlayerRecord *) level)[level[0xE]];
                finished->field0x16 = 1;
                level[0xD]++;
            }
        }

        TurnPlayerTowardTarget(ctx, ctx[0xE]);

        *(s32 *) (ctx + 4) |= 0x10000000;
        g_strokePlayThrowKind = 0;
        return 0;
    }

    return -1;
}
