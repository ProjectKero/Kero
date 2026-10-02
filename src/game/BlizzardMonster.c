#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/Actor.h"
#include "game/MathConstants.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif
#include "game/SetPositionVelocityRotateCallbackField.h"
#include "game/RotatePositionVelocityByFixedAngle.h"
#include "m2c_macros.h"
#include "game/ActorCounterByte0x1E_2.h"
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
#include "game/SinCosPoly.h"
#include "game/SpawnSfxEmitterActor.h"
#include "game/StartWalkerLaunch.h"
#include "game/SceneCamera.h"
#include "game/TickActorCode1C.h"
#include "game/TickActorCode1CIdle.h"
#include "game/TickActorCode1CSwirl.h"
#include "game/UpdateWobbleSpring.h"
#include "game/fn_80134C74.h"
#include "game/ActorType8ExtraData.h"
#include "game/AllocActor.h"
#include "game/AllocChildActorWithShapeRecordBuffer.h"
#include "game/AppendActorHistoryEntry.h"
#include "game/DolphinRuntimeState.h"
#include "game/InitActorCode1C.h"
#include "game/ReleaseActorPoolNode.h"
#include "game/RenderSlotFlags.h"
#include "game/SetActorExtraDataShortField0x28.h"
































void TickActorCode1CFunnelA(void *unused, ActorCode1CPart *part);


void TickActorCode1CFunnelB(void *unused, ActorCode1CPart *part);


void TickActorCode1CFace(void *unused, ActorCode1CPart *part);

/**
 * @note Address: 0x80058300
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Byte-identical shape to game/SetActorSubStateAnglesAt0x6C.c,
 * offset group +0x80/+0x84/+0x88 instead. Called from
 * game/ActorEventHandlerCluster_8002BCB4.c's OpSetActorSubStateAnglesAt0x80.
 */
void SetActorSubStateAnglesAt0x80(Actor *ctx, f32 pitchDeg, f32 value, f32 yawDeg) {
    void *sub = ctx->extraData;

    *(f32 *) ((u8 *) sub + 0x80) = DEG_TO_RAD(1.0f) * pitchDeg;
    *(f32 *) ((u8 *) sub + 0x84) = value;
    *(f32 *) ((u8 *) sub + 0x88) = DEG_TO_RAD(1.0f) * yawDeg;
}

/**
 * @note Address: 0x80058320
 * @note Size: 0xA0
 * @note Match: 69.7% (fuzzy)
 *
 * First-time decompile of a previously fully-unclaimed gap, called by
 * game/ForwardSpawnEffectParams.c's own OpForwardSpawnEffectParams.
 * Computes a normalized 2D direction from `a`'s own position
 * (+0x38/+0x40) toward (b, c) via a real 3-iteration Newton-Raphson-
 * refined inverse-sqrt (same `kRsqrtNRCoeffs` {3.0f, 0.5f} pair as
 * game/TickActorCode06.c's own RefineSqrt3/game/ComputeNormalizedXZDelta.c -
 * this variant stops one step earlier, returning the raw reciprocal
 * instead of multiplying back by the input to get a plain sqrt),
 * converts `e` (degrees) to radians, and appends a new entry
 * `{-dirA, dirB, d, angle}` into a ring buffer at `a`'s own +0x74
 * pointer (16-byte-stride array starting at +0x1C, cursor byte at
 * +0x23), then advances the cursor. Real Gekko paired-single SIMD,
 * hand-transcribed directly from disasm.
 *
 * NonMatching, 14 raw diffs, all register/scheduling: the `kRsqrtNRCoeffs`
 * pointer materializes one instruction later than retail, and the
 * `mgr`/`ring`/`idx` pointer-math trio picks different physical registers
 * (entry's own register does match). Same class of gap as game/
 * TransformAndNormalizeVectors.c's own documented residual - an external
 * symbol's `@sda21` relocation is only accepted by this compiler as part
 * of ordinary C-level codegen, never literally inside an `ASM{}` block, so
 * the exact retail schedule can't be forced from source. Logic/values
 * fully correct (all 46 target instructions present in matching order).
 */
