#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ShapeSkinning.h"
#include "game/ModelExtraData.h"
#include <float.h>
#include <dolphin/mtx.h>
#include <stddef.h>
#include "game/ModelActorMode.h"
#include "game/PsVec.h"
#include "game/fabsf.h"
#include "game/ActorWalker.h"
#include "game/FrogMovement.h"
#include "game/GameState.h"
#include "game/SoundPlayback.h"
#include "game/ModelAnimMarkerTimes.h"
#include "game/Vec3Math.h"
#include "game/Scene.h"
#include "game/SceneLight.h"
#include "game/GlowRings.h"
#include "game/SweepCollision.h"
#include "game/GroundProbe.h"
#include "game/CourseMeshCollision.h"
#include "game/GroundHeightProbes.h"
#include "game/AlignedMtx44.h"
#include "game/TrigPoly.h"
#include "game/CameraMatrices.h"
#include "game/MathConstants.h"
#include "game/Mtx44.h"
#include "game/SfxIds.h"
#include "game/ModelAnim.h"

/**
 * @note Address: 0x800111F4
 * @note Size: 0xD8
 *
 * Sets the actor's pose to `kind` (read back by OpGetActorPose), sets
 * flags bit 0x800, and switches to that pose's animation channel. Poses
 * 0/1 clear flags bit 0x40000000 and use CHARACTER_ANIM_STAND / CHARACTER_ANIM_HOLD; poses 2-5 clear
 * markerSfx to -1 (without touching the neighbouring byte, unlike
 * SetModelMarker) and use the four shots, CHARACTER_ANIM_N_SHOT to
 * CHARACTER_ANIM_P_SHOT. Pose 6 and any other value
 * switch no channel.
 */
void SetModelPose(Actor *actor, u32 kind) {
    s32 channelIndex = -1;
    ModelExtraData *extraData = actor->extraData;

    extraData->pose = kind;
    extraData->flags |= MODEL_POSE_SET;

    switch (kind) {
    case 0:
        extraData->flags &= ~MODEL_ANIM_HOLD;
        channelIndex = CHARACTER_ANIM_STAND;
        break;
    case 1:
        extraData->flags &= ~MODEL_ANIM_HOLD;
        channelIndex = CHARACTER_ANIM_HOLD;
        break;
    case 2:
        extraData->markerSfx = -1;
        channelIndex = CHARACTER_ANIM_N_SHOT;
        break;
    case 3:
        extraData->markerSfx = -1;
        channelIndex = CHARACTER_ANIM_S_SHOT;
        break;
    case 4:
        extraData->markerSfx = -1;
        channelIndex = CHARACTER_ANIM_M_SHOT;
        break;
    case 5:
        extraData->markerSfx = -1;
        channelIndex = CHARACTER_ANIM_P_SHOT;
        break;
    case 6:
        break;
    }

    if (channelIndex != -1) {
        SwitchAnimChannel(actor, channelIndex);
    }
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
    ModelExtraData *extra;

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
        turn = heading - Atan2Poly(node->rot[2].x, node->rot[2].z);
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
            TransformAndNormalizeVectors(&mtx, &node->rot[0], &node->rot[0], 3);
            node->flags |= ACTOR_FLAG_ROTATED;
        }
    } else {
        deflection = 0.0f;
    }
    extra = node->extraData;
    extra->walkRequest = deflection;
}

/**
 * @note Address: 0x80010F80
 * @note Size: 0x10
 *
 * Takes the actor pointer directly (not an KeroFiber/list[-N]
 * indirection like the g_keroNatives-siblings in this same family -
 * see the natives in game/GimmickNatives.c)
 * and writes 2 fields of its ModelExtraData: markerSfx (+0x114)
 * and markerTime (+0x7E).
 */
void SetModelMarker(Actor *actor, s16 markerSfx, s16 markerTime) {
    void *extraData = ((Actor *) actor)->extraData;

    ((ModelExtraData *) extraData)->markerSfx = markerSfx;
    ((ModelExtraData *) extraData)->markerTime = markerTime;
}

