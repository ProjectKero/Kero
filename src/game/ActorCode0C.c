#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/ActorCode38ExtraData.h"
#include "game/AlignedMtx44.h"
#include "game/MtxRowConcat.h"
#include "game/PoolNodeList.h"
#include "game/PsVec.h"
#include "game/Scene.h"
#include "game/SharedConstants.h"
#include "game/SinCosPoly.h"
#include "game/TickActorCode38.h"
#include "game/TransformPoint.h"
#include "game/GameState.h"
#include "game/CheckAndMarkSlotFlag.h"
#include "game/RenderSlotExtraData.h"
#include "game/Actor.h"
#include "game/RenderSlotAnim.h"
#include "game/UnlockBottleCap.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/SetConfigStateWord.h"
#include "game/MTRandomFloat.h"
#include "game/TickPieceBurstWait.h"
#include "game/SpawnPieceBurst.h"
#include "game/CompareConfigStateWords.h"
#include "game/ConfigState.h"
#include "game/SpawnSfxEmitterActor.h"
#include "game/ResetWalkerForLaunch.h"
#include "game/GetAttachPointPositions.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/* Not yet decompiled (still an auto blob) - real 18-entry sub-state
 * dispatch handler for state 17 (TickSnake's switch). */
/* Not yet decompiled (still an auto blob) - real sub-state handler for
 * state 12. */

#include "game/OctreeCollision.h"
#include "game/BindActorEventRecord.h"
#include "game/SaveSlotState.h"
#include "game/TickSnake.h"
#include "game/ActorCode.h"
#include "game/SnakeState.h"
#include "game/MotionSweep.h"
#include "game/AllocActor.h"
#include "game/DolphinRuntimeState.h"
#include "game/FastSqrt.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/StartActorEvent.h"
#include "game/ActorCounterByte0x1D_3.h"
#include "game/InitSnake.h"






















































/**
 * @note Address: 0x8004A870
 * @note Size: 0x48C
 * @note Match: 93.52% (fuzzy)
 *
 * Per-frame update of a burst of 64 pieces thrown from another actor (the
 * burst takes that actor's extents, and each piece moves `speed` along its
 * direction): every piece moves, its direction bends toward the ground, its
 * heading turns by a rate that grows with its first heading, its speed bleeds
 * off toward a floor and its tumble turns on. Its shape (five points) is
 * rebuilt from the three turning angles and the piece's position. The burst
 * is released once its timer has run out. Returns 0.
 */
s32 TickActorCode38(Scene *scene, Actor *actor) {
    ActorCode38ExtraData *extra = actor->extraData;
    AlignedMtx44 final;
    AlignedMtx44 partial;
    AlignedMtx44 headingMtx;
    AlignedMtx44 pitchMtx;
    AlignedMtx44 tumbleMtx;
    Vec point;
    f32 cosine;
    f32 sine;
    f32 dt = scene->frameDt;
    f32 bendSteep = -1.5f * dt;
    f32 slow = 0.7f * dt;
    f32 bend = -5.0f * dt;
    BurstPiece *piece = extra->pieces;
    s32 i;

    actor->extentMin = actor->parent->extentMin;
    actor->extentMax = actor->parent->extentMax;
    for (i = 0; i < BURST_PIECE_COUNT; i++, piece++) {
        Vec step;
        f32 distance;

        step.x = piece->pitchCos * piece->headingCos;
        step.y = piece->pitchSin;
        step.z = piece->pitchCos * piece->headingSin;
        distance = piece->speed * dt;
        ScaleAddVec(&piece->pos, &step, distance, &piece->pos);
        if (piece->pitchSin > 0.0f) {
            f32 c = piece->pitchCos;
            f32 s = piece->pitchSin;

            SinCosPoly(&sine, &cosine, bend);
            piece->pitchCos = c * cosine - s * sine;
            piece->pitchSin = s * cosine + c * sine;
        } else {
            f32 c = piece->headingCos;
            f32 s = piece->headingSin;

            SinCosPoly(&sine, &cosine, 500.0f * piece->spinSin * dt);
            piece->headingCos = c * cosine - s * sine;
            piece->headingSin = s * cosine + c * sine;
            if (piece->pitchSin > -0.2f) {
                f32 pc = piece->pitchCos;
                f32 ps = piece->pitchSin;

                SinCosPoly(&sine, &cosine, bendSteep);
                piece->pitchCos = pc * cosine - ps * sine;
                piece->pitchSin = ps * cosine + pc * sine;
            }
        }
        if (piece->speed > 0.03f) {
            piece->speed = piece->speed - slow;
            if (piece->speed < 0.03f) {
                piece->speed = 0.03f;
            }
        }
        {
            f32 a = piece->tumbleCos;
            f32 b = piece->tumbleSin;

            cosine = piece->spinCos;
            sine = piece->spinSin;
            piece->tumbleCos = a * cosine - b * sine;
            piece->tumbleSin = b * cosine + a * sine;
        }
        tumbleMtx.m[0][0] = piece->tumbleCos;
        tumbleMtx.m[0][1] = 0.0f;
        tumbleMtx.m[0][2] = -piece->tumbleSin;
        tumbleMtx.m[0][3] = 0.0f;
        tumbleMtx.m[1][0] = 0.0f;
        tumbleMtx.m[1][1] = 1.0f;
        tumbleMtx.m[1][2] = 0.0f;
        tumbleMtx.m[1][3] = 0.0f;
        tumbleMtx.m[2][0] = piece->tumbleSin;
        tumbleMtx.m[2][1] = 0.0f;
        tumbleMtx.m[2][2] = piece->tumbleCos;
        tumbleMtx.m[2][3] = 0.0f;
        tumbleMtx.m[3][0] = 0.0f;
        tumbleMtx.m[3][1] = 0.0f;
        tumbleMtx.m[3][2] = 0.0f;
        tumbleMtx.m[3][3] = 1.0f;
        pitchMtx.m[0][0] = 1.0f;
        pitchMtx.m[0][1] = 0.0f;
        pitchMtx.m[0][2] = 0.0f;
        pitchMtx.m[0][3] = 0.0f;
        pitchMtx.m[1][0] = 0.0f;
        pitchMtx.m[1][1] = piece->pitchSin;
        pitchMtx.m[1][2] = -piece->pitchCos;
        pitchMtx.m[1][3] = 0.0f;
        pitchMtx.m[2][0] = 0.0f;
        pitchMtx.m[2][1] = piece->pitchCos;
        pitchMtx.m[2][2] = piece->pitchSin;
        pitchMtx.m[2][3] = 0.0f;
        pitchMtx.m[3][0] = 0.0f;
        pitchMtx.m[3][1] = 0.0f;
        pitchMtx.m[3][2] = 0.0f;
        pitchMtx.m[3][3] = 1.0f;
        headingMtx.m[0][0] = -piece->headingCos;
        headingMtx.m[0][1] = 0.0f;
        headingMtx.m[0][2] = piece->headingSin;
        headingMtx.m[0][3] = 0.0f;
        headingMtx.m[1][0] = 0.0f;
        headingMtx.m[1][1] = 1.0f;
        headingMtx.m[1][2] = 0.0f;
        headingMtx.m[1][3] = 0.0f;
        headingMtx.m[2][0] = -piece->headingSin;
        headingMtx.m[2][1] = 0.0f;
        headingMtx.m[2][2] = -piece->headingCos;
        headingMtx.m[2][3] = 0.0f;
        headingMtx.m[3][0] = 0.0f;
        headingMtx.m[3][1] = 0.0f;
        headingMtx.m[3][2] = 0.0f;
        headingMtx.m[3][3] = 1.0f;
        ConcatMtx44(partial.m, tumbleMtx.m, pitchMtx.m);
        ConcatMtx44(final.m, partial.m, headingMtx.m);
        final.m[3][0] = piece->pos.x;
        final.m[3][1] = piece->pos.y;
        final.m[3][2] = piece->pos.z;
        point.x = 0.0f;
        point.y = piece->length;
        point.z = 0.0f;
        TransformPoint(&piece->points[0], &point, final.m);
        point.y = point.y * -2.0f;
        point.x = piece->width;
        TransformPoint(&piece->points[1], &point, final.m);
        point.x = -point.x;
        TransformPoint(&piece->points[2], &point, final.m);
        point.x = 0.0f;
        point.y = 0.0f;
        point.z = -1.0f;
        TransformPoint(&piece->points[3], &point, final.m);
        point.z = -point.z;
        TransformPoint(&piece->points[4], &point, final.m);
    }
    extra->timer = extra->timer - scene->frameDt;
    if (extra->timer < 0.0f) {
        ReleasePoolNode(g_scene->actorPool, actor);
    }
    return 0;
}

/**
 * @note Address: 0x8004AD78
 * @note Size: 0x44
 * @note Match: 100% (fuzzy)
 *
 * Returns 0 if g_levelData's own +0x294 sub-struct pointer is NULL, or if
 * that sub-struct's own +0x74 sub-struct has a state byte (+0x7A) other than
 * 6; otherwise sets ctx's own +0x74 sub-struct's byte at +0x1F to 1 and
 * returns it (always 1). Takes DispatchActorHit's handler shape (target, mover,
 * moverPos) and reads only the target.
 */
s32 CheckAndMarkSlotFlag(Actor *target, Actor *mover, Vec *moverPos) {
    Actor *level = g_levelData->player;

    if (level == NULL) {
        return 0;
    }
    if (((RenderSlotExtraData *) level->extraData)->pose != 6) {
        return 0;
    }

    {
        u8 *slot = target->extraData;
        slot[0x1F] = 1;
        return slot[0x1F];
    }
}

/**
 * @note Address: 0x8004ADBC
 * @note Size: 0xADC
 * @note Match: 92.01% (fuzzy)
 *
 * Tick callback of the snake (actor code 0xC): it bites a frog that comes
 * near (sounds 0x170/0x171), holds it at its mouth while the player shakes the
 * C stick (state 6: up to 5 rounds of the input check), then lets it go with
 * a launch (state 9), counting one more escape toward Bottle Cap #21 "Snake".
 *
 * Real 18-state sub-state dispatcher, driven by `arg1->unk74` (referred
 * to below as `sub`, real struct shape not independently confirmed):
 * dispatches on `sub[0x1C]` (0-17, the switch table's 18 entries) unless `sub[0x1D]`
 * is already set. Every state transitions by writing a new value to
 * `sub[0x1C]`; most states gate on `g_levelData->unk294` (the active
 * player/actor, same field used throughout the AttractMode/StrokePlay
 * clusters) being NULL or non-NULL and on `g_levelData->unk4`'s 0x800/
 * 0x820 flag bits. Several states (3/4/9) compute a 2D XZ-plane distance
 * via the standard 3-iteration high-precision paired-single
 * `ps_rsqrte`+Newton-Raphson-refine idiom (same `kRsqrtNRCoeffs`
 * coefficients as game/Vec3NormalizeH.c/game/ComputeDistanceHelpers.c,
 * but refined 3 times here instead of those files' single-iteration
 * fast form) to gate a state transition or to build a normalized
 * direction vector for `SwitchAnimChannel`. Always finishes by advancing the
 * shared keyframe-animation sub-record via `AdvanceAnimTimerAndEvaluate(sub+8, arg0->4)`
 * (real signature/behavior: game/AdvanceAnimTimerAndEvaluate.c) and clearing
 * `sub[3]`; if `sub[5]` is set, also forces the active actor's own
 * `+0x74->0x7A` byte to 8 (the same "animation kind" field
 * game/UpdateSuddenDeathThrowResult.c's own caption dispatch
 * reads/writes).
 *
 * `arg0` supplies only one field here (`arg0->4`, a per-frame delta
 * used both as the case-3/case-15 position-integration step and as
 * the final `AdvanceAnimTimerAndEvaluate` delta) - real struct shape not confirmed.
 * `TickPieceBurstWait`/`SpawnPieceBurst` (states 12/17, called with `sub+0x1C`)
 * are separate, still-undecompiled functions physically packed into
 * the same dtk auto blob as this one; not touched by this pass.
 *
 * Confirmed via m2c (build/GKREB2/asm/auto_01_8004ADBC_text.s +
 * game/sweep_data/sweep_data_80167448.c's own jump-table data) plus
 * ground-truth disasm of the 3 paired-single blocks m2c can't decode.
 */
s32 TickSnake(Scene *arg0, Actor *arg1) {
    SnakeExtraData *sub = arg1->extraData;
    SnakeState *st = &sub->state;

    if (sub->state.field01 == 0) {
        switch (st->state) {
        case 0: {
            Actor *rec = st->target;
            if (g_levelData->player == NULL) {
                rec->pos.x = (f32) arg1->pos.x;
                rec->pos.y = (f32) arg1->pos.y;
                rec->pos.z = (f32) arg1->pos.z;
                {
                    f32 adjusted;
                    if (FindNearestNodeAndStoreResult(g_scene->field0x1C, &rec->pos, &adjusted) != 0) {
                        rec->pos.y = adjusted;
                    }
                }
                st->state = 0xCU;
            } else if (!(g_levelData->flags & 0x820) && ((u8) st->field03 != 0)) {
                st->state = 1U;
            }
            break;
        }
        case 1: {
            Actor *rec = st->target;
            Actor *actor = g_levelData->player;
            if ((actor == NULL) || (g_levelData->flags & 0x820)) {
                st->state = 0U;
            } else {
                RenderSlotExtraData *anim = actor->extraData;
                if ((u8) anim->pose == 6) {
                    anim->pose = 8U;
                    st->state = 0x11U;
                    st->field05 = 1U;
                    rec->pos.x = (f32) st->home.x;
                    rec->pos.y = (f32) st->home.y;
                    rec->pos.z = (f32) st->home.z;
                    FindNearestNodeAndStoreResult(g_scene->field0x1C, &rec->pos, &rec->pos.y);
                    BindActorEventRecord(g_scene->eventRecords, st->eventIndex, arg1, (void *) 1);
                }
            }
            break;
        }
        case 17:
            SpawnPieceBurst(arg0, arg1, st);
            break;
        case 2: {
            RenderSlotExtraData *obj = st->target->extraData;
            if (obj->flags & RENDER_SLOT_ANIM_DONE) {
                SwitchAnimChannel(NULL, 0);
                obj->flags &= ~RENDER_SLOT_ANIM_HOLD;
                st->state = 3U;
                BindActorEventRecord(g_scene->eventRecords, st->eventIndex, arg1, (void *) 2);
            }
            break;
        }
        case 3: {
            Actor *rec = st->target;
            f32 dt = arg0->frameDt;
            Actor *actor = g_levelData->player;
            register f32 dist;

            rec->pos.x = (f32) ((rec->rot[2].x * dt) + rec->pos.x);
            {
                f32 vz = rec->rot[2].z;
                rec->pos.z = (f32) ((vz * dt) + rec->pos.z);
                {
                    f32 adjusted;
                    if (FindNearestNodeAndStoreResult(g_scene->field0x1C, &rec->pos, &adjusted) != 0) {
                        rec->pos.y = adjusted;
                    }
                }
            }

            /* Real Gekko paired-single 3-iteration high-precision rsqrt
             * idiom, hand-transcribed from disasm (m2c cannot decode
             * ps_rsqrte/ps_muls1) - computes the XZ-plane distance
             * between `actor` and `rec`. */
            {
                register f32 ps_dz, ps_dx, ps_coef, ps_distsq, ps_inv, ps_tmp;
                register const f32 *pNRCoef = &kRsqrtNRCoeffs;
                register f32 *pActorZ = (f32 *) ((u8 *) actor + 0x40);
                register f32 *pRecZ = (f32 *) ((u8 *) rec + 0x40);
                register f32 *pActorX = (f32 *) (&actor->pos);
                register f32 *pRecX = (f32 *) (&rec->pos);
#ifdef __MWERKS__ // clang-format off
                ASM {
                    lfs      ps_dz, 0(pActorZ)
                    lfs      ps_tmp, 0(pRecZ)
                    fsubs    ps_dz, ps_dz, ps_tmp
                    lfs      ps_dx, 0(pActorX)
                    lfs      ps_tmp, 0(pRecX)
                    fsubs    ps_dx, ps_dx, ps_tmp
                    psq_l    ps_coef, 0(pNRCoef), 0, 0
                    fmuls    ps_tmp, ps_dz, ps_dz
                    fmadds   ps_distsq, ps_dx, ps_dx, ps_tmp
                    ps_rsqrte ps_inv, ps_distsq
                    fmuls    ps_tmp, ps_inv, ps_inv
                    ps_muls1 ps_inv, ps_inv, ps_coef
                    fnmsubs  ps_tmp, ps_tmp, ps_distsq, ps_coef
                    fmuls    ps_inv, ps_tmp, ps_inv
                    fmuls    ps_tmp, ps_inv, ps_inv
                    ps_muls1 ps_inv, ps_inv, ps_coef
                    fnmsubs  ps_tmp, ps_tmp, ps_distsq, ps_coef
                    fmuls    ps_inv, ps_tmp, ps_inv
                    fmuls    ps_tmp, ps_inv, ps_inv
                    ps_muls1 ps_inv, ps_inv, ps_coef
                    fnmsubs  ps_tmp, ps_tmp, ps_distsq, ps_coef
                    fmuls    ps_tmp, ps_tmp, ps_inv
                    fmuls    ps_tmp, ps_tmp, ps_distsq
                    fmr      dist, ps_tmp
                }
#endif // clang-format on
            }

            if (dist <= 1.0f) {
                s32 *flags;
                SwitchAnimChannel(rec, 3);
                flags = (s32 *) rec->extraData;
                *flags |= 0x40000000;
                st->state = 4U;
                BindActorEventRecord(g_scene->eventRecords, st->eventIndex, arg1, (void *) 3);
            }
            break;
        }
        case 4: {
            Actor *rec = st->target;
            Actor *actor = g_levelData->player;
            if (((RenderSlotExtraData *) rec->extraData)->animTime >= 0x258U) {
                register f32 dxN, dzN;

                /* Same 3-iteration rsqrt idiom as case 3 above, computing
                 * a normalized (actor - rec) XZ direction instead of a
                 * plain distance. Real store destination is `actor`
                 * (confirmed via disasm - r3 stays live from the initial
                 * `lfs f1, 0x40(r3)` load through every store below),
                 * NOT `rec`. */
                {
                    register f32 ps_dz, ps_dx, ps_coef, ps_distsq, ps_inv, ps_tmp;
                    register const f32 *pNRCoef = &kRsqrtNRCoeffs;
                    register f32 *pActorZ = (f32 *) ((u8 *) actor + 0x40);
                    register f32 *pRecZ = (f32 *) ((u8 *) rec + 0x40);
                    register f32 *pActorX = (f32 *) (&actor->pos);
                    register f32 *pRecX = (f32 *) (&rec->pos);
#ifdef __MWERKS__ // clang-format off
                    ASM {
                        lfs      ps_dz, 0(pActorZ)
                        lfs      ps_tmp, 0(pRecZ)
                        fsubs    ps_dz, ps_dz, ps_tmp
                        lfs      ps_dx, 0(pActorX)
                        lfs      ps_tmp, 0(pRecX)
                        fsubs    ps_dx, ps_dx, ps_tmp
                        psq_l    ps_coef, 0(pNRCoef), 0, 0
                        fmuls    ps_tmp, ps_dz, ps_dz
                        fmadds   ps_distsq, ps_dx, ps_dx, ps_tmp
                        ps_rsqrte ps_inv, ps_distsq
                        fmuls    ps_tmp, ps_inv, ps_inv
                        ps_muls1 ps_inv, ps_inv, ps_coef
                        fnmsubs  ps_tmp, ps_tmp, ps_distsq, ps_coef
                        fmuls    ps_inv, ps_tmp, ps_inv
                        fmuls    ps_tmp, ps_inv, ps_inv
                        ps_muls1 ps_inv, ps_inv, ps_coef
                        fnmsubs  ps_tmp, ps_tmp, ps_distsq, ps_coef
                        fmuls    ps_inv, ps_tmp, ps_inv
                        fmuls    ps_tmp, ps_inv, ps_inv
                        ps_muls1 ps_inv, ps_inv, ps_coef
                        fnmsubs  ps_tmp, ps_tmp, ps_distsq, ps_coef
                        fmuls    ps_tmp, ps_tmp, ps_inv
                        fmuls    ps_dx, ps_dx, ps_tmp
                        fmuls    ps_dz, ps_dz, ps_tmp
                        fmr      dxN, ps_dx
                        fmr      dzN, ps_dz
                    }
#endif // clang-format on
                }

                actor->rot[0].x = dxN;
                actor->rot[0].y = (f32) 0.0f;
                actor->rot[0].z = dzN;
                actor->rot[1].x = (f32) 0.0f;
                actor->rot[1].y = (f32) 1.0f;
                actor->rot[1].z = (f32) 0.0f;
                actor->rot[2].x = (f32) -dzN;
                actor->rot[2].y = (f32) 0.0f;
                actor->rot[2].z = dxN;
                SwitchAnimChannel(actor, 0x10);
                /* Retail loads 20.0f (20.0f, confirmed via
                 * ground-truth disasm) into f1 right before this call - a
                 * real, threaded 3rd argument, not dead: it survives
                 * untouched through PlaySfxAtPositionB/
                 * PlaySfxAtPosition's own transparent-forwarding bodies
                 * down to AddEmitter's real float parameter (see
                 * game/InvokeMarkerCallbackA.c). */
                PlaySfxAtPositionB(0x170, &rec->pos, 20.0f);
                st->sfxEmitter = NULL;
                st->field02 = 0U;
                st->state = 5U;
                BindActorEventRecord(g_scene->eventRecords, st->eventIndex, arg1, (void *) 4);
            }
            break;
        }
        case 5: {
            Actor *rec = st->target;
            Actor *actor = g_levelData->player;
            u16 idx = 0;
            Vec pos;
            GetAttachPointPositions(rec, 1, &idx, &pos, 0);
            actor->pos.x = pos.x;
            actor->pos.y = pos.y;
            actor->pos.z = pos.z;
            if (*(s32 *) rec->extraData & 0x80000000) {
                st->sfxEmitter = SpawnSfxEmitterActor(0x171, rec, 20.0f);
                st->counter = 0U;
                SwitchAnimChannel(rec, 4);
                st->state = 6U;
                BindActorEventRecord(g_scene->eventRecords, st->eventIndex, arg1, (void *) 5);
            }
            break;
        }
        case 6: {
            Actor *rec = st->target;
            Actor *actor = g_levelData->player;
            u16 idx = 0;
            Vec pos;
            RenderSlotExtraData *obj;
            GetAttachPointPositions(rec, 1, &idx, &pos, 0);
            actor->pos.x = pos.x;
            actor->pos.y = pos.y;
            actor->pos.z = pos.z;
            obj = rec->extraData;
            if ((u8) st->field02 == 0) {
                s32 tblIdx = obj->animTime;
                u8 slot = st->counter;
                s32 wordIdx = slot * 2;
                SetConfigStateWord(g_configStateIndex, wordIdx + ((u32) tblIdx < 750U));
            }
            if (obj->flags & RENDER_SLOT_ANIM_DONE) {
                if ((u8) st->field02 == 0) {
                    st->field02 = (u8) CompareConfigStateWords((s8) g_configStateIndex);
                }
                st->counter = (u8) (st->counter + 1);
                if (((u8) st->field02 != 0) || ((u8) st->counter >= 5U)) {
                    if (st->sfxEmitter != NULL) {
                        ReleasePoolNode(g_scene->actorPool, st->sfxEmitter);
                        st->sfxEmitter = NULL;
                    }
                    SwitchAnimChannel(rec, 5);
                    st->state = 9U;
                    BindActorEventRecord(g_scene->eventRecords, st->eventIndex, arg1, (void *) 8);
                } else {
                    SwitchAnimChannel(rec, 4);
                }
            }
            break;
        }
        case 9: {
            Actor *rec = st->target;
            Actor *actor = g_levelData->player;
            u16 idx = 0;
            Vec pos;
            GetAttachPointPositions(rec, 1, &idx, &pos, 0);
            actor->pos.x = pos.x;
            actor->pos.y = pos.y;
            actor->pos.z = pos.z;
            if (((RenderSlotExtraData *) rec->extraData)->animTime >= 0xFAU) {
                MotionSweep *dst = ((RenderSlotExtraData *) actor->extraData)->sweep;
                register f32 dxN, dzN;

                /* Same 3-iteration rsqrt idiom as case 3/4 above,
                 * normalized (st - actor) XZ direction - note the
                 * operand order is reversed vs. case 3/4 (st minus
                 * actor here, actor minus rec there). */
                {
                    register f32 ps_dz, ps_dx, ps_coef, ps_distsq, ps_inv, ps_tmp;
                    register const f32 *pNRCoef = &kRsqrtNRCoeffs;
                    register f32 *pSpZ = (f32 *) ((u8 *) st + 0x1C);
                    register f32 *pActorZ = (f32 *) ((u8 *) actor + 0x40);
                    register f32 *pSpX = (f32 *) ((u8 *) st + 0x18);
                    register f32 *pActorX = (f32 *) (&actor->pos);
#ifdef __MWERKS__ // clang-format off
                    ASM {
                        lfs      ps_dz, 0(pSpZ)
                        lfs      ps_tmp, 0(pActorZ)
                        fsubs    ps_dz, ps_dz, ps_tmp
                        lfs      ps_dx, 0(pSpX)
                        lfs      ps_tmp, 0(pActorX)
                        fsubs    ps_dx, ps_dx, ps_tmp
                        psq_l    ps_coef, 0(pNRCoef), 0, 0
                        fmuls    ps_tmp, ps_dz, ps_dz
                        fmadds   ps_distsq, ps_dx, ps_dx, ps_tmp
                        ps_rsqrte ps_inv, ps_distsq
                        fmuls    ps_tmp, ps_inv, ps_inv
                        ps_muls1 ps_inv, ps_inv, ps_coef
                        fnmsubs  ps_tmp, ps_tmp, ps_distsq, ps_coef
                        fmuls    ps_inv, ps_tmp, ps_inv
                        fmuls    ps_tmp, ps_inv, ps_inv
                        ps_muls1 ps_inv, ps_inv, ps_coef
                        fnmsubs  ps_tmp, ps_tmp, ps_distsq, ps_coef
                        fmuls    ps_inv, ps_tmp, ps_inv
                        fmuls    ps_tmp, ps_inv, ps_inv
                        ps_muls1 ps_inv, ps_inv, ps_coef
                        fnmsubs  ps_tmp, ps_tmp, ps_distsq, ps_coef
                        fmuls    ps_tmp, ps_tmp, ps_inv
                        fmuls    ps_dx, ps_dx, ps_tmp
                        fmuls    ps_dz, ps_dz, ps_tmp
                        fmr      dxN, ps_dx
                        fmr      dzN, ps_dz
                    }
#endif // clang-format on
                }

                dst->anchor.x = dxN;
                dst->anchor.y = (f32) 0.0f;
                dst->anchor.z = dzN;
                ResetWalkerForLaunch(actor, 0, st->launchSpeed, st->launchLift);
                st->field05 = 0U;
                {
                    u16 count = g_currentSaveSlot->snakeEscapes;
                    if (count < 0x32U) {
                        count++;
                        g_currentSaveSlot->snakeEscapes = count;
                        if (count >= 0x32U) {
                            UnlockBottleCap(0x14);
                        }
                    }
                }
                st->state = 0xAU;
            }
            break;
        }
        case 10: {
            Actor *rec = st->target;
            Actor *actor = g_levelData->player;
            u16 idx = 0;
            Vec pos;
            GetAttachPointPositions(rec, 1, &idx, &pos, 0);
            actor->pos.x = pos.x;
            actor->pos.y = pos.y;
            actor->pos.z = pos.z;
            if (*(s32 *) rec->extraData & 0x80000000) {
                SwitchAnimChannel(rec, 6);
                st->state = 0xBU;
                BindActorEventRecord(g_scene->eventRecords, st->eventIndex, arg1, (void *) 9);
            }
            break;
        }
        case 11: {
            Actor *rec = st->target;
            if ((g_levelData->player == NULL) && (*(s32 *) rec->extraData & 0x80000000)) {
                rec->pos.x = (f32) st->home.x;
                rec->pos.y = (f32) st->home.y;
                rec->pos.z = (f32) st->home.z;
                FindNearestNodeAndStoreResult(g_scene->field0x1C, &rec->pos, &rec->pos.y);
                rec->flags = (s32) (rec->flags | ACTOR_FLAG_HIDDEN);
                st->state = 0U;
            }
            break;
        }
        case 12:
            TickPieceBurstWait(arg0, arg1, st);
            break;
        case 13: {
            Actor *rec = st->target;
            if ((g_levelData->player != NULL) || (g_levelData->flags & 0x800)) {
                rec->pos.x = (f32) st->home.x;
                rec->pos.y = (f32) st->home.y;
                rec->pos.z = (f32) st->home.z;
                FindNearestNodeAndStoreResult(g_scene->field0x1C, &rec->pos, &rec->pos.y);
                rec->flags = (s32) (rec->flags | ACTOR_FLAG_HIDDEN);
                st->state = 0U;
            } else if (*(s32 *) rec->extraData & 0x80000000) {
                rec->flags = (s32) (rec->flags | ACTOR_FLAG_HIDDEN);
                st->timer = (f32) ((20.0f * MTRandomFloat()) + 15.0f);
                st->state = 0xCU;
            }
            break;
        }
        case 14: {
            Actor *rec = st->target;
            if ((g_levelData->player != NULL) || (g_levelData->flags & 0x800)) {
                rec->pos.x = (f32) st->home.x;
                rec->pos.y = (f32) st->home.y;
                rec->pos.z = (f32) st->home.z;
                FindNearestNodeAndStoreResult(g_scene->field0x1C, &rec->pos, &rec->pos.y);
                rec->flags = (s32) (rec->flags | ACTOR_FLAG_HIDDEN);
                st->state = 0U;
            } else if (*(s32 *) rec->extraData & 0x80000000) {
                SwitchAnimChannel(rec, 0);
                st->counter = 0U;
                st->state = 0xFU;
            }
            break;
        }
        case 15: {
            Actor *rec = st->target;
            s32 *flags = (s32 *) rec->extraData;
            f32 dt = arg0->frameDt;
            if ((g_levelData->player != NULL) || (g_levelData->flags & 0x800)) {
                rec->pos.x = (f32) st->home.x;
                rec->pos.y = (f32) st->home.y;
                rec->pos.z = (f32) st->home.z;
                FindNearestNodeAndStoreResult(g_scene->field0x1C, &rec->pos, &rec->pos.y);
                rec->flags = (s32) (rec->flags | ACTOR_FLAG_HIDDEN);
                st->state = 0U;
            } else {
                f32 vz = 0.5f * rec->rot[2].z;
                rec->pos.x = (f32) ((0.5f * rec->rot[2].x * dt) + rec->pos.x);
                rec->pos.z = (f32) ((vz * dt) + rec->pos.z);
                FindNearestNodeAndStoreResult(g_scene->field0x1C, &rec->pos, &rec->pos.y);
                if (*flags & 0x80000000) {
                    u8 count;
                    *flags &= 0x7FFFFFFF;
                    count = st->counter + 1;
                    st->counter = count;
                    if (count < 3U) {
                        SwitchAnimChannel(rec, 0);
                    } else {
                        SwitchAnimChannel(rec, 6);
                        st->state = 0x10U;
                    }
                }
            }
            break;
        }
        case 16: {
            Actor *rec = st->target;
            if ((g_levelData->player != NULL) || (g_levelData->flags & 0x800)) {
                rec->pos.x = (f32) st->home.x;
                rec->pos.y = (f32) st->home.y;
                rec->pos.z = (f32) st->home.z;
                FindNearestNodeAndStoreResult(g_scene->field0x1C, &rec->pos, &rec->pos.y);
                rec->flags = (s32) (rec->flags | ACTOR_FLAG_HIDDEN);
                st->state = 0U;
            } else if (*(s32 *) rec->extraData & 0x80000000) {
                rec->flags = (s32) (rec->flags | ACTOR_FLAG_HIDDEN);
                st->timer = (f32) ((20.0f * MTRandomFloat()) + 15.0f);
                st->state = 0xCU;
            }
            break;
        }
        }
    }

    AdvanceAnimTimerAndEvaluate(st->target, arg0->frameDt);
    st->field03 = 0U;
    if ((u8) st->field05 != 0) {
        ((RenderSlotExtraData *) g_levelData->player->extraData)->pose = 8;
    }
    return 0;
}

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
    burst->flags &= ~(ACTOR_FLAG_HIDDEN_TREE | ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
    burst->flags |= ACTOR_FLAG_DYNAMIC;
    burst->param2 = g_actorTable[296]->param2;
    InitCtxSubtypeAndAllocExtraData(burst, ACTOR_CODE_38);
    burstExtra = burst->extraData;
    burstExtra->value = value;
    burstExtra->timer = 3.0f;
    piece = burstExtra->pieces;
    for (i = 0; i < BURST_PIECE_COUNT; i++, piece++) {
        SinCosPoly(&piece->headingSin, &piece->headingCos, 6.2831855f * MTRandomFloat());
        SinCosPoly(&piece->tumbleSin, &piece->tumbleCos, 6.2831855f * MTRandomFloat());
        SinCosPoly(&piece->pitchSin, &piece->pitchCos, 0.5236f * MTRandomFloat() + 1.04f);
        SinCosPoly(&piece->spinSin, &piece->spinCos, 2.0f * (MTRandomFloat() - 0.5f));
        piece->pos.x = 0.5f * piece->headingCos;
        piece->pos.y = 0.0f;
        piece->pos.z = 0.5f * piece->headingSin;
        piece->length = 0.05f * MTRandomFloat() + 0.05f;
        piece->width = 0.01f * MTRandomFloat() + 0.01f;
        piece->speed = 3.0f * MTRandomFloat() + 3.0f;
    }
}

/**
 * @note Address: 0x8004B898
 * @note Size: 0x64C
 * @note Match: 96.85% (fuzzy)
 *
 * Sub-state 12 of ACTOR_CODE_SNAKE, waiting for the level to be clear of its
 * player (otherwise back to sub-state 0): counts the state's timer down by
 * the frame time and, once it is out, makes the target burst into pieces.
 * Most of the time (a draw under 0.7f) the target is set on the
 * ground, turned to face away from the camera and goes to sub-state 13;
 * otherwise it is turned a random way about the spawner's position (a
 * direction drawn until it is long enough) and goes to sub-state 14 with a
 * sound. Either way the target starts its animation and a burst of pieces
 * (SpawnBurstOnTarget) is made over it.
 *
 * NonMatching: register numbering, and retail reads the state's target again
 * where this keeps the first read.
 */
void TickPieceBurstWait(Scene *scene, Actor *actor, SnakeState *state) {
    Actor *target = state->target;
    RenderSlotExtraData *targetExtra = target->extraData;
    f32 dx;
    f32 dz;
    f32 lenSq;
    f32 targetX;
    f32 targetZ;

    if (g_levelData->player != NULL || (g_levelData->flags & 0x800)) {
        state->state = 0;
        return;
    }
    state->timer = state->timer - scene->frameDt;
    if (state->timer > 0.0f) {
        return;
    }
    if (MTRandomFloat() < 0.7f) {
        state->state = 13;
        FindNearestNodeAndStoreResult(g_scene->field0x1C, &target->pos, &target->pos.y);
        dx = -scene->activeView->camera.forward.x;
        dz = -scene->activeView->camera.forward.z;
        lenSq = dz * dz + dx * dx;
        if (!(lenSq < 0.0001f)) {
            f32 inv = FastInvSqrt(lenSq);

            dz = dz * inv;
            dx = dx * inv;
            target->rot[0].x = dz;
            target->rot[0].y = 0.0f;
            target->rot[0].z = -dx;
            target->rot[1].x = 0.0f;
            target->rot[1].y = 1.0f;
            target->rot[1].z = 0.0f;
            target->rot[2].x = dx;
            target->rot[2].y = 0.0f;
            target->rot[2].z = dz;
        }
        target->flags &= ~ACTOR_FLAG_HIDDEN;
        targetExtra->flags |= RENDER_SLOT_ANIM_HOLD;
        SwitchAnimChannel(target, 1);
        SpawnBurstOnTarget(target, state->burstValue);
        return;
    }
    lenSq = 0.0f;
    targetX = target->pos.x;
    targetZ = target->pos.z;
    while (lenSq < 0.01f) {
        dx = (2.0f * MTRandomFloat() + actor->pos.x) - 1.0f - targetX;
        dz = (2.0f * MTRandomFloat() + actor->pos.z) - 1.0f - targetZ;
        lenSq = dx * dx + dz * dz;
    }
    {
        f32 inv = FastInvSqrt(lenSq);

        dz = dz * inv;
        dx = dx * inv;
    }
    target->rot[0].x = dz;
    target->rot[0].y = 0.0f;
    target->rot[0].z = -dx;
    target->rot[2].x = dx;
    target->rot[2].y = 0.0f;
    target->rot[2].z = dz;
    target->flags &= ~ACTOR_FLAG_HIDDEN;
    targetExtra->flags |= RENDER_SLOT_ANIM_HOLD;
    SwitchAnimChannel(target, 2);
    FindNearestNodeAndStoreResult(g_scene->field0x1C, &target->pos, &target->pos.y);
    state->state = 14;
    SpawnBurstOnTarget(target, state->burstValue);
    PlaySfxAtPositionB(0x16F, &target->pos, 20.0f);
}

/**
 * @note Address: 0x8004BEE4
 * @note Size: 0x398
 * @note Match: 97.69% (fuzzy)
 *
 * Starts the burst of pieces (ACTOR_CODE_38) of ACTOR_CODE_SNAKE's sub-state 17:
 * the target actor starts its second animation (held at its end) and loses
 * its 0x40 flag, a sound plays, and a burst actor is made on the target's
 * extents, position and scale. Its 64 pieces start half a unit from the
 * burst's centre in random directions with random sizes and speeds (the first
 * three turning angles drawn at random, the fourth a small spin) and a three
 * second timer. Then the target is moved two units to the player's side of
 * it, turned to face the player (flat), and the pad's event is started.
 */
void SpawnPieceBurst(Scene *scene, Actor *actor, SnakeState *state) {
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
    target->flags &= ~ACTOR_FLAG_HIDDEN;
    PlaySfxAtPositionB(0x16F, &target->pos, 20.0f);
    state->state = 2;
    value = state->burstValue;
    burst = AllocActor(3, (u32) target, -1);
    burst->extentMin = target->extentMin;
    burst->extentMax = target->extentMax;
    burst->pos = target->pos;
    burst->scale = target->scale;
    burst->drawKind = 12;
    burst->flags &= ~(ACTOR_FLAG_HIDDEN_TREE | ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
    burst->flags |= ACTOR_FLAG_DYNAMIC;
    burst->param2 = g_actorTable[296]->param2;
    InitCtxSubtypeAndAllocExtraData(burst, ACTOR_CODE_38);
    burstExtra = burst->extraData;
    burstExtra->value = value;
    burstExtra->timer = 3.0f;
    piece = burstExtra->pieces;
    for (i = 0; i < BURST_PIECE_COUNT; i++, piece++) {
        SinCosPoly(&piece->headingSin, &piece->headingCos, 6.2831855f * MTRandomFloat());
        SinCosPoly(&piece->tumbleSin, &piece->tumbleCos, 6.2831855f * MTRandomFloat());
        SinCosPoly(&piece->pitchSin, &piece->pitchCos, 0.5236f * MTRandomFloat() + 1.04f);
        SinCosPoly(&piece->spinSin, &piece->spinCos, 2.0f * (MTRandomFloat() - 0.5f));
        piece->pos.x = 0.5f * piece->headingCos;
        piece->pos.y = 0.0f;
        piece->pos.z = 0.5f * piece->headingSin;
        piece->length = 0.05f * MTRandomFloat() + 0.05f;
        piece->width = 0.01f * MTRandomFloat() + 0.01f;
        piece->speed = 3.0f * MTRandomFloat() + 3.0f;
    }
    dx = player->pos.x - target->pos.x;
    dz = player->pos.z - target->pos.z;
    if (0.0f == dx && 0.0f == dz) {
        target->pos.x = player->pos.x - 2.0f;
        target->pos.z = player->pos.z;
    } else {
        f32 inv = FastInvSqrt(dx * dx + dz * dz);

        dx = dx * inv;
        dz = dz * inv;
        target->pos.x = player->pos.x - 2.0f * dx;
        target->pos.z = player->pos.z - 2.0f * dz;
    }
    target->rot[0].x = dz;
    target->rot[0].y = 0.0f;
    target->rot[0].z = -dx;
    target->rot[2].x = dx;
    target->rot[2].y = 0.0f;
    target->rot[2].z = dz;
    BindActorEventRecord(g_scene->eventRecords, state->eventIndex, actor, (void *) 1);
}

/**
 * @note Address: 0x8004C27C
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Stores two raw floats into the actor's own extra-data buffer at
 * +0x3C/+0x40. Reached only through g_actorEventOpcodeTable via
 * game/ForwardScaledAngleParams1.c, which forwards a raw argSlots value
 * and a degrees-to-radians-converted argSlots float as the 2nd/3rd
 * args.
 */
void SetActorExtraDataFloatFields0x3CAnd0x40(Actor *actor, f32 a, f32 b) {
    void *extraData = actor->extraData;
    *(f32 *) ((u8 *) extraData + 0x3C) = a;
    *(f32 *) ((u8 *) extraData + 0x40) = b;
}

/**
 * @note Address: 0x8004C28C
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Byte-for-byte identical shape to
 * game/ActorCounterByte0x1D_1.c's DecrementActorCounterByte0x1D_1
 * at a different address: decrements the actor's own extra-data +0x1D
 * byte counter by 1. Reached only through g_actorEventOpcodeTable via
 * game/ActorEventHandlerCluster_8002B608.c.
 */
void DecrementActorCounterByte0x1D_3(Actor *actor) {
    u8 *extraData = actor->extraData;
    extraData[0x1D] -= 1;
}

/**
 * @note Address: 0x8004C2A0
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Sibling of DecrementActorCounterByte0x1D_3 above
 * (retail-contiguous, immediately following it): increments the same
 * byte counter instead. Reached only through g_actorEventOpcodeTable
 * via game/ActorEventHandlerCluster_8002B608.c.
 */
void IncrementActorCounterByte0x1D_3(Actor *actor) {
    u8 *extraData = actor->extraData;
    extraData[0x1D] += 1;
}

/**
 * @note Address: 0x8004C2B4
 * @note Size: 0x140
 * @note Match: 100% (fuzzy)
 *
 * Calls InitCtxSubtypeAndAllocExtraData(arg1, ACTOR_CODE_SNAKE), then initializes arg1's own +0x74 substruct:
 * clears +0x1C, caches arg0/arg2/farg0/farg1 into +0x24/+0x2C/+0x34/+0x38,
 * sets fixed +0x3C/+0x40 constants (3.0f/-1.0f), copies 3 f32 fields from
 * arg0 (+0x38/+0x3C/+0x40 -> +0x44/+0x48/+0x4C), and sets +0x50 to
 * `10.0f*MTRandomFloat+2.0f`. ORs flag bits into both arg0's and arg1's own
 * +0x10 flags words, then selects a fixed ARGB color constant for +0x30 based
 * on arg0's own +0x74 substruct's own +0x78 u16 field (11/12/15, else a
 * default). Returns arg1. Real struct/field names and function name
 * unconfirmed.
 */
void *InitSnake(void *arg0, void *arg1, s32 arg2, f32 farg0, f32 farg1) {
    void *sub;
    void *outer;
    u16 kind;

    outer = *(void **) ((u8 *) arg0 + 0x74);
    InitCtxSubtypeAndAllocExtraData(arg1, ACTOR_CODE_SNAKE);
    sub = *(void **) ((u8 *) arg1 + 0x74);
    *(s8 *) ((u8 *) sub + 0x1C) = 0;
    *(void **) ((u8 *) sub + 0x24) = arg0;
    *(s32 *) ((u8 *) sub + 0x2C) = arg2;
    *(f32 *) ((u8 *) sub + 0x34) = farg0;
    *(f32 *) ((u8 *) sub + 0x38) = farg1;
    *(f32 *) ((u8 *) sub + 0x3C) = 3.0f;
    *(f32 *) ((u8 *) sub + 0x40) = -1.0f;
    *(f32 *) ((u8 *) sub + 0x44) = *(f32 *) ((u8 *) arg0 + 0x38);
    *(f32 *) ((u8 *) sub + 0x48) = *(f32 *) ((u8 *) arg0 + 0x3C);
    *(f32 *) ((u8 *) sub + 0x4C) = *(f32 *) ((u8 *) arg0 + 0x40);
    *(f32 *) ((u8 *) sub + 0x50) = 10.0f * MTRandomFloat() + 2.0f;
    *(s32 *) ((u8 *) arg0 + 0x10) |= 0x40;
    *(s32 *) ((u8 *) arg1 + 0x10) |= 4;
    kind = *(u16 *) ((u8 *) outer + 0x78);
    switch (kind) {
    case 11:
        *(s32 *) ((u8 *) sub + 0x30) = 0x821432FF;
        break;
    case 12:
        *(s32 *) ((u8 *) sub + 0x30) = 0xC3C6C8FF;
        break;
    case 15:
        *(s32 *) ((u8 *) sub + 0x30) = 0x464646FF;
        break;
    default:
        *(s32 *) ((u8 *) sub + 0x30) = 0x148232FF;
        break;
    }
    return arg1;
}
