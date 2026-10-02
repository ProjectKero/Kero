#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/ActorCode.h"
#include "game/ActorCode0CState.h"
#include "game/ActorCode38ExtraData.h"
#include "game/ActorTick.h"
#include "game/AllocActor.h"
#include "game/FastSqrt.h"
#include "game/GameState.h"
#include "game/DolphinRuntimeState.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/MTRandomFloat.h"
#include "game/RenderSlotAnim.h"
#include "game/RenderSlotExtraData.h"
#include "game/RenderSlotFlags.h"
#include "game/Scene.h"
#include "game/SharedConstants.h"
#include "game/SinCosPoly.h"
#include "game/SpawnPieceBurst.h"
#include "game/StartActorEvent.h"
#include "game/BindActorEventRecord.h"

extern const f32 kThreePointZero;
extern const f32 kTwoPointZero;
extern const f32 lbl_8029D4B4;
extern const f32 lbl_8029D4D4;
extern const f32 lbl_8029D4D8;
extern const f32 lbl_8029D4DC;
extern const f32 lbl_8029D4E4;
extern const f32 lbl_8029D4E8;
extern const f32 lbl_8029D4EC;
extern const f32 lbl_8029D4F0;

/**
 * @note Address: 0x8004BEE4
 * @note Size: 0x398
 * @note Match: 97.37% (fuzzy)
 *
 * Starts the burst of pieces (ACTOR_CODE_38) of ACTOR_CODE_0C's sub-state 17:
 * the target actor starts its second animation (held at its end) and loses
 * its 0x40 flag, a sound plays, and a burst actor is made on the target's
 * extents, position and scale. Its 64 pieces start half a unit from the
 * burst's centre in random directions with random sizes and speeds (the first
 * three turning angles drawn at random, the fourth a small spin) and a three
 * second timer. Then the target is moved two units to the player's side of
 * it, turned to face the player (flat), and the pad's event is started.
 */
void SpawnPieceBurst(ActorTick *tick, Actor *actor, ActorCode0CState *state) {
    Actor *target = state->target;
    Actor *player = g_levelData->player;
    RenderSlotExtraData *targetExtra = target->extraData;
    Actor *burst;
    ActorCode38ExtraData *burstExtra;
    BurstPiece *piece;
    s32 value;
    s32 i;
    f32 dx;
    f32 dz;

    SwitchAnimChannel(target, 2);
    targetExtra->flags |= RENDER_SLOT_ANIM_HOLD;
    target->flags &= ~0x40;
    PlaySfxAtPositionB(0x16F, &target->pos, lbl_8029D4F0);
    state->state = 2;
    value = state->burstValue;
    burst = AllocActor(3, (u32) target, -1);
    burst->extentMin = target->extentMin;
    burst->extentMax = target->extentMax;
    burst->pos = target->pos;
    burst->scale = target->scale;
    burst->drawKind = 12;
    burst->flags &= 0x9FFFFFBF;
    burst->flags |= 0x100000;
    burst->param2 = g_actorTable[296]->param2;
    InitCtxSubtypeAndAllocExtraData(burst, ACTOR_CODE_38);
    burstExtra = burst->extraData;
    burstExtra->value = value;
    burstExtra->timer = kThreePointZero;
    piece = burstExtra->pieces;
    for (i = 0; i < BURST_PIECE_COUNT; i++, piece++) {
        SinCosPoly(&piece->headingSin, &piece->headingCos, lbl_8029D4D4 * MTRandomFloat());
        SinCosPoly(&piece->tumbleSin, &piece->tumbleCos, lbl_8029D4D4 * MTRandomFloat());
        SinCosPoly(&piece->pitchSin, &piece->pitchCos, lbl_8029D4DC * MTRandomFloat() + lbl_8029D4D8);
        SinCosPoly(&piece->spinSin, &piece->spinCos, kTwoPointZero * (MTRandomFloat() - lbl_8029D4E4));
        piece->pos.x = lbl_8029D4E4 * piece->headingCos;
        piece->pos.y = lbl_8029D4B4;
        piece->pos.z = lbl_8029D4E4 * piece->headingSin;
        piece->length = lbl_8029D4E8 * MTRandomFloat() + lbl_8029D4E8;
        piece->width = lbl_8029D4EC * MTRandomFloat() + lbl_8029D4EC;
        piece->speed = kThreePointZero * MTRandomFloat() + kThreePointZero;
    }
    dx = player->pos.x - target->pos.x;
    dz = player->pos.z - target->pos.z;
    if (lbl_8029D4B4 == dx && lbl_8029D4B4 == dz) {
        target->pos.x = player->pos.x - kTwoPointZero;
        target->pos.z = player->pos.z;
    } else {
        f32 inv = FastInvSqrt(dx * dx + dz * dz);

        dx = dx * inv;
        dz = dz * inv;
        target->pos.x = player->pos.x - kTwoPointZero * dx;
        target->pos.z = player->pos.z - kTwoPointZero * dz;
    }
    target->rot[0].x = dz;
    target->rot[0].y = lbl_8029D4B4;
    target->rot[0].z = -dx;
    target->rot[2].x = dx;
    target->rot[2].y = lbl_8029D4B4;
    target->rot[2].z = dz;
    BindActorEventRecord(g_scene->eventRecords, state->eventIndex, actor, (void *) 1);
}