/**
 * @note Address: 0x80010C58
 * @note Size: 0x328
 *
 * Settles `pos->y` (the actor's own position, or where it wants to go) onto
 * the ground under it. It looks for the ground height under `pos` in the
 * scene's course mesh and for a steppable node under the actor; a candidate
 * counts when it is within 1.0 of the current height, and the steppable
 * one wins unless the course mesh ground is clearly closer (and the step is not
 * above the current height by about a unit). Then a GroundProbe of the two
 * collision-node lists gives a floor and a ceiling; a floor above the
 * course mesh height, or a ceiling below it, replaces it and drops out of the
 * probe result. With any candidate found, pos->y takes the probe's course mesh
 * height when it is within 1.0 and closer than the candidate, otherwise the
 * candidate; with none, it takes the course mesh height when within 1.0.
 */
void SettleYOnGround(Actor *actor, Vec *pos) {
    GroundProbe probe;
    f32 groundY;
    f32 stepY;
    void *stepNode;
    f32 best;
    f32 posY;
    ModelExtraData *extra;
    s32 hasGround;
    s32 hasStep;
    s32 bits;

    groundY = -FLT_MAX;
    hasStep = 0;
    hasGround = 0;
    extra = actor->extraData;
    probe.pos = *pos;
    probe.node = actor;
    posY = pos->y;
    if (g_scene->courseMesh != NULL && FindNearestNodeAndStoreResult(g_scene->courseMesh, &probe.pos, &groundY) != 0 &&
        fabsf(posY - groundY) < 1.0f) {
        best = groundY;
        hasGround = 1;
    }
    if (FindNearestSteppableNodeY(actor, &probe.pos, &stepY, &stepNode, extra->collisionRadius) != 0) {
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
    bits = FindSurfacesAboveAndBelow(&probe) & GROUND_PROBE_FLOOR_AND_CEILING;
    switch (bits) {
    case 0:
        probe.floorY = -FLT_MAX;
        probe.ceilY = FLT_MAX;
        break;
    case GROUND_PROBE_FLOOR:
        if (probe.floorY > groundY) {
            bits &= ~GROUND_PROBE_FLOOR;
            groundY = probe.floorY;
            probe.floorY = -FLT_MAX;
        }
        break;
    case GROUND_PROBE_CEILING:
        if (probe.ceilY < groundY) {
            bits &= ~GROUND_PROBE_CEILING;
            groundY = probe.ceilY;
            probe.ceilY = FLT_MAX;
        }
        break;
    case GROUND_PROBE_FLOOR_AND_CEILING:
        if (probe.floorY > groundY) {
            bits &= ~GROUND_PROBE_FLOOR;
            groundY = probe.floorY;
            probe.floorY = -FLT_MAX;
        }
        if (probe.ceilY < groundY) {
            bits &= ~GROUND_PROBE_CEILING;
            groundY = probe.ceilY;
            probe.ceilY = FLT_MAX;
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
 * @note Address: 0x80010B8C
 * @note Size: 0xC8
 *
 * For the shot animations (CHARACTER_ANIM_N_SHOT to CHARACTER_ANIM_P_SHOT), whether its animation
 * time has reached the marker time (marker[0] to marker[3]) that its model
 * kind's row of g_modelAnimMarkerTimes gives; -1 for any other animation.
 */
s32 IsModelAnimPastMarker(Actor *actor) {
    ModelExtraData *extra = actor->extraData;
    ModelAnimMarkerTimes *times = &g_modelAnimMarkerTimes[extra->modelKind];

    switch (extra->animIndex) {
    case CHARACTER_ANIM_N_SHOT:
        return extra->animTime >= times->marker[0];
    case CHARACTER_ANIM_S_SHOT:
        return extra->animTime >= times->marker[1];
    case CHARACTER_ANIM_M_SHOT:
        return extra->animTime >= times->marker[2];
    case CHARACTER_ANIM_P_SHOT:
        return extra->animTime >= times->marker[3];
    default:
        return -1;
    }
}

/* Plays the walker's marker sound once its animation reaches the marker
 * time (not for walker parts). */
static inline void PlayWalkerMarkerSfx(Actor *actor, ModelExtraData *extra) {
    if (actor->subtype != MODEL_MODE_WALKER_PART && extra->markerSfx != 0xFFFF && extra->animTime >= extra->markerTime) {
        if (extra->modelKind == 0xF || extra->modelKind == 0x10) {
            PlaySfxAtPositionA(extra->markerSfx, &actor->pos, 100.0f, 0x78);
        } else {
            PlaySfxAtPositionB(extra->markerSfx, &actor->pos, 100.0f);
        }
        extra->markerSfx = 0xFFFF;
    }
}

/* UpdateActorWalker, pose 0: walks while there is a walk request. */
static inline void UpdateActorWalkerWalk(Actor *actor, ModelExtraData *extra, f32 dt) {
    ModelExtraData *actorExtra = actor->extraData;

    switch (actorExtra->animIndex) {
    case CHARACTER_ANIM_STAND:
        if (extra->walkRequest > 0.0f) {
            SwitchAnimChannel(actor, CHARACTER_ANIM_WALK);
            ((ModelExtraData *) actor->extraData)->pendingAnim = -1;
            extra->animSpeed = 0.5f * extra->walkRequest + 1.0f;
        } else {
            extra->animSpeed = 1.0f;
        }
        break;
    case CHARACTER_ANIM_WALK:
        if (0.0f == extra->walkRequest) {
            actorExtra->pendingAnim = CHARACTER_ANIM_STAND;
            extra->animSpeed = 1.0f;
        } else {
            extra->animSpeed = 0.5f * extra->walkRequest + 1.0f;
        }
        break;
    }
    AdvanceAnimTimerAndEvaluate(actor, dt);
    if (fabsf(extra->rootDelta.y) > 1e-07f) {
        Vec moved;

        ScaleAddVec(&moved, &actor->rot[2], extra->rootDelta.y, &actor->pos);
        SettleYOnGround(actor, &moved);
        actor->pos = moved;
    }
}

/* UpdateActorWalker, pose 3: the marker animation (glow rings, light fades). */
static inline void UpdateActorWalkerMarkers(Actor *actor, ModelExtraData *extra, f32 dt) {
    SceneLightTable *lights = g_scene->lights;

    if (extra->flags & MODEL_POSE_SET) {
        extra->flags = (extra->flags & ~(MODEL_POSE_SET | MODEL_MARKER4_DONE | MODEL_MARKER1_DONE)) | MODEL_ANIM_HOLD;
        if (actor->subtype != MODEL_MODE_WALKER_PART) {
            StartSceneLightFade(lights, 1, 1.0f, 0.0f, 1.0f);
            StartSceneLightFade(lights, 2, 1.0f, 0.0f, 1.0f);
        }
    }
    if (!(extra->flags & MODEL_MARKER4_DONE) && extra->animTime >= g_modelAnimMarkerTimes[extra->modelKind].marker[4]) {
        if (actor->subtype != MODEL_MODE_WALKER_PART) {
            ShowGlowRingsAt(&actor->pos, 1.5f);
            PlaySfxAtPositionB(SFX_GLOW_RINGS_MARKER, &actor->pos, 100.0f);
        }
        extra->flags |= MODEL_MARKER4_DONE;
    }
    if (!(extra->flags & MODEL_MARKER1_DONE) && extra->animTime >= g_modelAnimMarkerTimes[extra->modelKind].marker[1]) {
        Vec toward;
        Vec *playerPos = &g_levelData->playerStates[g_levelData->activePlayer].frog->pos;

        ComputeNormalizedDelta(&toward, playerPos, &g_scene->activeView->camera.eye);
        toward.y += 0.5f;
        ScaleAddVec(&toward, &toward, 0.5f, playerPos);
        extra->flags |= MODEL_MARKER1_DONE;
        if (actor->subtype != MODEL_MODE_WALKER_PART) {
            RestoreSceneLightColor(lights, 1);
            RestoreSceneLightColor(lights, 2);
            StartSceneLightFade(lights, 1, 0.0f, 1.0f, 2.0f);
            StartSceneLightFade(lights, 2, 0.0f, 1.0f, 2.0f);
        }
    }
    AdvanceAnimTimerAndEvaluate(actor, dt);
    PlayWalkerMarkerSfx(actor, extra);
}

/* UpdateActorWalker, poses 2, 4 and 5: a held animation. */
static inline void UpdateActorWalkerHold(Actor *actor, ModelExtraData *extra, f32 dt) {
    extra->flags |= MODEL_ANIM_HOLD;
    AdvanceAnimTimerAndEvaluate(actor, dt);
    PlayWalkerMarkerSfx(actor, extra);
}

/**
 * @note Address: 0x8001071C
 * @note Size: 0x470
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
 */
void UpdateActorWalker(Actor *actor, ModelExtraData *extra, f32 dt) {
    switch (extra->pose) {
    case 0:
        UpdateActorWalkerWalk(actor, extra, dt);
        break;
    case 1:
        AdvanceAnimTimerAndEvaluate(actor, dt);
        break;
    case 3:
        UpdateActorWalkerMarkers(actor, extra, dt);
        break;
    case 2:
    case 4:
    case 5:
        UpdateActorWalkerHold(actor, extra, dt);
        break;
    case 6:
        AdvanceAnimTimerAndEvaluate(actor, dt);
        break;
    }
}

/**
 * @note Address: 0x800106E4
 * @note Size: 0x38
 */
void HoldModelPose(Actor *ctx, s8 id) {
    ModelExtraData *sub = ((Actor *) ctx)->extraData;

    sub->pose = id;
    sub->flags |= MODEL_ANIM_HOLD | MODEL_PIN_ROOT;
    SwitchAnimChannel(ctx, 0);
}

/**
 * @note Address: 0x80010690
 * @note Size: 0x54
 *
 * `extra->pose` selects the state: 0 resets the anim time and refines the
 * ground height, 1 advances the animation by `delta`, the frame time passed
 * on from UpdateModelActor.
 */
void UpdateWalkerPose(Actor *actor, ModelExtraData *extra, f32 delta) {
    switch (extra->pose) {
    case 0:
        extra->animTime = 0;
        RefineActorGroundY(actor, extra, &actor->pos, extra->rootPos.z);
        break;
    case 1:
        AdvanceAnimTimerAndEvaluate(actor, delta);
        break;
    }
}

/**
 * @note Address: 0x800104E8
 * @note Size: 0x1A8
 *
 * Steps an actor that mirrors another one (`actor->next`, its leader):
 * with no leader the actor is hidden (flags |= 0x20000040). Otherwise it
 * takes the leader's position and rotation basis, switches to the
 * leader's animation and pose when they differ, copies the leader's
 * FOLLOWER_COPIED_FLAGS (root pinning, skip-cull and mirroring), advances its own animation timer by `dt`
 * and, if that moved its root vertically, applies the root motion.
 */
void UpdateFollowerActor(Actor *actor, ModelExtraData *extra, f32 dt) {
    Actor *leader = actor->parent;
    ModelExtraData *leaderExtra;
    Vec target;

    if (leader == NULL) {
        actor->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
        return;
    }
    leaderExtra = leader->extraData;

    actor->pos = leader->pos;
    actor->rot[0] = leader->rot[0];
    actor->rot[1] = leader->rot[1];
    actor->rot[2] = leader->rot[2];

    if (extra->pose != leaderExtra->pose || extra->animIndex != leaderExtra->animIndex) {
        extra->pose = leaderExtra->pose;
        SwitchAnimChannel(actor, leaderExtra->animIndex);
        extra->pendingAnim = leaderExtra->pendingAnim;
    }
    extra->flags &= ~FOLLOWER_COPIED_FLAGS;
    extra->flags |= leaderExtra->flags & FOLLOWER_COPIED_FLAGS;
    AdvanceAnimTimerAndEvaluate(actor, dt);

    if (fabsf(extra->rootDelta.y) > 1e-07f) {
        AddVec(&target, &actor->pos, &extra->rootDelta);
        SettleYOnGround(actor, &target);
        actor->pos = target;
    }
}
