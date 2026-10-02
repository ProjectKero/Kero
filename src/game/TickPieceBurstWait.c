#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/ActorCode.h"
#include "game/ActorCode0CState.h"
#include "game/ActorCode38ExtraData.h"
#include "game/ActorTick.h"
#include "game/AllocActor.h"
#include "game/DolphinRuntimeState.h"
#include "game/FastSqrt.h"
#include "game/GameState.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/MTRandomFloat.h"
#include "game/OctreeCollision.h"
#include "game/RenderSlotAnim.h"
#include "game/RenderSlotExtraData.h"
#include "game/RenderSlotFlags.h"
#include "game/Scene.h"
#include "game/SharedConstants.h"
#include "game/SinCosPoly.h"
#include "game/TickPieceBurstWait.h"

extern const f32 kThreePointZero;
extern const f32 kTwoPointZero;
extern const f32 lbl_8029D4B0;
extern const f32 lbl_8029D4B4;
extern const f32 lbl_8029D4C4;
extern const f32 lbl_8029D4D4;
extern const f32 lbl_8029D4D8;
extern const f32 lbl_8029D4DC;
extern const f32 lbl_8029D4E4;
extern const f32 lbl_8029D4E8;
extern const f32 lbl_8029D4EC;
extern const f32 lbl_8029D4F0;
extern const f32 lbl_8029D4F8;

/* Makes the burst actor (ACTOR_CODE_38) on `target`'s extents, position and
 * scale, carrying `value`, with its 64 pieces started in random directions.
 * Retail has this body in both branches of TickPieceBurstWait. */
static inline void SpawnBurstOnTarget(Actor *target, s32 value) {
    Actor *burst = AllocActor(3, (u32) target, -1);
    ActorCode38ExtraData *burstExtra;
    BurstPiece *piece;
    s32 i;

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
}

/**
 * @note Address: 0x8004B898
 * @note Size: 0x64C
 * @note Match: 96.43% (fuzzy)
 *
 * Sub-state 12 of ACTOR_CODE_0C, waiting for the level to be clear of its
 * player (otherwise back to sub-state 0): counts the state's timer down by
 * the frame time and, once it is out, makes the target burst into pieces.
 * Most of the time (a draw under lbl_8029D4B0) the target is set on the
 * ground, turned to face away from the camera and goes to sub-state 13;
 * otherwise it is turned a random way about the spawner's position (a
 * direction drawn until it is long enough) and goes to sub-state 14 with a
 * sound. Either way the target starts its animation and a burst of pieces
 * (SpawnBurstOnTarget) is made over it.
 *
 * NonMatching: register numbering, and retail reads the state's target again
 * where this keeps the first read.
 */
void TickPieceBurstWait(ActorTick *tick, Actor *actor, ActorCode0CState *state) {
    Actor *target = state->target;
    RenderSlotExtraData *targetExtra = target->extraData;
    f32 lenSq;
    f32 dx;
    f32 dz;
    f32 targetX;
    f32 targetZ;

    if (g_levelData->player != NULL || (g_levelData->flags & 0x800)) {
        state->state = 0;
        return;
    }
    state->timer = state->timer - tick->dt;
    if (state->timer > lbl_8029D4B4) {
        return;
    }
    if (MTRandomFloat() < lbl_8029D4B0) {
        state->state = 13;
        FindNearestNodeAndStoreResult(g_scene->field0x1C, &target->pos, &target->pos.y);
        dx = -tick->camera->forward.x;
        dz = -tick->camera->forward.z;
        lenSq = dz * dz + dx * dx;
        if (!(lenSq < lbl_8029D4F8)) {
            f32 inv = FastInvSqrt(lenSq);

            dz = dz * inv;
            dx = dx * inv;
            target->rot[0].x = dz;
            target->rot[0].y = lbl_8029D4B4;
            target->rot[0].z = -dx;
            target->rot[1].x = lbl_8029D4B4;
            target->rot[1].y = lbl_8029D4C4;
            target->rot[1].z = lbl_8029D4B4;
            target->rot[2].x = dx;
            target->rot[2].y = lbl_8029D4B4;
            target->rot[2].z = dz;
        }
        target->flags &= ~0x40;
        targetExtra->flags |= RENDER_SLOT_ANIM_HOLD;
        SwitchAnimChannel(target, 1);
        SpawnBurstOnTarget(target, state->burstValue);
        return;
    }
    lenSq = lbl_8029D4B4;
    targetX = target->pos.x;
    targetZ = target->pos.z;
    while (lenSq < lbl_8029D4EC) {
        dx = (kTwoPointZero * MTRandomFloat() + actor->pos.x) - lbl_8029D4C4 - targetX;
        dz = (kTwoPointZero * MTRandomFloat() + actor->pos.z) - lbl_8029D4C4 - targetZ;
        lenSq = dx * dx + dz * dz;
    }
    {
        f32 inv = FastInvSqrt(lenSq);

        dz = dz * inv;
        dx = dx * inv;
    }
    target->rot[0].x = dz;
    target->rot[0].y = lbl_8029D4B4;
    target->rot[0].z = -dx;
    target->rot[2].x = dx;
    target->rot[2].y = lbl_8029D4B4;
    target->rot[2].z = dz;
    target->flags &= ~0x40;
    targetExtra->flags |= RENDER_SLOT_ANIM_HOLD;
    SwitchAnimChannel(target, 2);
    FindNearestNodeAndStoreResult(g_scene->field0x1C, &target->pos, &target->pos.y);
    state->state = 14;
    SpawnBurstOnTarget(target, state->burstValue);
    PlaySfxAtPositionB(0x16F, &target->pos, lbl_8029D4F0);
}
