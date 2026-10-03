#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/PsVec.h"
#include "game/RenderSlotAnim.h"
#include "game/RenderSlotExtraData.h"
#include "game/SharedConstants.h"
#include "game/fabsf.h"
#include "game/SettleYOnGround.h"
#include "game/UpdateFollowerActor.h"
#include "game/UpdateWalkerPose.h"
#include "game/SetTargetIdAndFlag.h"

#include "game/RefineActorGroundY.h"
#include "game/GameState.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/ModelAnimMarkerTimes.h"
#include "game/ComputeNormalizedDelta.h"
#include "game/Scene.h"
#include "game/SceneLight.h"
#include "game/UpdateActorWalker.h"
#include "game/GlowRings.h"
#include "game/IsModelAnimPastMarker.h"
#include "game/FindNearestSteppableNodeY.h"
#include "game/GroundProbe.h"
#include "game/OctreeCollision.h"
#include "game/FindSurfacesAboveAndBelow.h"
#include "game/AlignedMtx44.h"
#include "game/Atan2Poly.h"
#include "game/BuildRotationMatrices.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/FloatEpsilon.h"
#include "game/RotatePoint.h"
#include "game/SteerActorWithStick.h"
#include "game/TransformAndNormalizeVectors.h"
#include "game/MathConstants.h"
#include "game/SetActorExtraDataFields0x114And0x7E.h"























/* 0.0f, 1.0f and 0.5f, pooled by the rest of this TU (its .sdata2
 * starts at 0x8029CA80 with the unlanded code around 0x80010238 and
 * 0x8001071C); they become literals once that lands.
 *
 * NonMatching: the code matches, but on its own this unit's .sdata2
 * starts 8-aligned, so the int-to-float conversion constant can't sit at
 * retail's 0x8029CAC0 until the whole TU owns 0x8029CA80 onward. */

/**
 * @note Address: 0x800104E8
 * @note Size: 0x1A8
 *
 * Steps an actor that mirrors another one (`actor->next`, its leader):
 * with no leader the actor is hidden (flags |= 0x20000040). Otherwise it
 * takes the leader's position and rotation basis, switches to the
 * leader's animation and pose when they differ, copies the leader's
 * animation flags (0x3D000000), advances its own animation timer by `dt`
 * and, if that moved its root vertically, applies the root motion.
 */
void UpdateFollowerActor(Actor *actor, RenderSlotExtraData *extra, f32 dt) {
    Actor *leader = actor->parent;
    RenderSlotExtraData *leaderExtra;
    Vec target;

    if (leader == NULL) {
        actor->flags |= ACTOR_FLAG_DISABLED | 0x40;
        return;
    }
    leaderExtra = (RenderSlotExtraData *) leader->extraData;

    actor->pos = leader->pos;
    actor->rot[0] = leader->rot[0];
    actor->rot[1] = leader->rot[1];
    actor->rot[2] = leader->rot[2];

    if (extra->pose != leaderExtra->pose || extra->animIndex != leaderExtra->animIndex) {
        extra->pose = leaderExtra->pose;
        SwitchAnimChannel(actor, leaderExtra->animIndex);
        extra->pendingAnim = leaderExtra->pendingAnim;
    }
    extra->flags &= ~0x3D000000;
    extra->flags |= leaderExtra->flags & 0x3D000000;
    AdvanceAnimTimerAndEvaluate(actor, dt);

    if (fabsf(extra->rootDelta.y) > 1e-07f) {
        AddVec(&target, &actor->pos, &extra->rootDelta);
        SettleYOnGround(actor, &target);
        actor->pos = target;
    }
}

/**
 * @note Address: 0x80010690
 * @note Size: 0x54
 * @note Match: 100.00% (fuzzy)
 *
 * `b`'s +0x7A byte is a state selector. The case-1 path calls
 * AdvanceAnimTimerAndEvaluate's own real 2-arg canonical signature
 * (f32(void *ctx, f32 delta)) - ground-truth disasm confirms no f1
 * setup happens anywhere in THIS function before that call, meaning
 * `delta` is whatever UpdateWalkerPose's OWN caller already left in f1 at
 * entry. UpdateWalkerPose itself has no known caller anywhere in the
 * project yet, so its own 3rd (float) parameter added here to make
 * that forwarding explicit is a best-effort placeholder name/position,
 * not independently confirmed against a real caller - revisit once one
 * turns up. `b` is genuinely unread in the case-1 path.
 */
void UpdateWalkerPose(Actor *actor, RenderSlotExtraData *extra, f32 delta) {
    switch (extra->pose) {
    case 0:
        extra->animTime = 0;
        RefineActorGroundY(actor, extra, &actor->pos.x, extra->rootPos.z);
        break;
    case 1:
        AdvanceAnimTimerAndEvaluate(actor, delta);
        break;
    }
}