void fn_80058320(register Actor *a, register f32 b, register f32 c, register f32 d, register f32 e) {
    register f32 angle, y, coefLo, tmp, dirA, dirB, magSq;
    register const f32 *pCoef = &kRsqrtNRCoeffs;
    register u8 *mgr, *entry, *ring;
    register u32 idx;

    coefLo = DEG_TO_RAD(1.0f);
#ifdef __MWERKS__ // clang-format off
    ASM {
        lfs       dirA, 0x40(a)
        lfs       dirB, 0x38(a)
        fneg      angle, e
        fsubs     dirA, c, dirA
        lwz       mgr, 0x74(a)
        fsubs     dirB, b, dirB
        addi      ring, mgr, 0x1c
        fmuls     y, dirA, dirA
        lbz       idx, 0x23(mgr)
        fmuls     angle, coefLo, angle
        psq_l     coefLo, 0(pCoef), 0, 0
        fmadds    magSq, dirB, dirB, y
        slwi      idx, idx, 4
        add       entry, ring, idx
        ps_rsqrte y, magSq
        fmuls     tmp, y, y
        ps_muls1  y, y, coefLo
        fnmsubs   tmp, tmp, magSq, coefLo
        fmuls     y, tmp, y
        fmuls     tmp, y, y
        ps_muls1  y, y, coefLo
        fnmsubs   tmp, tmp, magSq, coefLo
        fmuls     y, tmp, y
        fmuls     tmp, y, y
        ps_muls1  y, y, coefLo
        fnmsubs   tmp, tmp, magSq, coefLo
        fmuls     tmp, tmp, y
        fmuls     dirA, dirA, tmp
        fmuls     dirB, dirB, tmp
        fneg      y, dirA
        stfs      y, 0xc(entry)
        stfs      dirB, 0x10(entry)
        stfs      d, 0x14(entry)
        stfs      angle, 0x18(entry)
        lbz       a, 0x7(ring)
        addi      idx, a, 0x1
        stb       idx, 0x7(ring)
    }
#endif // clang-format on
}

/**
 * @note Address: 0x800583C0
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * First-time decompile of a previously fully-unclaimed gap. Looks up an
 * entry in a table of pointers at `a + 0x68` (real table/field shape
 * unconfirmed) and stores `&RotatePositionVelocityByFixedAngle`'s own
 * address into that entry's own +0x14 field - a callback-pointer
 * initializer. `RotatePositionVelocityByFixedAngle` itself returns s32,
 * hence the explicit function-pointer cast below - the slot's own
 * declared type is still unconfirmed.
 *
 * The table is written as `((u8 **) (a + 0x68))[b]`: indexing from a base
 * that already has the constant added is what gives retail's `add` then
 * immediate-offset `lwz`; `((u8 **) a)[b + 0x1A]` folds the constant into
 * the index instead.
 */
void SetPositionVelocityRotateCallbackField(s32 a, s32 b) {
    u8 *entry = ((u8 **) ((u8 *) a + 0x68))[b];

    *(void (**)(void)) (entry + 0x14) = (void (*)(void)) RotatePositionVelocityByFixedAngle;
}

