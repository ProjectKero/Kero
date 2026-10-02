#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "doom/z_zone.h"
#include "game/Actor.h"
#include "game/AddPlayerSlotCounterDelta.h"
#include "game/AimReactionTable.h"
#include "game/AlignedMtx44.h"
#include "game/BuildRotationMatrices.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/ComputeNormalizedXZDelta.h"
#include "game/DispatchStrokePlayAimReaction.h"
#include "game/FireActorMovementEvent.h"
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/GetReflectionAngle.h"
#include "game/InitPadRumbleChannelTable.h"
#include "game/InitRumbleChannelPattern.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/IsModelAnimPastMarker.h"
#include "game/IsScaleRecordFinished.h"
#include "game/MotionSweep.h"
#include "game/PlayUISound.h"
#include "game/PsVec.h"
#include "game/ResolvedCourseHandle.h"
#include "game/RotatePoint.h"
#include "game/ScaleRecord.h"
#include "game/Scene.h"
#include "game/SetActorExtraDataFields0x114And0x7E.h"
#include "game/SetActorReactionKindAndSwitchAnim.h"
#include "game/SetSlotModeFlag.h"
#include "game/SetTargetIdAndFlag.h"
#include "game/SetupVec3AddPairedSingle.h"
#include "game/SharedConstants.h"
#include "game/StartActorEvent.h"
#include "game/StartRandomLob.h"
#include "game/StartSceneViewFollow.h"
#include "game/StartSceneViewRebound.h"
#include "game/StartWalkerSweep.h"
#include "game/StartWalkerSweepUnscaled.h"
#include "game/Vec3NormalizeH.h"
#include "game/fabsf.h"
#include "game/fn_8001149C.h"
#include "game/RewindActorSnapshot.h"
#include "game/fn_8004F678.h"
#include "game/fn_800BCBF8.h"
#include "game/StartSceneViewReactionShot.h"

/* Sets how every part of the active player's frog (rec+4, +8, +0xC) reacts. */
#define SET_FROG_REACTION(rec, kind)                                                   \
    do {                                                                               \
        SetActorReactionKindAndSwitchAnim(*(s32 *) ((rec) + 4), (kind));               \
        if (*(Actor **) ((rec) + 8) != NULL) {                                         \
            SetActorReactionKindAndSwitchAnim(*(s32 *) ((rec) + 8), (kind));           \
        }                                                                              \
        if (*(Actor **) ((rec) + 0xC) != NULL) {                                       \
            SetActorReactionKindAndSwitchAnim(*(s32 *) ((rec) + 0xC), (kind));         \
        }                                                                              \
    } while (0)

/**
 * @note Address: 0x80091460
 * @note Size: 0x9DC
 *
 * `lbl_8016E4BC[3]`, stroke play's twin of attract mode's
 * DispatchAttractModeAimReaction: the per-frame reaction to where the
 * thrown frog (`anim`) is. On its first call it saves the frog's position and
 * basis at `ctx+0x780`, picks a reaction kind (a sweep launch, a random lob,
 * or an unscaled sweep, by the throw's flags and power) and sets the frog's
 * parts to it. Every call then measures the distance to the aim target,
 * ends the phase (4) once the result banner has had its time, and reacts to
 * the frog's state (`anim->extraData[0x7A]`, 31 of them) by steering the scene
 * view camera: follow it, rebound after it, rank its position, or swing the
 * view around it.
 */