/**
 * @note Address: 0x800106E4
 * @note Size: 0x38
 * @note Match: 100.00% (fuzzy)
 */
void SetTargetIdAndFlag(void *ctx, s8 id) {
    void *sub = *(void **) ((u8 *) ctx + 0x74);

    *(s8 *) ((u8 *) sub + 0x7A) = id;
    *(s32 *) ((u8 *) sub + 0) |= 0x50000000;
    SwitchAnimChannel(ctx, 0);
}

/**
 * @note Address: 0x8001071C
 * @note Size: 0x470
 * @note Match: 96.12% (fuzzy)
 *
 * The per-frame step of a render-slot character that walks (UpdateModelActor
 * subtypes 1 and 14), by the pose in its extra data. Pose 0 swaps between the
 * standing and walking animations as `walkRequest` comes and goes (the walking
 * one sped up by it) and moves the actor along its facing by the root bone's
 * forward motion, settled on the ground. Poses 1 and 6 only advance the
 * animation. Pose 3 is a light-dimming pose: at its start the scene's first two
 * lights fade out (unless the actor is subtype 14), a sound and a puff are
 * made at the first marker, and at the second the lights are restored and fade
 * back in. Any other pose holds the animation at its end. Poses 3 and the
 * others play `markerSfx` once the animation reaches `markerTime`.
 *
 * NonMatching: the walking step keeps the forward distance in a float register
 * across the ground settle in retail.
 */
void UpdateActorWalker(Actor *actor, RenderSlotExtraData *extra, f32 dt) {
    switch (extra->pose) {
    case 0: {
        RenderSlotExtraData *actorExtra = actor->extraData;

        switch (actorExtra->animIndex) {
        case 0:
            if (extra->walkRequest > 0.0f) {
                SwitchAnimChannel(actor, 1);
                ((RenderSlotExtraData *) actor->extraData)->pendingAnim = -1;
                extra->animSpeed = 0.5f * extra->walkRequest + 1.0f;
            } else {
                extra->animSpeed = 1.0f;
            }
            break;
        case 1:
            if (0.0f == extra->walkRequest) {
                actorExtra->pendingAnim = 0;
                extra->animSpeed = 1.0f;
            } else {
                extra->animSpeed = 0.5f * extra->walkRequest + 1.0f;
            }
            break;
        }
        AdvanceAnimTimerAndEvaluate(actor, dt);
        {
            f32 forward = extra->rootDelta.y;

            if (fabsf(forward) > 1e-07f) {
                Vec moved;

                ScaleAddVec(&moved, &actor->rot[2], forward, &actor->pos);
                SettleYOnGround(actor, &moved);
                actor->pos = moved;
            }
        }
        break;
    }
    case 1:
        AdvanceAnimTimerAndEvaluate(actor, dt);
        break;
    case 3: {
        SceneLightTable *lights = g_scene->lights;

        if (extra->flags & RENDER_SLOT_POSE_SET) {
            extra->flags = (extra->flags & ~0x830) | RENDER_SLOT_ANIM_HOLD;
            if (actor->subtype != 14) {
                StartSceneLightFade(lights, 1, 1.0f, 0.0f, 1.0f);
                StartSceneLightFade(lights, 2, 1.0f, 0.0f, 1.0f);
            }
        }
        if (!(extra->flags & 0x20) && extra->animTime >= g_modelAnimMarkerTimes[extra->modelKind].marker[4]) {
            if (actor->subtype != 14) {
                ShowGlowRingsAt(&actor->pos, 1.5f);
                PlaySfxAtPositionB(0x16A, &actor->pos, 100.0f);
            }
            extra->flags |= 0x20;
        }
        if (!(extra->flags & 0x10) && extra->animTime >= g_modelAnimMarkerTimes[extra->modelKind].marker[1]) {
            Vec toward;
            Vec *playerPos = &g_levelData->playerStates[g_levelData->activePlayer].frog->pos;

            ComputeNormalizedDelta(&toward, playerPos, &g_scene->activeView->camera.eye);
            toward.y = toward.y + 0.5f;
            ScaleAddVec(&toward, &toward, 0.5f, playerPos);
            extra->flags |= 0x10;
            if (actor->subtype != 14) {
                RestoreSceneLightColor(lights, 1);
                RestoreSceneLightColor(lights, 2);
                StartSceneLightFade(lights, 1, 0.0f, 1.0f, 2.0f);
                StartSceneLightFade(lights, 2, 0.0f, 1.0f, 2.0f);
            }
        }
        AdvanceAnimTimerAndEvaluate(actor, dt);
        if (actor->subtype != 14 && extra->markerSfx != 0xFFFF && extra->animTime >= extra->markerTime) {
            if (extra->modelKind == 0xF || extra->modelKind == 0x10) {
                PlaySfxAtPositionA(extra->markerSfx, &actor->pos, 0x78, 100.0f);
            } else {
                PlaySfxAtPositionB(extra->markerSfx, &actor->pos, 100.0f);
            }
            extra->markerSfx = 0xFFFF;
        }
        break;
    }
    case 6:
        AdvanceAnimTimerAndEvaluate(actor, dt);
        break;
    case 2:
    case 4:
    case 5:
        extra->flags |= RENDER_SLOT_ANIM_HOLD;
        AdvanceAnimTimerAndEvaluate(actor, dt);
        if (actor->subtype != 14 && extra->markerSfx != 0xFFFF && extra->animTime >= extra->markerTime) {
            if (extra->modelKind == 0xF || extra->modelKind == 0x10) {
                PlaySfxAtPositionA(extra->markerSfx, &actor->pos, 0x78, 100.0f);
            } else {
                PlaySfxAtPositionB(extra->markerSfx, &actor->pos, 100.0f);
            }
            extra->markerSfx = 0xFFFF;
        }
        break;
    }
}