/**
 * @note Address: 0x800583DC
 * @note Size: 0x64
 * @note Match: 94.12% (fuzzy)
 *
 * First-time decompile of a previously fully-unclaimed gap. Registered
 * as a callback-pointer via game/SetPositionVelocityRotateCallbackField.c (that file's own +0x14
 * table-entry field) - real caller/args not confirmed beyond this
 * function's own leaf-function register usage (`a`=r3, `b`=r4, no
 * prologue). Struct shapes of both `a` and `b` otherwise unconfirmed.
 * Always returns 1 (a real `li r3,0x1`/live-to-`blr` return, not a
 * void function - confirmed via disasm; m2c-style reading of the raw
 * disasm alone had first mistaken this for a dead/unused register).
 *
 * Rotates `b`'s own position (+0x1c/+0x24) around `a`'s own pivot point
 * (+0x88/+0x90) by a shared, fixed angle (cos `0.956305f`, sin
 * `0.292372f` - real owner/updater of these 2 globals not found
 * yet), then separately rotates `b`'s own +0x28/+0x30 vector pair
 * (e.g. a velocity) by the same angle with no translation:
 *   dx = b.x - a.pivotX;  dy = b.y - a.pivotY;
 *   b.x = dx*cos + dy*sin + a.pivotX;
 *   b.y = dy*cos - dx*sin + a.pivotY;  (a.pivotY re-read fresh here,
 *                                       not reused from the dy calc -
 *                                       matches retail's own 2nd real
 *                                       `lfs` of the same field)
 *   b.vx = b.vx*cos + b.vy*sin;
 *   b.vy = b.vy*cos - b.vx*sin;   (using the ORIGINAL b.vx, per retail's
 *                                  own real evaluation order - both new
 *                                  values are computed before either is
 *                                  stored)
 *
 * Residual (16/25 instructions): a pure whole-function
 * register-preference tie - every instruction/operand/constant
 * matches, only which register holds which live value differs.
 */
s32 RotatePositionVelocityByFixedAngle(void *a, void *b) {
    f32 pivotX = M2C_FIELD(a, f32 *, 0x88);
    f32 pivotY = M2C_FIELD(a, f32 *, 0x90);
    f32 dx = M2C_FIELD(b, f32 *, 0x1C) - pivotX;
    f32 dy = M2C_FIELD(b, f32 *, 0x24) - pivotY;
    f32 c = 0.956305f;
    f32 s = 0.292372f;
    f32 tmp = dx * c + pivotX;

    tmp = dy * s + tmp;
    M2C_FIELD(b, f32 *, 0x1C) = tmp;

    tmp = dy * c + M2C_FIELD(a, f32 *, 0x90);
    tmp = tmp - dx * s;
    M2C_FIELD(b, f32 *, 0x24) = tmp;

    {
        f32 vy = M2C_FIELD(b, f32 *, 0x30);
        f32 vx = M2C_FIELD(b, f32 *, 0x28);
        f32 newVx = vy * s;
        f32 newVy = vx * s;

        newVx = vx * c + newVx;
        newVy = vy * c - newVy;
        M2C_FIELD(b, f32 *, 0x28) = newVx;
        M2C_FIELD(b, f32 *, 0x30) = newVy;
    }
    return 1;
}

/**
 * @note Address: 0x80058440
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Byte-for-byte identical shape to
 * game/ResetLevelExitGlobalsGroupB.c's
 * ResetActorCounterByte0x1EToOne_1, at a different address: sets
 * the actor's own extra-data +0x1E byte counter to 1, then returns
 * the new value.
 */