s32 DispatchStrokePlayAimReaction(void *ctx_, PadSlot *pad, f32 dt) {
    u8 *ctx = (u8 *) ctx_;
    LevelData *lv = (LevelData *) ctx_;
    u8 *rec = ctx + (lv->activePlayer * 0xA0) + 0x14;
    Actor *anim = *(Actor **) (rec + 0x10);
    Actor *child1 = *(Actor **) (rec + 4);
    SceneView *actor = g_scene->activeView;
    Actor *childB = *(Actor **) (rec + 0x14);
    AlignedMtx44 rotMtx;
    Vec dir;
    Vec delta;
    Vec pos;
    Vec distDelta;

    if (lv->phaseFrames == 0) {
        s32 soundEvent;
        s32 kind;

        *(Vec *) (ctx + 0x780) = anim->pos;
        *(Vec *) (ctx + 0x78C) = anim->rot[0];
        *(Vec *) (ctx + 0x798) = anim->rot[1];
        *(Vec *) (ctx + 0x7A4) = anim->rot[2];
        ((u16 *) anim->extraData)[0x114 / 2] = 0;
        SetupVec3AddPairedSingle(actor, anim, kStateFieldC150Zero, lbl_8029E8B4, kStateFieldC150Zero);
        actor->status = 4;

        if (lv->flags & 1) {
            SET_FROG_REACTION(rec, 5);
            kind = 6;
            StartWalkerSweep(anim, (MotionSweep *) (ctx + 0x300), ctx + 0x460);
            soundEvent = 0x12E;
        } else if (*(f32 *) (ctx + 0x468) < lbl_8029E8D4) {
            lv->flags |= 0x80;
            SET_FROG_REACTION(rec, 4);
            kind = 4;
            StartRandomLob(anim, (MotionSweep *) (ctx + 0x300));
            soundEvent = 0x12F;
        } else {
            f32 threshold = lbl_8029E8F8;

            if (*(s32 *) (ctx + 0x29C) == 8) {
                threshold = lbl_8029E8FC;
            }
            if (*(f32 *) (ctx + 0x300) >= *(f32 *) (ctx + 0x304) && *(f32 *) (ctx + 0x468) >= threshold) {
                *(f32 *) (ctx + 0x468) = lbl_8029E8B4;
                lv->flags |= 0x100;
                SET_FROG_REACTION(rec, 3);
                kind = 0;
                soundEvent = 0x130;
            } else {
                SET_FROG_REACTION(rec, 2);
                kind = 2;
                soundEvent = 0x12E;
            }
            StartWalkerSweepUnscaled(anim, (MotionSweep *) (ctx + 0x300), ctx + 0x460);
        }

        {
            s16 *row = lbl_801693F4[rec[3]];

            SetActorExtraDataFields0x114And0x7E(*(Actor **) (rec + 4), row[kind], row[kind + 1]);
        }
        PlaySfxAtPositionB(soundEvent, &child1->pos, lbl_8029E898);
        lv->flags &= ~0x1C;
        ctx[0x779] = 0;
        lv->phaseFrames = lv->phaseFrames + 1;
    }

    SubVec(&distDelta, (Vec *) (ctx + 0x2DC), &anim->pos);
    lv->players[lv->activePlayer].targetDistance = ComputeDistance3D(&distDelta.x);

    if (lv->flags & 0x20) {
        if (ctx[0x778] != 3) {
            ctx[0x778] = 3;
            *(f32 *) (ctx + 0x8608) = kStateFieldC150Zero;
            PlayUISound(0x13C);
            if (g_resolvedCourseHandle.hazardSoundSlot != 0) {
                StartActorEvent(g_scene->eventRecords, g_resolvedCourseHandle.hazardSoundSlot, (void *) 9, 0);
            }
        }
        if (((u8 *) anim->extraData)[0x7A] != 6) {
            *(f32 *) (ctx + 0x8608) = *(f32 *) (ctx + 0x8608) + dt;
            if (*(f32 *) (ctx + 0x8608) > lbl_8029E900 || IsScaleRecordFinished(*(ScaleRecord **) (ctx + 0x85F4)) != 0) {
                fn_8004F678();
                return 4;
            }
        }
    }

    if (lv->flags & 0x200) {
        switch (((u8 *) anim->extraData)[0x7A]) {
        case 4:
        case 6:
            break;
        case 5:
        default:
            lv->flags &= ~0x200;
            break;
        }
    }

    if ((lv->flags & 0x80000000) && (s32) ctx[0x47D] == 0) {
        lv->flags &= 0x7FFFFFFF;
    }

    if (!(lv->flags & 0x400)) {
        if ((lv->flags & 0x02000000) && ((u8 *) anim->extraData)[0x7A] != 0x1E) {
            f32 diff = *(f32 *) (ctx + 0x8614) - actor->unk33C;

            if (fabsf(diff) > lbl_8029E904) {
                actor->unk33C = lbl_8029E8DC * diff + actor->unk33C;
            } else {
                lv->flags &= ~0x02000000;
            }
        }

        switch (((u8 *) anim->extraData)[0x7A]) {
        case 1:
            if (IsModelAnimPastMarker(child1) == 1) {
                *(void **) (ctx + 0x7B0) = Z_Malloc(0x1000);
                ctx[0x802] = 0;
                ctx[0x800] = 0;
                *(Actor **) (ctx + 0x294) = anim;
                SetTargetIdAndFlag(childB, 1);
                if (lv->flags & 1) {
                    FireActorMovementEvent(anim, 3);
                    PlaySfxAtPositionB(0x144, &childB->pos, lbl_8029E898);
                    if (*(s8 *) (rec + 0x7D) >= 0) {
                        InitRumbleChannelPattern(g_padRumbleChannels, *(s8 *) (rec + 0x7D), lbl_8029E908, lbl_8029E90C, lbl_8029E910, kStateFieldC150Zero);
                    }
                } else {
                    FireActorMovementEvent(anim, 2);
                    PlaySfxAtPositionB(lbl_801647A4[*(u16 *) ((u8 *) anim->extraData + 0x78)], &childB->pos, lbl_8029E898);
                    if (*(s8 *) (rec + 0x7D) >= 0) {
                        if (lv->flags & 0x80) {
                            InitRumbleChannelPattern(g_padRumbleChannels, *(s8 *) (rec + 0x7D), lbl_8029E908, lbl_8029E90C, lbl_8029E910, kStateFieldC150Zero);
                        } else if (lv->flags & 0x100) {
                            InitRumbleChannelPattern(g_padRumbleChannels, *(s8 *) (rec + 0x7D), lbl_8029E908, lbl_8029E914, lbl_8029E910, kStateFieldC150Zero);
                        } else {
                            InitRumbleChannelPattern(g_padRumbleChannels, *(s8 *) (rec + 0x7D), lbl_8029E908, lbl_8029E918, lbl_8029E910, kStateFieldC150Zero);
                        }
                    }
                }
                SetSlotModeFlag(ctx + 0x460, 0);
            }
            break;

        case 6:
            if (actor->status != 1) {
                StartSceneViewFollow(actor, anim, 1);
            } else if (lv->flags & 0x20) {
                if (ctx[0x778] != 3) {
                    ctx[0x778] = 3;
                    AddPlayerSlotCounterDelta(1, 1);
                    PlayUISound(0x13C);
                }
            } else {
                if (!(lv->flags & 0x200)) {
                    lv->flags |= 0x200;
                    *(f32 *) (ctx + 0x8610) = kStateFieldC150Zero;
                } else if (*(f32 *) (ctx + 0x8610) < lbl_8029E8B4) {
                    *(f32 *) (ctx + 0x8610) = lbl_8029E8A4 * dt + *(f32 *) (ctx + 0x8610);
                    if (*(f32 *) (ctx + 0x8610) > lbl_8029E8B4) {
                        *(f32 *) (ctx + 0x8610) = lbl_8029E8B4;
                    }
                }
                if (actor->unk33C > lbl_8029E91C) {
                    actor->unk33C = actor->unk33C - lbl_8029E8BC;
                }
                if (actor->unk334 > lbl_8029E920) {
                    actor->unk334 = actor->unk334 - lbl_8029E924;
                }

                {
                    f32 dot;

                    dir.x = anim->rot[2].x;
                    dir.y = kStateFieldC150Zero;
                    dir.z = anim->rot[2].z;
                    NormalizeVec3(&dir);
                    if (ComputeNormalizedXZDelta(&delta, &anim->pos, &actor->camera.eye) <= lbl_8029E928) {
                        AddVec(&actor->camera.eye, &dir, &anim->pos);
                    } else {
                        dot = DotVec(&delta, &dir);
                        if (dot < lbl_8029E92C) {
                            CrossVec(&delta, &dir, &delta);
                            NormalizeVec3(&delta);
                            dot = GetReflectionAngle(dot);
                            AxisAngleToMtx44(rotMtx.m, &delta, dot * lbl_8029E930);
                            SubVec(&delta, &actor->camera.eye, &anim->pos);
                            RotatePoint(&delta, &delta, rotMtx.m);
                            AddVec(&actor->camera.eye, &anim->pos, &delta);
                        }
                    }
                }
            }
            break;

        case 19:
        case 24:
            if (actor->status != 0x11) {
                fn_800BCBF8((s32) actor, (s32) anim);
            }
            break;

        case 8:
        case 10:
        case 20:
        case 21:
        case 25:
            if (!(lv->flags & 4)) {
                lv->flags |= 4;
                StartSceneViewFollow(actor, anim, 1);
            }
            break;

        case 13:
            if (!(lv->flags & 0x10)) {
                s32 rank;

                pos = anim->pos;
                lv->flags |= 0x10;
                rank = fn_8001149C(anim, 0x14);
                if (rank > 0) {
                    RewindActorSnapshot(anim, rank);
                    StartSceneViewReactionShot(actor, anim, &pos, -1);
                }
            }
            break;

        case 14:
        case 15:
        case 16:
        case 17:
            if (!(lv->flags & 8)) {
                lv->flags = (lv->flags & ~4) | 8;
                StartSceneViewRebound(actor, anim);
                child1->flags |= 0x20000000 | 0x40;
                childB->flags |= 0x20000000 | 0x40;
                if (*(Actor **) (rec + 8) != NULL) {
                    (*(Actor **) (rec + 8))->flags |= 0x20000000 | 0x40;
                }
                if (*(Actor **) (rec + 0xC) != NULL) {
                    (*(Actor **) (rec + 0xC))->flags |= 0x20000000 | 0x40;
                }
            }
            break;

        case 30:
            if (actor->status != 1) {
                StartSceneViewFollow(actor, anim, 1);
            }
            if (!(lv->flags & 0x02000000)) {
                lv->flags |= 0x02000000;
                *(f32 *) (ctx + 0x8614) = actor->unk33C;
            }
            if (actor->unk33C < lbl_8029E934) {
                actor->unk33C = actor->unk33C + lbl_8029E8BC;
            }
            break;

        case 0:
        case 4:
            return 4;
        }
    }

    return -1;
}