/**
 * @note Address: 0x80010B8C
 * @note Size: 0xC8
 * @note Match: 100% (fuzzy)
 *
 * For animations 3 to 6 of the actor's render slot, whether its animation
 * time has reached the marker time (marker[0] to marker[3]) that its model
 * kind's row of g_modelAnimMarkerTimes gives; -1 for any other animation.
 */
s32 IsModelAnimPastMarker(Actor *actor) {
    RenderSlotExtraData *extra = (RenderSlotExtraData *) actor->extraData;
    ModelAnimMarkerTimes *times = &g_modelAnimMarkerTimes[extra->modelKind];

    switch (extra->animIndex) {
    case 3:
        return extra->animTime >= times->marker[0];
    case 4:
        return extra->animTime >= times->marker[1];
    case 5:
        return extra->animTime >= times->marker[2];
    case 6:
        return extra->animTime >= times->marker[3];
    default:
        return -1;
    }
}

/**
 * @note Address: 0x80010C58
 * @note Size: 0x328
 * @note Match: 100.00% (fuzzy)
 *
 * Settles `pos->y` (the actor's own position, or where it wants to go) onto
 * the ground under it. It looks for the ground height under `pos` in the
 * scene's octree and for a steppable node under the actor; a candidate
 * counts when it is within 1.0 of the current height, and the steppable
 * one wins unless the octree ground is clearly closer (and the step is not
 * above the current height by about a unit). Then a GroundProbe of the two
 * collision-node lists gives a floor and a ceiling; a floor above the
 * octree height, or a ceiling below it, replaces it and drops out of the
 * probe result. With any candidate found, pos->y takes the probe's octree
 * height when it is within 1.0 and closer than the candidate, otherwise the
 * candidate; with none, it takes the octree height when within 1.0.
 *
 * NonMatching: register numbering only (the steppable height and the 1.0
 * constant swap f2/f3).
 */
void SettleYOnGround(Actor *actor, Vec *pos) {
    GroundProbe probe;
    f32 groundY;
    f32 stepY;
    void *stepNode;
    f32 best;
    f32 posY;
    RenderSlotExtraData *extra;
    s32 hasGround;
    s32 hasStep;
    s32 bits;

    groundY = -3.4028235e+38f;
    hasStep = 0;
    hasGround = 0;
    extra = (RenderSlotExtraData *) actor->extraData;
    probe.pos = *pos;
    probe.node = (Actor *) actor;
    posY = pos->y;
    if (g_scene->field0x1C != NULL && FindNearestNodeAndStoreResult(g_scene->field0x1C, &probe.pos, &groundY) != 0 &&
        fabsf(posY - groundY) < 1.0f) {
        best = groundY;
        hasGround = 1;
    }
    if (FindNearestSteppableNodeY(actor, &probe.pos, &stepY, &stepNode, extra->modelScale) != 0) {
        if (fabsf(posY - stepY) < 1.0f) {
            hasStep = 1;
            if (fabsf(posY - groundY) - fabsf(posY - stepY) < 0.0f) {
                if (posY <= stepY && posY < 1.0f + stepY) {
                    best = stepY;
                } else {
                    best = groundY;
                }
            } else {
                best = stepY;
            }
        }
    } else {
        best = groundY;
    }
    bits = FindSurfacesAboveAndBelow(&probe) & 3;
    switch (bits) {
    case 0:
        probe.floorY = -3.4028235e+38f;
        probe.ceilY = 3.4028235e+38f;
        break;
    case 1:
        if (probe.floorY > groundY) {
            bits &= ~1;
            groundY = probe.floorY;
            probe.floorY = -3.4028235e+38f;
        }
        break;
    case 2:
        if (probe.ceilY < groundY) {
            bits &= ~2;
            groundY = probe.ceilY;
            probe.ceilY = 3.4028235e+38f;
        }
        break;
    case 3:
        if (probe.floorY > groundY) {
            bits &= ~1;
            groundY = probe.floorY;
            probe.floorY = -3.4028235e+38f;
        }
        if (probe.ceilY < groundY) {
            bits &= ~2;
            groundY = probe.ceilY;
            probe.ceilY = 3.4028235e+38f;
        }
        break;
    }
    if (hasGround != 0 || hasStep != 0) {
        if (bits != 0) {
            if (fabsf(posY - groundY) < 1.0f) {
                if (fabsf(posY - groundY) - fabsf(posY - best) < 0.0f) {
                    pos->y = groundY;
                } else {
                    pos->y = best;
                }
            }
        } else {
            pos->y = best;
        }
    } else if (bits != 0 && fabsf(posY - groundY) < 1.0f) {
        pos->y = groundY;
    }
}