s32 ResetActorCounterByte0x1EToOne_2(Actor *actor) {
    u8 *extraData = actor->extraData;
    extraData[0x1E] = 1;
    return extraData[0x1E];
}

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
            if (body->unkC4 > 0.0f) {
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
                if (body->unkCC > 0.0f) {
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
            face->rot[0].y = 0.0f;
            face->rot[0].z = -nx;
            face->rot[1].x = 0.0f;
            face->rot[1].y = 1.0f;
            face->rot[1].z = 0.0f;
            face->rot[2].x = nx;
            face->rot[2].y = 0.0f;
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
        if (frac < 0.0f) {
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
        launchDir.y = 0.0f;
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

/**
 * @note Address: 0x80058BFC
 * @note Size: 0x194
 * @note Match: 100% (fuzzy)
 *
 * The pooled float constants (11.0f, 15.5f, 0.0f, 14.0f) are plain literals
 * now that this file owns the pool.
 * The 4th (14.0f) needed a 2nd fix stacked on top of naming it:
 * naming alone flipped a commutative fmuls's operand order (retail: `fmuls
 * f1, f1, f31`; naming-only: `fmuls f1, f31, f1`) - computing `angleScale =
 * 14.0f * arg2->0xB0` as its own named local BEFORE the final
 * multiply (rather than inlining the whole product expression) fixed the
 * operand order too, Needed a wobbleA/wobbleB variable-name swap around the
 * SinCosPoly call to fix a register-allocation tie-break (m2c's own naming
 * didn't match which physical register MWCC picked for which loaded value -
 * swapping the two local variables' names, with no change in program meaning,
 * fixed it byte-for-byte). Kept the M2C_FIELD-style raw offset math (rather
 * than named-field struct access) - an equivalent-looking hand-written
 * rewrite using local temporaries changed MWCC's register scheduling enough
 * to regress the match.
 *
 * Advances a decaying spring/wobble oscillator: arg2->0xBC/0xC0 are a pair of
 * linearly-growing phase accumulators (+11*speed and +15.5*speed per call,
 * where speed = arg0->4), arg2->0xAC is a countdown that's decremented by
 * speed*old-0xBC each call. While the countdown is still positive, rotates
 * the (0xA4,0xA8) wobble-offset vector by SinCosPoly(speed * speed*old-0xC0)
 * and adds the rotated, countdown- scaled result onto arg1's own
 * +0x38/+0x3C/+0x40 (a position/transform, likely the disc's visual offset)
 * via a level-global sub-struct (g_levelData->0x294) - +0x3C additionally
 * involves an arg2->0xB0/0xB4 coefficient pair. Once the countdown expires,
 * resets the wobble state (0xB8/0xAC/0xC8 to 0, mode bytes 0/3 to 2, 3 u16
 * counters to 0, re-seeds 0xA4/0xA8 from 0x54/0x58) and dispatches
 * fn_80134C74(g_scene->0x44, arg2->0xF8, arg1, 2) - the same
 * g_scene->0x44 first-argument shape as StartActorEvent's dispatch calls
 * (see game/StartHitReaction.c), and exactly adjacent to it in.text
 * (0x80134C74..0x80134D70), suggesting a sibling dispatch function - not
 * independently identified. Real struct/field names and arg0/arg1/arg2's true
 * roles unconfirmed; game context (a disc-flinging game) makes a disc
 * "wobble" effect plausible but unverified. 1 caller found (0x800584DC),
 * still unclaimed.
 */
void UpdateWobbleSpring(ActorTick *arg0, Actor *arg1, ActorCode1CBody *arg2) {
    f32 spC;
    f32 sp8;
    f32 speed;
    f32 oldPhase1;
    f32 wobbleA;
    f32 oldPhase2;
    f32 wobbleB;
    f32 countdown;
    f32 decay;
    f32 angleMul;
    void *level294;

    speed = M2C_FIELD(arg0, f32 *, 4);
    oldPhase1 = M2C_FIELD(arg2, f32 *, 0xBC);
    decay = speed * oldPhase1;
    level294 = g_levelData->player;
    angleMul = speed * M2C_FIELD(arg2, f32 *, 0xC0);
    M2C_FIELD(arg2, f32 *, 0xBC) = (f32) ((11.0f * speed) + oldPhase1);
    M2C_FIELD(arg2, f32 *, 0xC0) = (f32) ((15.5f * speed) + M2C_FIELD(arg2, f32 *, 0xC0));
    oldPhase2 = M2C_FIELD(arg2, f32 *, 0xAC);
    if (oldPhase2 > decay) {
        M2C_FIELD(arg2, f32 *, 0xAC) = (f32) (oldPhase2 - decay);
        countdown = M2C_FIELD(arg2, f32 *, 0xAC);
        wobbleA = M2C_FIELD(arg2, f32 *, 0xA4);
        wobbleB = M2C_FIELD(arg2, f32 *, 0xA8);
        SinCosPoly(&sp8, &spC, speed * angleMul);
        M2C_FIELD(arg2, f32 *, 0xA4) = (f32) ((wobbleA * spC) + (wobbleB * sp8));
        M2C_FIELD(arg2, f32 *, 0xA8) = (f32) ((wobbleB * spC) - (wobbleA * sp8));
        M2C_FIELD(level294, f32 *, 0x38) = (f32) ((M2C_FIELD(arg2, f32 *, 0xA4) * countdown) + M2C_FIELD(arg1, f32 *, 0x38));
        M2C_FIELD(level294, f32 *, 0x40) = (f32) ((M2C_FIELD(arg2, f32 *, 0xA8) * countdown) + M2C_FIELD(arg1, f32 *, 0x40));
        {
            f32 angleScale = 14.0f * M2C_FIELD(arg2, f32 *, 0xB0);
            M2C_FIELD(level294, f32 *, 0x3C) = (f32) ((M2C_FIELD(arg2, f32 *, 0xB4) * (angleScale * countdown)) + M2C_FIELD(arg1, f32 *, 0x3C));
        }
        return;
    }
    M2C_FIELD(arg2, f32 *, 0xB8) = 0.0f;
    M2C_FIELD(arg2, f32 *, 0xAC) = 0.0f;
    M2C_FIELD(arg2, f32 *, 0xC8) = 0.0f;
    M2C_FIELD(arg2, s8 *, 0) = 2;
    M2C_FIELD(arg2, s8 *, 3) = 2;
    M2C_FIELD(arg2, s16 *, 0x7E) = 0;
    M2C_FIELD(arg2, s16 *, 0x8E) = 0;
    M2C_FIELD(arg2, s16 *, 0x9E) = 0;
    M2C_FIELD(arg2, f32 *, 0xA4) = (f32) M2C_FIELD(arg2, f32 *, 0x54);
    M2C_FIELD(arg2, f32 *, 0xA8) = (f32) M2C_FIELD(arg2, f32 *, 0x58);
    fn_80134C74(g_scene->eventRecords, M2C_FIELD(arg2, s32 *, 0xF8), arg1, (void *) 2);
}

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

/**
 * @note Address: 0x80059068
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Byte-for-byte identical shape to
 * game/ActorCounterByte0x1D_1.c's DecrementActorCounterByte0x1D_1
 * at a different address: decrements the actor's own extra-data +0x1D
 * byte counter by 1. Reached only through g_actorEventOpcodeTable via
 * game/ActorEventHandlerCluster_8002BD84.c.
 */
void DecrementActorCounterByte0x1D_5(Actor *actor) {
    u8 *extraData = actor->extraData;
    extraData[0x1D] -= 1;
}

/**
 * @note Address: 0x8005907C
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Sibling of DecrementActorCounterByte0x1D_5 above
 * (retail-contiguous, immediately following it): increments the same
 * byte counter instead. Reached only through g_actorEventOpcodeTable
 * via game/ActorEventHandlerCluster_8002BD84.c.
 */
void IncrementActorCounterByte0x1D_5(Actor *actor) {
    u8 *extraData = actor->extraData;
    extraData[0x1D] += 1;
}

/* Gives `part` a copy of `owner` and a child to show `shape` with, driven
 * by `tick`. */
static inline void StartActorCode1CPart(Actor *owner, ActorCode1CBody *body, ActorCode1CPart *part, u16 shape,
                                        void (*tick)(void *, ActorCode1CPart *)) {
    Actor *copy = AllocActor(3, (u32) owner, -1);
    ActorType8Kind12Data *childExtra;

    copy->param2 = owner->param2;
    copy->vecA = owner->vecA;
    copy->vecB = owner->vecB;
    copy->pos = owner->pos;
    copy->rot[0] = owner->rot[0];
    copy->rot[1] = owner->rot[1];
    copy->rot[2] = owner->rot[2];
    copy->scale = owner->scale;
    copy->flags &= 0x9FFFFFFF;
    copy->flags |= 0x40;
    part->copy = copy;
    part->copy->flags |= 0x18100000;
    part->child = AllocChildActorWithShapeRecordBuffer((s32) part->copy);
    part->child->flags |= 0x100000;
    childExtra = (ActorType8Kind12Data *) part->child->extraData;
    part->copy->param2 = shape;
    part->body = body;
    part->shape = shape;
    part->step = 0;
    childExtra->callback = (void (*)(void *, void *, s32, void *)) tick;
    childExtra->callbackArg = part;
    tick((u8 *) childExtra + 0x10, part);
}

/**
 * @note Address: 0x80059090
 * @note Size: 0x614
 *
 * Makes `owner` a code 0x1C actor: the Blizzard Monster of the ice stage
 * (the only stage using it is ice2): a tornado with one big eye and a
 * jagged mouth. Three animated pieces, each a copy of the owner with a
 * child that shows one shape index at a time: the face (slots 50-59, ten
 * poses, each the head, the eye with its black pupil and the mouth) and two
 * layers of swirling funnel (slots 60-63 and 64-67, four sizes each, in
 * rest, squashed and stretched forms; 68 is a small glint). The 19
 * g_actorTable slots in `slots` become the shape indices the pieces choose
 * from, `param` is kept and a sound emitter is started.
 */
Actor *InitActorCode1C(Actor *owner, ActorCode1CSlots *slots, s32 param) {
    u8 *extra;
    ActorCode1CBody *body;
    Actor *shapeActor;
    s32 i;

    InitCtxSubtypeAndAllocExtraData(owner, 0x1C);
    extra = (u8 *) owner->extraData;
    body = (ActorCode1CBody *) (extra + 0x1C);
    body->paused = 0;
    body->unk02 = 0;
    body->mode = 0;
    body->pose = 0;
    body->prevPose = 0;
    body->launchCount = 0;
    for (i = 0; i < 19; i++) {
        shapeActor = g_actorTable[slots->shapes[i] - 1];
        body->shapes[i] = shapeActor->param2;
    }
    StartActorCode1CPart(owner, body, &body->funnelA, body->shapes[14], TickActorCode1CFunnelA);
    body->funnelA.copy->vecA = shapeActor->vecA;
    body->funnelA.copy->vecB = shapeActor->vecB;
    StartActorCode1CPart(owner, body, &body->funnelB, body->shapes[10], TickActorCode1CFunnelB);
    body->funnelB.copy->vecA = shapeActor->vecA;
    body->funnelB.copy->vecB = shapeActor->vecB;
    StartActorCode1CPart(owner, body, &body->face, body->shapes[0], TickActorCode1CFace);
    body->face.copy->vecA = shapeActor->vecA;
    body->face.copy->vecB = shapeActor->vecB;
    body->state = 0;
    body->param = param;
    body->sfx = SpawnSfxEmitterActor(0xE6, owner, 20.0f);
    owner->flags |= 0x100000;
    return owner;
}

/* The end of every piece's tick: the child's two history entries, the
 * outgoing shape held for `hold` seconds and the new one, then the shape
 * becomes the current one. */
static inline void ShowActorCode1CShape(ActorCode1CPart *part, u16 oldShape, u16 shape, f32 hold) {
    Actor *child = part->child;

    fn_8002F588(child);
    AppendActorHistoryEntry(child, oldShape, 0, hold);
    AppendActorHistoryEntry(child, shape, 0, 0.0f);
    SetActorExtraDataShortField0x28(child, 1);
    part->shape = shape;
}

/**
 * @note Address: 0x800596A4
 * @note Size: 0x348
 *
 * The tick of the first funnel layer, which cycles through its four sizes
 * (shapes[10..13]). Which it shows next depends on the body's mode and the
 * step it has reached, and it records which size that is (body->pose, with
 * the one before in body->prevPose).
 */
void TickActorCode1CFunnelA(void *unused, ActorCode1CPart *part) {
    f32 hold = 0.033333335f;
    ActorCode1CBody *body = part->body;
    u16 oldShape = part->shape;
    u16 shape = oldShape;
    u16 next;

    switch (body->mode) {
    case 0:
        switch (part->step) {
        case 0:
            shape = body->shapes[13];
            hold = 0.40000004f;
            body->prevPose = body->pose;
            body->pose = 3;
            break;
        case 1:
            shape = body->shapes[10];
            hold = 0.40000004f;
            body->prevPose = body->pose;
            body->pose = 0;
            break;
        }
        next = part->step + 1;
        part->step = next;
        if (next == 2) {
            part->step = 0;
        }
        break;
    case 1:
        switch (part->step) {
        case 0:
            shape = body->shapes[13];
            hold = 0.40000004f;
            body->prevPose = body->pose;
            body->pose = 3;
            break;
        case 1:
            shape = body->shapes[10];
            hold = 0.40000004f;
            body->prevPose = body->pose;
            body->pose = 0;
            break;
        case 2:
            shape = body->shapes[10];
            hold = 0.36666667f;
            body->prevPose = body->pose;
            body->pose = 0;
            break;
        case 3:
            shape = body->shapes[11];
            hold = 0.20000002f;
            body->prevPose = body->pose;
            body->pose = 1;
            break;
        case 4:
            shape = body->shapes[11];
            hold = 0.20000002f;
            body->prevPose = body->pose;
            body->pose = 1;
            break;
        case 5:
            shape = body->shapes[12];
            hold = 0.13333334f;
            body->prevPose = body->pose;
            body->pose = 2;
            break;
        case 6:
            shape = body->shapes[12];
            hold = 0.33333334f;
            body->prevPose = body->pose;
            body->pose = 2;
            break;
        }
        if (part->step < 7) {
            part->step++;
        }
        break;
    case 2:
        switch (part->step) {
        case 0:
            shape = body->shapes[12];
            hold = 0.40000004f;
            body->prevPose = body->pose;
            body->pose = 2;
            break;
        }
        break;
    case 3:
        switch (part->step) {
        case 0:
            shape = body->shapes[12];
            hold = 0.40000004f;
            body->prevPose = body->pose;
            body->pose = 2;
            break;
        case 1:
            shape = body->shapes[10];
            hold = 0.20000002f;
            body->prevPose = body->pose;
            body->pose = 0;
            break;
        case 2:
            shape = body->shapes[11];
            hold = 0.16666667f;
            body->prevPose = body->pose;
            body->pose = 1;
            break;
        case 3:
            shape = body->shapes[10];
            hold = 0.16666667f;
            body->prevPose = body->pose;
            body->pose = 0;
            break;
        case 4:
            shape = body->shapes[10];
            hold = 0.3f;
            body->prevPose = body->pose;
            body->pose = 0;
            break;
        default:
            body->mode = 0;
            part->step = 0;
            break;
        }
        if (part->step < 5) {
            part->step++;
        }
        break;
    }
    ShowActorCode1CShape(part, oldShape, shape, hold);
}

/**
 * @note Address: 0x800599EC
 * @note Size: 0x258
 *
 * The tick of the second funnel layer: the first one's sizes and timing,
 * without the size bookkeeping.
 */
void TickActorCode1CFunnelB(void *unused, ActorCode1CPart *part) {
    f32 hold = 0.033333335f;
    ActorCode1CBody *body = part->body;
    u16 oldShape = part->shape;
    u16 shape = oldShape;
    u16 next;

    switch (body->mode) {
    case 0:
        switch (part->step) {
        case 0:
            hold = 0.40000004f;
            shape = body->shapes[13];
            break;
        case 1:
            hold = 0.40000004f;
            shape = body->shapes[10];
            break;
        }
        next = part->step + 1;
        part->step = next;
        if (next == 2) {
            part->step = 0;
        }
        break;
    case 1:
        switch (part->step) {
        case 0:
            hold = 0.40000004f;
            shape = body->shapes[13];
            break;
        case 1:
            hold = 0.40000004f;
            shape = body->shapes[10];
            break;
        case 2:
            hold = 0.36666667f;
            shape = body->shapes[10];
            break;
        case 3:
            hold = 0.20000002f;
            shape = body->shapes[11];
            break;
        case 4:
            hold = 0.20000002f;
            shape = body->shapes[11];
            break;
        case 5:
            hold = 0.13333334f;
            shape = body->shapes[12];
            break;
        case 6:
            hold = 0.33333334f;
            shape = body->shapes[12];
            break;
        }
        if (part->step < 7) {
            part->step++;
        }
        break;
    case 2:
        switch (part->step) {
        case 0:
            hold = 0.40000004f;
            shape = body->shapes[12];
            break;
        }
        break;
    case 3:
        switch (part->step) {
        case 0:
            hold = 0.40000004f;
            shape = body->shapes[12];
            break;
        case 1:
            hold = 0.20000002f;
            shape = body->shapes[10];
            break;
        case 2:
            hold = 0.16666667f;
            shape = body->shapes[11];
            break;
        case 3:
            hold = 0.16666667f;
            shape = body->shapes[10];
            break;
        case 4:
            hold = 0.3f;
            shape = body->shapes[10];
            break;
        default:
            body->mode = 0;
            part->step = 0;
            break;
        }
        if (part->step < 5) {
            part->step++;
        }
        break;
    }
    ShowActorCode1CShape(part, oldShape, shape, hold);
}

/**
 * @note Address: 0x80059C44
 * @note Size: 0x310
 *
 * The tick of the face: steps through its ten poses (shapes[0..9]) for the
 * body's current mode.
 */
void TickActorCode1CFace(void *unused, ActorCode1CPart *part) {
    f32 hold = 0.033333335f;
    ActorCode1CBody *body = part->body;
    u16 oldShape = part->shape;
    u16 shape = oldShape;
    u16 next;

    switch (body->mode) {
    case 0:
        switch (part->step) {
        case 0:
            hold = 0.20000002f;
            shape = body->shapes[1];
            break;
        case 1:
            hold = 0.20000002f;
            shape = body->shapes[2];
            break;
        case 2:
            hold = 0.20000002f;
            shape = body->shapes[3];
            break;
        case 3:
            hold = 0.20000002f;
            shape = body->shapes[0];
            break;
        }
        next = part->step + 1;
        part->step = next;
        if (next == 4) {
            part->step = 0;
        }
        break;
    case 1:
        switch (part->step) {
        case 0:
            hold = 0.20000002f;
            shape = body->shapes[1];
            break;
        case 1:
            hold = 0.20000002f;
            shape = body->shapes[2];
            break;
        case 2:
            hold = 0.20000002f;
            shape = body->shapes[3];
            break;
        case 3:
            hold = 0.20000002f;
            shape = body->shapes[0];
            break;
        case 4:
            hold = 0.36666667f;
            shape = body->shapes[4];
            break;
        case 5:
            hold = 0.20000002f;
            shape = body->shapes[5];
            break;
        case 6:
            hold = 0.20000002f;
            shape = body->shapes[6];
            break;
        case 7:
            hold = 0.13333334f;
            shape = body->shapes[7];
            break;
        case 8:
            hold = 0.33333334f;
            shape = body->shapes[8];
            break;
        }
        if (part->step < 9) {
            part->step++;
        }
        break;
    case 2:
        switch (part->step) {
        case 0:
            hold = 0.10000001f;
            shape = body->shapes[7];
            break;
        case 1:
            hold = 0.10000001f;
            shape = body->shapes[9];
            break;
        case 2:
            hold = 0.10000001f;
            shape = body->shapes[7];
            break;
        case 3:
            hold = 0.10000001f;
            shape = body->shapes[8];
            break;
        }
        next = part->step + 1;
        part->step = next;
        if (next == 4) {
            part->step = 0;
        }
        break;
    case 3:
        switch (part->step) {
        case 0:
            hold = 0.10000001f;
            shape = body->shapes[7];
            break;
        case 1:
            hold = 0.10000001f;
            shape = body->shapes[9];
            break;
        case 2:
            hold = 0.10000001f;
            shape = body->shapes[7];
            break;
        case 3:
            hold = 0.10000001f;
            shape = body->shapes[8];
            break;
        case 4:
            hold = 0.10000001f;
            shape = body->shapes[7];
            break;
        case 5:
            hold = 0.10000001f;
            shape = body->shapes[6];
            break;
        case 6:
            hold = 0.10000001f;
            shape = body->shapes[4];
            break;
        case 7:
            hold = 0.10000001f;
            shape = body->shapes[0];
            break;
        default:
            body->mode = 0;
            part->step = 0;
            break;
        }
        if (part->step < 8) {
            part->step++;
        }
        break;
    }
    ShowActorCode1CShape(part, oldShape, shape, hold);
}
