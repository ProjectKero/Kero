#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "doom/z_zone.h"
#include "game/ActivateSceneView.h"
#include <stdlib.h>
#include "game/Actor.h"
#include "game/AdvanceThrowResultOutcome.h"
#include "game/CalcProjectileRange.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/DolphinRuntimeState.h"
#include "game/FastSqrt.h"
#include "game/FireActorMovementEvent.h"
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/GetTextureCacheSlot.h"
#include "game/IndexedElementArray.h"
#include "game/MotionSweep.h"
#include "game/OctreeCollision.h"
#include "game/OrbitSceneViewCamera.h"
#include "game/PsVec.h"
#include "game/RenderPipelineState.h"
#include "game/ResolvedCourseHandle.h"
#include "game/Scene.h"
#include "game/SceneViewHelpers.h"
#include "game/SetActorReactionKindAndSwitchAnim.h"
#include "game/SetScaleRecordType.h"
#include "game/SetupStrokePlayTurnState.h"
#include "game/SetupVec3AddPairedSingle.h"
#include "game/ShapeRecord.h"
#include "game/DrawItemListSetup.h"
#include "game/SharedConstants.h"
#include "game/SinCosPoly.h"
#include "game/StartActorEvent.h"
#include "game/SteerActorWithStick.h"
#include "game/StateByte8029C142Cluster.h"
#include "game/TurnPlayerTowardTarget.h"
#include "game/Vec3NormalizeH.h"
#include "game/FindProjectileGroundHits.h"

#pragma inline_max_size(10000)
#pragma inline_max_total_size(100000)

extern u8 lbl_8016E4F0[0x20];
extern f32 lbl_8016900C[8];

/* Where a scripted throw starts and which way it faces: the tee position,
 * and the facing as (x, z) with the frog's basis built from it. */
static inline void SetStrokePlayScriptedShot(u8 *ctx, Actor *anim, f32 teeX, f32 teeZ, f32 faceX, f32 faceZ, f32 negFaceX) {
    f32 height;

    *(f32 *) (ctx + 0x354) = teeX;
    *(f32 *) (ctx + 0x35C) = teeZ;
    *(f32 *) (ctx + 0x358) = lbl_8029E8B4;
    FindNearestNodeAndStoreResult(g_scene->field0x1C, ctx + 0x354, &height);
    *(f32 *) (ctx + 0x358) = height;
    *(f32 *) (ctx + 0x30C) = lbl_8029E964;
    *(f32 *) (ctx + 0x38C) = kStateFieldC150Zero;
    *(f32 *) (ctx + 0x324) = faceX;
    *(f32 *) (ctx + 0x32C) = faceZ;
    anim->rot[0].x = faceZ;
    anim->rot[0].z = negFaceX;
    anim->rot[2].x = faceX;
    anim->rot[2].z = faceZ;
    anim->rot[1].y = lbl_8029E8B4;
    anim->rot[2].y = kStateFieldC150Zero;
    anim->rot[0].y = kStateFieldC150Zero;
    anim->rot[1].z = kStateFieldC150Zero;
    anim->rot[1].x = kStateFieldC150Zero;
}

/* The next player after the active one that has not finished, wrapping
 * round (and flagging the wrap in ctx[0x77A]); 0 when everyone has. */
static inline s32 PickNextStrokePlayPlayer(u8 *ctx) {
    LevelData *lv = (LevelData *) ctx;
    s32 i;
    s32 next;
    s32 current = lv->activePlayer;

    if (lv->playerCount > 1) {
        next = current + 1;
        ctx[0x77A] = 0;
        for (i = 0; i < lv->playerCount; i++) {
            if (next >= lv->playerCount) {
                next -= lv->playerCount;
                ctx[0x77A] = 1;
            }
            if (lv->players[next].field0x16 == 0) {
                return next;
            }
            next++;
        }
    } else {
        ctx[0x77A] = 1;
    }
    return 0;
}

/**
 * @note Address: 0x80092EF0
 * @note Size: 0xD98
 *
 * `lbl_8016E4BC[0]`, stroke play's turn setup, twin of attract mode's
 * SetupBallisticPowerTurnState. Does nothing while no throw is pending
 * (`g_strokePlayThrowKind` 0). On its first call it ends the previous turn
 * (restoring the frog's saved pose, counting the turn and picking the next
 * unfinished player), flags the other players' actors as hidden, points the
 * scene view at the active player and works out the launch: scripted tee
 * spots and facings for the throw kinds 1, 2, 9, 19 and 20, then the
 * launch speed by CalcProjectileSpeed, scaled by the player's power level and
 * lowered until the throw reaches the target without hitting the ground.
 * Afterwards, while the active player's pad is live, the pad stick steers
 * the frog.
 *
 * NonMatching: register numbering only. The instruction stream is
 * identical to retail's (it saves the same r19 to r31), but retail keeps the
 * scene in r31, the pad in r30 and the context in r29, and numbers the
 * texture loop's pointers from r19 up; declaration order does not move them.
 */