/**
 * @note Address: 0x80010F80
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Takes the actor pointer directly (not an ActorEventRecord/list[-N]
 * indirection like the g_actorEventOpcodeTable-siblings in this same family -
 * see
 * game/InitActorExtraDataPositionFields.c/game/SetActorExtraDataFloatField0xC.c)
 * and writes 2 fields into its extra-data buffer: a 16-bit field at +0x114
 * and an 8-bit field at +0x7E.
 */
void SetActorExtraDataFields0x114And0x7E(void *actor, s16 field0x114, s16 field0x7E) {
    void *extraData = ((Actor *) actor)->extraData;

    *(s16 *) ((u8 *) extraData + 0x114) = field0x114;
    *(s8 *) ((u8 *) extraData + 0x7E) = field0x7E;
}

/**
 * @note Address: 0x80010F90
 * @note Size: 0x264
 *
 * Steers `node` with a stick (each axis up to 74): the stick turns into
 * a direction on the ground in `view`'s camera space, and the node turns
 * toward it, all the way at half deflection or more and proportionally
 * less below that, once the turn is at least a degree. The deflection
 * becomes its walkRequest (0 with the stick centred), which is
 * what walks the world hub's player (UpdateHubCharacterWalkPose).
 */
void SteerActorWithStick(Actor *node, s32 stickX, s32 stickY, SceneView *view) {
    Vec stick;
    AlignedMtx44 mtx;
    f32 deflection;
    f32 heading;
    f32 turn;
    RenderSlotExtraData *extra;

    stick.x = stickX / 74.0f;
    stick.y = 0.0f;
    stick.z = stickY / 74.0f;
    deflection = ComputeDistance3D(&stick.x);
    if (deflection > kFloatEpsilon) {
        mtx.m[0][0] = view->camera.right.x;
        mtx.m[0][1] = view->camera.right.y;
        mtx.m[0][2] = view->camera.right.z;
        mtx.m[0][3] = 0.0f;
        mtx.m[1][0] = view->camera.up.x;
        mtx.m[1][1] = view->camera.up.y;
        mtx.m[1][2] = view->camera.up.z;
        mtx.m[1][3] = 0.0f;
        mtx.m[2][0] = view->camera.forward.x;
        mtx.m[2][1] = view->camera.forward.y;
        mtx.m[2][2] = view->camera.forward.z;
        mtx.m[2][3] = 0.0f;
        mtx.m[3][0] = 0.0f;
        mtx.m[3][1] = 0.0f;
        mtx.m[3][2] = 0.0f;
        mtx.m[3][3] = 1.0f;
        RotatePoint(&stick, &stick, &mtx);
        stick.y = 0.0f;
        if (0.0f == stick.x) {
            if (stick.z > 0.0f) {
                heading = 0.0f;
            } else if (stick.z < 0.0f) {
                heading = PI_F;
            }
        } else if (0.0f == stick.z) {
            if (stick.x > 0.0f) {
                heading = (PI_F / 2.0f);
            } else if (stick.x < 0.0f) {
                heading = -(PI_F / 2.0f);
            }
        } else {
            heading = Atan2Poly(stick.x, stick.z);
        }
        turn = heading - Atan2Poly(node->basisRow2.x, node->basisRow2.z);
        if (turn > PI_F) {
            turn -= (2.0f * PI_F);
        } else if (turn < -PI_F) {
            turn += (2.0f * PI_F);
        }
        if (fabsf(turn) >= DEG_TO_RAD(1.0f)) {
            if (deflection >= 0.5f) {
                RotYToMtx44(mtx.m, turn);
            } else {
                RotYToMtx44(mtx.m, turn * deflection);
            }
            TransformAndNormalizeVectors(&mtx, &node->basisRow0, &node->basisRow0, 3);
            node->flags |= ACTOR_FLAG_ROTATED;
        }
    } else {
        deflection = 0.0f;
    }
    extra = node->extraData;
    extra->walkRequest = deflection;
}