s32 SetupStrokePlayTurnState(void *ctx_, PadSlot *pad) {
    Scene *scene = g_scene;
    u8 *ctx = (u8 *) ctx_;
    LevelData *lv = (LevelData *) ctx_;

    switch (g_strokePlayThrowKind) {
    case 0:
        return -1;
    }

    if (lv->phaseFrames == 0) {
        if (*(void **) (ctx + 0x7B0) != NULL) {
            Z_Free(*(void **) (ctx + 0x7B0));
            *(void **) (ctx + 0x7B0) = NULL;
        }
        if (lv->finishedCount == lv->playerCount) {
            g_nextGameStateIndex = 9;
            g_gameStateFlags |= 0x1000;
            return -1;
        }

        if (lv->flags & 0x10400000) {
            SetScaleRecordType(*(ScaleRecord **) (ctx + 0x85F4), 0, 0);
            ctx[0x778] = 6;
            *(f32 *) (ctx + 0x8604) = kStateFieldC150Zero;

            if (lv->flags & 0x20) {
                Actor *frog = lv->players[lv->activePlayer].field0x24;

                frog->pos = *(Vec *) (ctx + 0x780);
                frog->rot[0] = *(Vec *) (ctx + 0x78C);
                frog->rot[1] = *(Vec *) (ctx + 0x798);
                frog->rot[2] = *(Vec *) (ctx + 0x7A4);
                TurnPlayerTowardTarget(ctx, lv->activePlayer);
            }

            if (!(lv->flags & 0x400000)) {
                ctx[0xF] = ctx[0xF] + 1;
                lv->activePlayer = PickNextStrokePlayPlayer(ctx);
            }

            lv->flags &= 0xED9FC11F;
            if (ctx[0x77A] != 0) {
                if (lv->finishedCount == 0) {
                    *(u16 *) (ctx + 0x2CC) = 0x3E8;
                } else {
                    if (*(u16 *) (ctx + 0x2CC) > 0x3E8) {
                        *(u16 *) (ctx + 0x2CC) = 0x384;
                    } else {
                        *(u16 *) (ctx + 0x2CC) = *(u16 *) (ctx + 0x2CC) - 0x64;
                    }
                    ctx[0x803] = ctx[0x803] + 1;
                }
            }

            {
                u8 *rec = ctx + (lv->activePlayer * 0xA0) + 0x14;
                s8 countdown;

                ctx[0x77B] = 0;
                countdown = rec[0x80];

                if (countdown > 0) {
                    rec[0x80] = 0;
                    rec[0x76] = countdown;
                    rec[0x77] = 6;
                    AdvanceThrowResultOutcome(countdown);
                }
            }
            if (g_resolvedCourseHandle.hazardSoundSlot != 0) {
                StartActorEvent((s32) g_scene->eventRecords, g_resolvedCourseHandle.hazardSoundSlot, NULL, ctx[0xF]);
            }
        }

        {
            s32 i;
            s32 active;
            u8 *cur = ctx + 0x14;

            ctx[(lv->activePlayer * 0xA0) + 0x84] = 3;
            active = lv->activePlayer;
            for (i = 0; i < lv->playerCount; i++) {
                if (i == active) {
                    (*(Actor **) (cur + 4))->flags &= ~(0x20000000 | 0x40);
                    if (*(Actor **) (cur + 8) != NULL) {
                        (*(Actor **) (cur + 8))->flags &= ~(0x20000000 | 0x40);
                    }
                    if (*(Actor **) (cur + 0xC) != NULL) {
                        (*(Actor **) (cur + 0xC))->flags &= ~(0x20000000 | 0x40);
                    }
                    (*(Actor **) (cur + 0x10))->flags &= ~(0x20000000 | 0x40);
                } else {
                    (*(Actor **) (cur + 4))->flags |= 0x20000000 | 0x40;
                    if (*(Actor **) (cur + 8) != NULL) {
                        (*(Actor **) (cur + 8))->flags |= 0x20000000 | 0x40;
                    }
                    if (*(Actor **) (cur + 0xC) != NULL) {
                        (*(Actor **) (cur + 0xC))->flags |= 0x20000000 | 0x40;
                    }
                    (*(Actor **) (cur + 0x10))->flags |= 0x20000000 | 0x40;
                }
                (*(Actor **) (cur + 0x14))->flags |= 0x20000000 | 0x40;
                cur += 0xA0;
            }
        }

        {
            u8 *rec = ctx + (lv->activePlayer * 0xA0) + 0x14;
            Actor *anim;
            Actor *child1;
            SceneView *view;
            s32 slot;

            rec[0] = rec[1];
            anim = *(Actor **) (rec + 0x10);
            child1 = *(Actor **) (rec + 4);
            *(u8 **) ((u8 *) anim->extraData + 0x118) = rec + 0x40;

            slot = ctx[0x803];
            if (g_actorTable[6] != NULL) {
                ShapeRecord *shape = g_scene->shapeTable->entries[g_actorTable[6]->shapeIndex].shape;
                ShapePrimitive *prim = &shape->firstPrimitive;
                s32 j;

                if (slot > 7) {
                    slot = 7;
                }
                for (j = 0; j < shape->primitiveCount; j++) {
                    DrawItemList *texSlot = GetTextureCacheSlot(g_renderState.texBindingCache, prim->textureId);

                    texSlot->defaultChanColor.rgba.r = lbl_8016E4F0[slot * 4];
                    texSlot->defaultChanColor.rgba.g = lbl_8016E4F0[slot * 4 + 1];
                    texSlot->defaultChanColor.rgba.b = lbl_8016E4F0[slot * 4 + 2];
                    prim = (ShapePrimitive *) ((u8 *) prim + prim->size);
                }
            }

            SetActorReactionKindAndSwitchAnim(*(s32 *) (rec + 4), 0);
            if (*(Actor **) (rec + 8) != NULL) {
                SetActorReactionKindAndSwitchAnim(*(s32 *) (rec + 8), 0);
            }
            if (*(Actor **) (rec + 0xC) != NULL) {
                SetActorReactionKindAndSwitchAnim(*(s32 *) (rec + 0xC), 0);
            }
            FireActorMovementEvent(anim, 0);
            lv->flags &= 0xBFFFFFFC;
            view = ActivateSceneView(scene, 0);
            view->status = 1;
            fn_800BDA6C(view);
            SetupVec3AddPairedSingle(view, child1, kStateFieldC150Zero, lbl_8029E8B4, kStateFieldC150Zero);
            OrbitSceneViewCamera(view, &child1->rot[2], 1);
            *(Vec *) (ctx + 0x318) = anim->pos;

            switch (g_strokePlayThrowKind) {
            case 1:
                SetStrokePlayScriptedShot(ctx, anim, lbl_8029E95C, lbl_8029E960, lbl_8029E968, lbl_8029E96C, lbl_8029E970);
                break;
            case 2:
                SetStrokePlayScriptedShot(ctx, anim, lbl_8029E974, lbl_8029E978, lbl_8029E97C, lbl_8029E980, lbl_8029E984);
                break;
            case 9:
                SetStrokePlayScriptedShot(ctx, anim, lbl_8029E988, lbl_8029E98C, lbl_8029E990, lbl_8029E994, lbl_8029E998);
                break;
            case 19:
                SetStrokePlayScriptedShot(ctx, anim, lbl_8029E99C, lbl_8029E9A0, lbl_8029E9A4, lbl_8029E9A8, lbl_8029E9AC);
                break;
            case 20:
                SetStrokePlayScriptedShot(ctx, anim, lbl_8029E9B0, lbl_8029E9B4, lbl_8029E9B8, lbl_8029E9BC, lbl_8029E9C0);
                break;
            }

            *(f32 *) (ctx + 0x324) = anim->rot[2].x;
            *(f32 *) (ctx + 0x328) = kStateFieldC150Zero;
            *(f32 *) (ctx + 0x32C) = anim->rot[2].z;
            NormalizeVec3(ctx + 0x324);
            ScaleVec((Vec *) (ctx + 0x330), (Vec *) (ctx + 0x2E8), lbl_8029E8B8 * *(f32 *) (ctx + 0x2F4));

            *(f32 *) (ctx + 0x310) = *(f32 *) ((u8 *) anim->extraData + 0x18);
            *(f32 *) (ctx + 0x30C) = lbl_8029E920;
            *(f32 *) (ctx + 0x300) = CalcProjectileSpeed(lbl_8029E898 * *(f32 *) (rec + 0x24), *(f32 *) (ctx + 0x30C), *(f32 *) (ctx + 0x310));
            *(f32 *) (ctx + 0x300) = *(f32 *) (ctx + 0x300) * lbl_8016900C[rec[0x67]];
            if (*(s32 *) (ctx + 0x29C) == 0xC) {
                *(f32 *) (ctx + 0x300) = *(f32 *) (ctx + 0x300) * lbl_8029E94C;
            }
            *(f32 *) (ctx + 0x304) = *(f32 *) (ctx + 0x300);

            switch (g_strokePlayThrowKind) {
            case 1:
                *(f32 *) (ctx + 0x300) = lbl_8029E9C4;
                break;
            case 2:
                *(f32 *) (ctx + 0x300) = lbl_8029E8B0;
                break;
            case 9:
                *(f32 *) (ctx + 0x300) = lbl_8029E9C8;
                break;
            case 19:
                *(f32 *) (ctx + 0x300) = lbl_8029E9CC;
                break;
            case 20:
                *(f32 *) (ctx + 0x300) = lbl_8029E9D0;
                break;
            }

            *(f32 *) (ctx + 0x388) = kStateFieldC150Zero;
            *(f32 *) (ctx + 0x314) = *(f32 *) (rec + 0x4C);
            {
                f32 dist;
                Vec delta;
                u8 *teePos;

                SubVec(&delta, (Vec *) (ctx + 0x318), (Vec *) (ctx + 0x2DC));
                dist = ComputeXZDistance(&delta.x);
                if (dist < lbl_8029E8A4) {
                    lv->flags |= 1;
                } else {
                    lv->flags &= ~1;
                }

                teePos = ctx + 0x354;
                for (;;) {
                    s32 done = 1;

                    if (CalcProjectileRange(*(f32 *) (ctx + 0x300), *(f32 *) (ctx + 0x30C), *(f32 *) (ctx + 0x310)) > dist) {
                        f32 sinV;
                        f32 cosV;
                        f32 dz;
                        f32 gate;

                        dz = *(f32 *) (ctx + 0x2E0) - *(f32 *) (ctx + 0x31C);
                        SinCosPoly(&sinV, &cosV, -*(f32 *) (ctx + 0x30C));
                        gate = lbl_8029E8A4 * (cosV * (dist * sinV) - cosV * (dz * cosV));
                        if (gate > kStateFieldC150Zero) {
                            f32 quotient = (lbl_8029E8C4 * *(f32 *) (ctx + 0x310)) / gate;

                            *(f32 *) (ctx + 0x300) = dist * FastSqrt(quotient);
                            if (!(lv->flags & 1)) {
                                if (*(f32 *) (ctx + 0x300) > *(f32 *) (ctx + 0x304)) {
                                    *(f32 *) (ctx + 0x300) = *(f32 *) (ctx + 0x304);
                                } else if (*(f32 *) (ctx + 0x30C) < lbl_8029E8C8) {
                                    u16 hitStep;

                                    if (*(void **) (ctx + 0x378) == NULL) {
                                        *(void **) (ctx + 0x378) = CreateIndexedElementArray(0xC, 0x100, 0x40);
                                    }
                                    if (FindProjectileGroundHits((MotionSweep *) (ctx + 0x300), teePos, &hitStep) > 0 && hitStep < *(s16 *) (ctx + 0x37C)) {
                                        done = 0;
                                        *(f32 *) (ctx + 0x30C) = *(f32 *) (ctx + 0x30C) - lbl_8029E8CC;
                                    }
                                }
                            }
                        }
                    }
                    if (done) {
                        break;
                    }
                }
            }

            if (*(void **) (ctx + 0x378) != NULL) {
                FreeIndexedElementArray(*(void **) (ctx + 0x378));
                *(void **) (ctx + 0x378) = NULL;
            }
            *(s32 *) (ctx + 0x294) = 0;
            lv->phaseFrames = lv->phaseFrames + 1;
        }
    }

    if (pad == NULL || ctx[1] != 1 || (pad->trg & 0x100)) {
        return 1;
    }

    {
        s32 magX = abs(pad->prevStickX) - 4;
        s32 magY = abs(pad->prevStickY) - 4;

        if (magX > 0 || magY > 0) {
            if (pad->prevStickX < 0) {
                magX = -magX;
            }
            if (pad->prevStickY < 0) {
                magY = -magY;
            }
        } else {
            magX = 0;
            magY = 0;
        }
        SteerActorWithStick(lv->players[lv->activePlayer].field0x18[0], magX, magY, g_scene->activeView);
    }
    return -1;
}
