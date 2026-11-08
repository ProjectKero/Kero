#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <stddef.h>

#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/ModelNodeDraw.h"
#include "game/CameraMatrices.h"
#include "game/DrawShapePrimitive.h"
#include "game/RenderPipelineState.h"
#include "game/RenderPipeline.h"
#include "game/Mtx44.h"
#include "game/UnitAxes.h"
#include "game/Ufo.h"
#include "game/UfoBeamExtraData.h"
#include "game/Vec3Math.h"
#include "game/PsVec.h"
#include "game/Scene.h"
#include "game/UfoExtraData.h"
#include "game/CarryExtraData.h"
#include "game/SoundPlayback.h"
#include "game/ActorPool.h"
#include "game/FrogMovement.h"
#include "game/EasingAndBasis.h"
#include "game/GameState.h"
#include "game/JitteredWaves.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/ShapeSkinning.h"
#include "game/ModelExtraData.h"
#include "game/MotionSweep.h"
#include "perlin/noise.h"
#include "game/ActorCode.h"
#include "game/DrawItemList.h"
#include "game/TexCacheEntries.h"
#include "game/DispatchActorHit.h"
#include "game/ShapeRecord.h"
#include "game/ActorTreeOps.h"
#include <dolphin/gx/GXEnum.h>
#include <dolphin/gx/GXStruct.h>
#include "game/ActorEvent.h"
#include "game/ActorShape.h"
#include "game/SfxIds.h"
#include "game/MathConstants.h"
#include "game/ModelAnim.h"

/* Sets the alpha of a colour, writing the whole packed colour back. */
static inline void SetGlowAlpha(GXColor *color, s32 alpha) {
    *(u32 *) color = (color->r << 24) | ((u8) color->g << 16) | (color->b << 8) | (u8) alpha;
}

/* Sets the alpha of a colour to `fraction` of `maxAlpha`. */
static inline void FadeGlowAlpha(GXColor *color, u8 maxAlpha, f32 fraction) {
    s32 alpha = maxAlpha * fraction;
    u32 rgb = (color->r << 24) | ((u8) color->g << 16) | (color->b << 8);

    *(u32 *) color = rgb | (u8) alpha;
}

/**
 * @note Address: 0x800798E0
 * @note Size: 0x1C4
 *
 * Builds a UFO: `dome` gets ACTOR_CODE_UFO, `saucer` ACTOR_CODE_UFO_SAUCER pointing back at
 * the dome, and `model` is its animated creature. The
 * model is snapped to the ground, the UFO's home is worked out from it, a
 * sound emitter starts on the saucer and the UFO waits in UFO_STATE_RESET.
 * `beamActor`, if any, becomes its tractor beam (ACTOR_CODE_UFO_BEAM), coloured from its own
 * texture slot. Returns `dome`.
 */
Actor *InitUfo(Actor *model, Actor *dome, Actor *saucer, Actor *beamActor) {
    UfoExtraData *extra;
    UfoBeamExtraData *partExtra;
    Actor *third;

    InitCtxSubtypeAndAllocExtraData(dome, ACTOR_CODE_UFO);
    extra = dome->extraData;
    InitCtxSubtypeAndAllocExtraData(saucer, ACTOR_CODE_UFO_SAUCER);
    ((UfoSaucerExtraData *) saucer->extraData)->dome = dome;
    extra->model = model;
    extra->dome = dome;
    extra->saucer = saucer;
    extra->beam = beamActor;
    extra->dome->flags |= ACTOR_FLAG_NO_FADE;
    extra->saucer->flags |= ACTOR_FLAG_NO_FADE;
    SnapActorToGroundHeight(extra->model);
    ScaleAddVec(&extra->home, &model->rot[2], 2.0f, &model->pos);
    extra->pos.x = extra->home.x;
    extra->pos.y = extra->dome->pos.y;
    extra->pos.z = extra->home.z;
    extra->state = UFO_STATE_RESET;
    extra->idleSfx = SpawnSfxEmitterActor(SFX_UFO_HUM, saucer, 13.0f);
    extra->launchYaw = -1;
    extra->launchSpeed = 2.5f;
    third = extra->beam;
    if (third != NULL) {
        third->flags |= ACTOR_FLAG_SCALED | ACTOR_FLAG_HIDDEN;
        third->flags &= ~ACTOR_FLAG_DISABLED;
        third->pos.x = extra->pos.x;
        third->pos.y = extra->pos.y;
        third->pos.z = extra->pos.z;
        third->callback = ApplyUfoBeamColor;
        third->drawKindByte = DRAW_KIND_DOUBLE_SPIN;
        InitCtxSubtypeAndAllocExtraData(third, ACTOR_CODE_UFO_BEAM);
        partExtra = third->extraData;
        partExtra->owner = extra;
        partExtra->colorWords[0] = partExtra->colorWords[1] = partExtra->colorWords[2] =
            GetTextureCacheSlot(g_renderState.texBindingCache, GetActorShape(third)->firstPrimitive.textureId)->tevColor0.packed;
        partExtra->state = UFO_BEAM_OVER;
    }
    return dome;
}

/**
 * @note Address: 0x800798D0
 * @note Size: 0x10
 *
 * Sets the UFO's launch yaw and speed. Called from OpSetUfoLaunch.
 */
void SetUfoLaunch(Actor *actor, s32 shortValue, f32 floatValue) {
    UfoExtraData *extraData = actor->extraData;
    extraData->launchYaw = shortValue;
    extraData->launchSpeed = floatValue;
}

/**
 * @note Address: 0x800798BC
 * @note Size: 0x14
 *
 * Sets bit 0x2 of the UFO's flags. Called from OpReleaseUfoPlayer.
 */
void ReleaseUfoPlayer(Actor *actor) {
    UfoExtraData *extraData = actor->extraData;
    extraData->flags |= UFO_FLAG_LETS_GO;
}

/**
 * @note Address: 0x800794F0
 * @note Size: 0x3CC
 *
 * Poses ACTOR_CODE_UFO's two swing nodes about `pos`. Most states shake the first
 * node by noise and tilt it from the same noise; UFO_STATE_RELEASE_DELAY swings it by a
 * jittered triangle wave and keeps the tilt it ends on in `tiltX` and
 * `tiltZ`; UFO_STATE_BEAM_ON, UFO_STATE_PULL, UFO_STATE_LAUNCH and UFO_STATE_RESPAWN_WAIT reuse that tilt. The second node follows
 * the first, with the tilt turned about the vertical by `spin`, which
 * advances 1.05 radians a second and wraps at a full turn. `actor` is not
 * read.
 */
void PoseUfoSwing(Actor *actor, UfoExtraData *extra, Vec *pos, Scene *scene) {
    AlignedMtx44 turn;
    AlignedMtx44 tiltX;
    AlignedMtx44 tiltZ;

    switch (extra->state) {
    case UFO_STATE_WAITING:
    default: {
        f32 nx = noise2(extra->pos.x, scene->elapsedTime);
        f32 ny = noise2(extra->pos.y, scene->elapsedTime);
        f32 nz = noise2(extra->pos.z, scene->elapsedTime);

        extra->dome->pos.x = 1.5f * nx + pos->x;
        extra->dome->pos.y = pos->y + ny;
        extra->dome->pos.z = 1.5f * nz + pos->z;
        extra->saucer->pos.x = extra->dome->pos.x;
        extra->saucer->pos.y = extra->dome->pos.y;
        extra->saucer->pos.z = extra->dome->pos.z;
        RotXToMtx44(tiltX.m, 0.15f * nx);
        RotZToMtx44(tiltZ.m, 0.15f * nz);
        ConcatMtx44(turn.m, tiltX.m, tiltZ.m);
        RotateVectors(turn.m, &extra->dome->rot[0], g_unitAxes, 3);
        break;
    }
    case UFO_STATE_RELEASE_DELAY: {
        f32 wx = SampleJitteredTriangleWave(3.0f * scene->elapsedTime + extra->pos.x, 0.0f, 1.0f, 0.0f);
        f32 wy = SampleJitteredTriangleWave(3.0f * scene->elapsedTime + extra->pos.y, 0.0f, 1.0f, 0.0f);
        f32 wz = SampleJitteredTriangleWave(3.0f * scene->elapsedTime + extra->pos.z, 0.0f, 1.0f, 0.0f);
        f32 ax;
        f32 az;

        extra->dome->pos.x = 0.5f * wx + pos->x;
        extra->dome->pos.y = 0.5f * wy + pos->y;
        extra->dome->pos.z = 0.5f * wz + pos->z;
        extra->saucer->pos.x = extra->dome->pos.x;
        extra->saucer->pos.y = extra->dome->pos.y;
        extra->saucer->pos.z = extra->dome->pos.z;
        ax = SampleJitteredTriangleWave(10.0f * scene->elapsedTime + extra->pos.x, 0.0f, 1.0f, 0.0f);
        az = SampleJitteredTriangleWave(10.0f * scene->elapsedTime + extra->pos.z, 0.0f, 1.0f, 0.0f);
        ax = 0.3f * ax;
        extra->tiltX = ax;
        RotXToMtx44(tiltX.m, ax);
        az = 0.3f * az;
        extra->tiltZ = az;
        RotZToMtx44(tiltZ.m, az);
        ConcatMtx44(turn.m, tiltX.m, tiltZ.m);
        RotateVectors(turn.m, &extra->dome->rot[0], g_unitAxes, 3);
        break;
    }
    case UFO_STATE_BEAM_ON:
    case UFO_STATE_PULL:
    case UFO_STATE_LAUNCH:
    case UFO_STATE_RESPAWN_WAIT:
        RotXToMtx44(tiltX.m, extra->tiltX);
        RotZToMtx44(tiltZ.m, extra->tiltZ);
        ConcatMtx44(turn.m, tiltX.m, tiltZ.m);
        RotateVectors(turn.m, &extra->dome->rot[0], g_unitAxes, 3);
        break;
    }

    extra->spin = DEG_TO_RAD(60.0f) * scene->frameDt + extra->spin;
    if (extra->spin > 2.0f * PI_F) {
        extra->spin = 0.0f;
    }
    RotYToMtx44(turn.m, extra->spin);
    ConcatMtx44(turn.m, turn.m, tiltX.m);
    ConcatMtx44(turn.m, turn.m, tiltZ.m);
    RotateVectors(turn.m, &extra->saucer->rot[0], g_unitAxes, 3);
    extra->dome->flags |= ACTOR_FLAG_ROTATED;
    extra->saucer->flags |= ACTOR_FLAG_ROTATED;
}

/* TickUfo, UFO_STATE_WAITING. */
static inline void TickUfoWaiting(Scene *scene, Actor *actor, UfoExtraData *extra) {
    Actor *player;
    ModelExtraData *creature;

    player = g_levelData->player;
    creature = extra->model->extraData;

    if (!(g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING) && extra->flags == 0) {
        if (player != NULL) {
            ModelExtraData *playerExtra = player->extraData;

            if (playerExtra->pose == MOVEMENT_POSE_RESTING && !(playerExtra->flags & MODEL_REWOUND)) {
                if (SquareDistXZ(&extra->home, &player->pos) < 4.0f) {
                    StartActorEvent(actor, UFO_EVENT_GRAB);
                    GrabFrog(player, -1, 1);
                    extra->held = player;
                    creature->pendingAnim = UFO_ALIEN_ANIM_STAND_CALL;
                }
            }
        }
        if (extra->held != NULL && creature->animIndex == UFO_ALIEN_ANIM_STAND_CALL) {
            StartActorEvent(actor, UFO_EVENT_GRABBED);
            creature->flags |= MODEL_ANIM_HOLD;
            extra->target = player->pos;
            extra->timer = 0.0f;
            extra->state = UFO_STATE_GRAB_ANIM;
        }
    }
}

/* TickUfo, UFO_STATE_GRAB_ANIM. */
static inline void TickUfoGrabAnim(Scene *scene, Actor *actor, UfoExtraData *extra) {
    ModelExtraData *creature;

    creature = extra->model->extraData;

    if (creature->flags & MODEL_ANIM_DONE) {
        creature->pendingAnim = UFO_ALIEN_ANIM_CALL;
        creature->flags &= ~MODEL_ANIM_HOLD;
        extra->timer = 0.0f;
        extra->state = UFO_STATE_BEAM_DELAY;
    }
}

/* TickUfo, UFO_STATE_BEAM_DELAY. */
static inline void TickUfoBeamDelay(Scene *scene, Actor *actor, UfoExtraData *extra) {
    extra->timer += scene->frameDt;
    if (extra->timer >= 2.0f) {
        Actor *markerActor;

        extra->timer = 0.0f;
        extra->state = UFO_STATE_BEAM_ON;
        markerActor = extra->beam;
        if (markerActor != NULL) {
            UfoBeamExtraData *marker;

            markerActor->flags &= ~(ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
            marker = markerActor->extraData;
            marker->state = UFO_BEAM_FADE_IN;
            marker->timer = 0.0f;
        }
    }
}

/* TickUfo, UFO_STATE_BEAM_ON. */
static inline void TickUfoBeamOn(Scene *scene, Actor *actor, UfoExtraData *extra) {
    Actor *held = extra->held;

    extra->timer += scene->frameDt;
    if (extra->timer >= 2.0f) {
        Mtx44 mtx;

        extra->timer = 0.0f;
        extra->state = UFO_STATE_PULL;
        extra->holdSfx = SpawnSfxEmitterActor(SFX_UFO_HOLD, extra->dome, 30.0f);
        SwitchAnimChannel(held, FROG_ANIM_AWAY);
        AxisAngleToMtx44(mtx, &held->rot[0], DEG_TO_RAD(40.0f));
        RotateVectors(mtx, &held->rot[0], &held->rot[0], 3);
    }
}

/* TickUfo, UFO_STATE_PULL. */
static inline void TickUfoPull(Scene *scene, Actor *actor, UfoExtraData *extra) {
    extra->timer += scene->frameDt;
    if (extra->timer >= 3.0f) {
        Actor *markerActor;

        StartActorEvent(actor, UFO_EVENT_PULLED);
        if (extra->holdSfx != NULL) {
            ReleaseActor(g_scene->actorPool, extra->holdSfx);
        }
        extra->timer = 0.0f;
        extra->state = UFO_STATE_RELEASE_DELAY;
        PlaySfxAtPositionB(SFX_UFO_RELEASE, &extra->dome->pos, 50.0f);
        markerActor = extra->beam;
        if (markerActor != NULL) {
            UfoBeamExtraData *marker = markerActor->extraData;

            marker->timer = 0.0f;
            marker->state = UFO_BEAM_FADE_OUT;
        }
    } else {
        f32 ease = EvaluateEasingCurve(0, extra->timer, 3.0f);
        Vec dir;
        f32 dist = ComputeNormalizedDelta(&dir, &extra->target, &extra->pos);

        ScaleAddVec(&extra->held->pos, &dir, dist * ease, &extra->target);
    }
}

/* TickUfo, UFO_STATE_RELEASE_DELAY. */
static inline void TickUfoReleaseDelay(Scene *scene, Actor *actor, UfoExtraData *extra) {
    extra->timer += scene->frameDt;
    if (extra->timer >= 1.5f) {
        ((ModelExtraData *) extra->model->extraData)->pendingAnim = UFO_ALIEN_ANIM_CALL_STAND;
        extra->timer = 0.0f;
        extra->state = UFO_STATE_LAUNCH;
    }
}

/* TickUfo, UFO_STATE_LAUNCH. */
static inline void TickUfoLaunch(Scene *scene, Actor *actor, UfoExtraData *extra) {
    ModelExtraData *creature;

    creature = extra->model->extraData;

    if (creature->animIndex == UFO_ALIEN_ANIM_CALL_STAND) {
        creature->flags |= MODEL_ANIM_HOLD;
        if (creature->flags & MODEL_ANIM_DONE) {
            MotionSweep *walkerMtx;
            ModelExtraData *walker;
            Actor *held = extra->held;

            walker = held->extraData;
            walkerMtx = walker->sweep;

            extra->dome->flags &= ~ACTOR_FLAG_SOLID;
            extra->saucer->flags &= ~ACTOR_FLAG_SOLID;
            if (extra->launchYaw < 0) {
                extra->launchYaw = MTRandomSmall() % 360;
            }
            {
                Mtx44 rot;

                RotYToMtx44(rot, DEG_TO_RAD(extra->launchYaw));
                RotatePoint(&walkerMtx->anchor, &g_unitAxes[2], rot);
            }
            LaunchFrog(held, 0, extra->launchSpeed, -DEG_TO_RAD(45.0f));
            extra->held = NULL;
            extra->timer = 0.0f;
            extra->state = UFO_STATE_RESPAWN_WAIT;
            StartActorEvent(actor, UFO_EVENT_LAUNCH);
            StartActorEvent(actor, UFO_EVENT_LAUNCH_SCORE);
        }
    }
}

/* TickUfo, UFO_STATE_BLOWUP_START. */
static inline void TickUfoBlowupStart(Scene *scene, Actor *actor, UfoExtraData *extra) {
    ModelExtraData *creature;

    creature = extra->model->extraData;

    if (creature->animIndex == UFO_ALIEN_ANIM_STAND_BAD) {
        creature->flags |= MODEL_ANIM_HOLD;
        extra->state = UFO_STATE_BLOWUP_ANIM;
    }
}

/* TickUfo, UFO_STATE_BLOWUP_ANIM. */
static inline void TickUfoBlowupAnim(Scene *scene, Actor *actor, UfoExtraData *extra) {
    ModelExtraData *creature;

    creature = extra->model->extraData;

    if (creature->flags & MODEL_ANIM_DONE) {
        extra->timer = 0.0f;
        creature->flags &= ~MODEL_ANIM_HOLD;
        creature->pendingAnim = UFO_ALIEN_ANIM_BAD;
        extra->state = UFO_STATE_BLOWN_UP;
        StartActorEvent(actor, UFO_EVENT_BLOWUP_DONE);
    }
}

/* TickUfo, UFO_STATE_BLOWN_UP. */
static inline void TickUfoBlownUp(Scene *scene, Actor *actor, UfoExtraData *extra) {
    if (extra->held != NULL && (extra->flags & UFO_FLAG_LETS_GO)) {
        f32 speed = extra->launchSpeed;

        extra->dome->flags &= ~ACTOR_FLAG_SOLID;
        extra->saucer->flags &= ~ACTOR_FLAG_SOLID;
        LaunchFrog(extra->held, 0, speed, -DEG_TO_RAD(45.0f));
        extra->held = NULL;
    }
}

/* TickUfo, UFO_STATE_RESPAWN_WAIT. */
static inline void TickUfoRespawnWait(Scene *scene, Actor *actor, UfoExtraData *extra) {
    Actor *player;

    if (g_levelData->player == NULL) {
        extra->dome->flags |= ACTOR_FLAG_SOLID;
        extra->saucer->flags |= ACTOR_FLAG_SOLID;
        extra->state = UFO_STATE_RESET;
    }
}

/* TickUfo, UFO_STATE_RESET. */
static inline void TickUfoReset(Scene *scene, Actor *actor, UfoExtraData *extra) {
    ModelExtraData *creature;

    creature = extra->model->extraData;

    extra->timer = 0.0f;
    extra->flags = 0;
    extra->state = UFO_STATE_WAITING;
    creature->flags &= ~MODEL_ANIM_HOLD;
    SwitchAnimChannel(extra->model, UFO_ALIEN_ANIM_STAND);
}

/**
 * @note Address: 0x80078E10
 * @note Size: 0x6E0
 *
 * Per-frame update of the UFO (ACTOR_CODE_UFO). In UFO_STATE_WAITING it waits until the
 * player is walking within two units of `home`, then takes hold of it
 * (UFO_EVENT_GRAB) and starts its alien's UFO_ALIEN_ANIM_STAND_CALL. When that has played (UFO_EVENT_GRABBED) the
 * state steps on through UFO_STATE_GRAB_ANIM to UFO_STATE_RESET as animations
 * end or `timer` runs out: it pulls the held player to `target`
 * (UFO_STATE_PULL), launches it at a random angle by LaunchFrog
 * (UFO_STATE_LAUNCH), and goes back to waiting (UFO_STATE_RESPAWN_WAIT,
 * UFO_STATE_RESET). UFO_STATE_BLOWUP_START to UFO_STATE_BLOWN_UP leave the swing as it is. Every frame PoseUfoSwing poses the two
 * swing nodes, and the creature's animation advances.
 */
void TickUfo(Scene *scene, Actor *actor) {
    UfoExtraData *extra = actor->extraData;

    switch (extra->state) {
    case UFO_STATE_WAITING:
        TickUfoWaiting(scene, actor, extra);
        break;
    case UFO_STATE_GRAB_ANIM:
        TickUfoGrabAnim(scene, actor, extra);
        break;
    case UFO_STATE_BEAM_DELAY:
        TickUfoBeamDelay(scene, actor, extra);
        break;
    case UFO_STATE_BEAM_ON:
        TickUfoBeamOn(scene, actor, extra);
        break;
    case UFO_STATE_PULL:
        TickUfoPull(scene, actor, extra);
        break;
    case UFO_STATE_RELEASE_DELAY:
        TickUfoReleaseDelay(scene, actor, extra);
        break;
    case UFO_STATE_LAUNCH:
        TickUfoLaunch(scene, actor, extra);
        break;
    case UFO_STATE_BLOWUP_START:
        TickUfoBlowupStart(scene, actor, extra);
        break;
    case UFO_STATE_BLOWUP_ANIM:
        TickUfoBlowupAnim(scene, actor, extra);
        break;
    case UFO_STATE_BLOWN_UP:
        TickUfoBlownUp(scene, actor, extra);
        break;
    case UFO_STATE_RESPAWN_WAIT:
        TickUfoRespawnWait(scene, actor, extra);
        break;
    case UFO_STATE_RESET:
        TickUfoReset(scene, actor, extra);
        break;
    }

    if (extra->state != UFO_STATE_BLOWUP_START && extra->state != UFO_STATE_BLOWUP_ANIM && extra->state != UFO_STATE_BLOWN_UP) {
        PoseUfoSwing(actor, extra, &extra->pos, scene);
    }
    AdvanceAnimTimerAndEvaluate(extra->model, scene->frameDt);
}

/**
 * @note Address: 0x80078C4C
 * @note Size: 0x1C4
 *
 * A frog touches the UFO (the dome, ACTOR_CODE_UFO, or the saucer, ACTOR_CODE_UFO_SAUCER,
 * which points at the dome). The first touch rewinds the frog (snapshot 10)
 * and runs the UFO's UFO_EVENT_FIRST_TOUCH. After that, a frog that may land on it, while
 * the UFO is idle, blows it up: the alien plays UFO_ALIEN_ANIM_STAND_BAD, both parts are
 * hidden, the frog takes MOVEMENT_POSE_CARRIED, the UFO's UFO_EVENT_BLOWN_UP runs, its sound emitter
 * and front effect are released and a sound plays. Returns whether it blew
 * up. For any other subtype the UFO is read from an unset local.
 */
BOOL HitUfo(Actor *target, Actor *mover, Vec *moverPos) {
    Actor *owner;
    UfoExtraData *extra;
    s32 flags;

    if (target->subtype == ACTOR_CODE_UFO) {
        owner = target;
    } else if (target->subtype == ACTOR_CODE_UFO_SAUCER) {
        owner = ((UfoSaucerExtraData *) target->extraData)->dome;
    }
    extra = owner->extraData;
    flags = extra->flags;
    if (flags & 4) {
        if (((CarriedExtraData *) mover->extraData)->flags & CARRIED_FLAG_NO_PICKUP) {
            return FALSE;
        }
    } else {
        RewindActorSnapshot(mover, 10);
        extra->flags |= UFO_FLAG_PLAYER_REWOUND;
        StartActorEvent(owner, UFO_EVENT_FIRST_TOUCH);
        return FALSE;
    }
    if (extra->state == UFO_STATE_WAITING && !(flags & 1)) {
        Actor *button = extra->model;
        ModelExtraData *buttonExtra = button->extraData;
        Actor *part;

        extra->flags = flags | 1;
        buttonExtra->pendingAnim = UFO_ALIEN_ANIM_STAND_BAD;
        extra->state = UFO_STATE_BLOWUP_START;
        extra->dome->flags &= ~ACTOR_FLAG_SOLID;
        extra->saucer->flags &= ~ACTOR_FLAG_SOLID;
        extra->dome->flags |= ACTOR_FLAG_HIDDEN;
        extra->saucer->flags |= ACTOR_FLAG_HIDDEN;
        SetMovementPose(mover, MOVEMENT_POSE_CARRIED);
        extra->held = mover;
        part = extra->dome;
        StartActorEvent(part, UFO_EVENT_BLOWN_UP);
        if (extra->idleSfx != NULL) {
            ReleaseActor(g_scene->actorPool, extra->idleSfx);
            extra->idleSfx = NULL;
        }
        PlayUISound(SFX_HIT_BOMB_LAUNCH_PAD_UFO);
        if (extra->frontEffect != NULL) {
            ReleaseActor(g_scene->actorPool, extra->frontEffect);
            extra->frontEffect = NULL;
        }
        return TRUE;
    }
    return FALSE;
}

/**
 * @note Address: 0x80078C40
 * @note Size: 0xC
 *
 * Sets the UFO's frontEffect, the actor its beam keeps in front of it
 * (script: SetUfoFrontEffect).
 */
void SetUfoFrontEffect(Actor *actor, s32 value) {
    UfoExtraData *extraData = actor->extraData;
    extraData->frontEffect = (Actor *) value;
}

/**
 * @note Address: 0x800788B4
 * @note Size: 0x38C
 *
 * Tick callback of an ACTOR_CODE_UFO_BEAM actor, a coloured glow round the child (+0x30)
 * of the actor it follows. It is drawn at a fixed scale (1.5 by 1.0 by 1.5, the
 * middle one the fade-in or out fraction while it fades). Over half a second
 * it fades in (UFO_BEAM_FADE_IN, the alpha of both colours rising to `maxAlpha`), then
 * holds (UFO_BEAM_HOLD) until something sets UFO_BEAM_FADE_OUT, which fades it out the
 * same way and hides the actor (flag 0x40, UFO_BEAM_OVER). Its two spin angles turn all the
 * while, it is put on the child's position, and that child's own extra data, if
 * it has any, has its position moved to 2.7 units from the child away from the
 * camera.
 */
void TickUfoBeam(Scene *scene, Actor *actor) {
    UfoBeamExtraData *extra = actor->extraData;
    Actor *child;
    UfoExtraData *anchor;

    actor->scale.x = 1.5f;
    actor->scale.y = 1.0f;
    actor->scale.z = 1.5f;
    extra->drawCount = 0;
    switch (extra->state) {
    case UFO_BEAM_FADE_IN:
        extra->timer += scene->frameDt;
        if (extra->timer > 0.5f) {
            SetGlowAlpha(&extra->colorA, extra->maxAlpha);
            SetGlowAlpha(&extra->colorB, extra->maxAlpha);
            actor->scale.y = 1.0f;
            extra->timer = 0.0f;
            extra->state = UFO_BEAM_HOLD;
        } else {
            f32 fraction = extra->timer / 0.5f;

            FadeGlowAlpha(&extra->colorA, extra->maxAlpha, fraction);
            FadeGlowAlpha(&extra->colorB, extra->maxAlpha, fraction);
            actor->scale.y = fraction;
        }
        break;
    case UFO_BEAM_HOLD:
        extra->timer += scene->frameDt;
        break;
    case UFO_BEAM_FADE_OUT:
        extra->timer += scene->frameDt;
        if (extra->timer > 0.5f) {
            SetGlowAlpha(&extra->colorA, 0);
            SetGlowAlpha(&extra->colorB, 0);
            actor->flags |= ACTOR_FLAG_HIDDEN;
            extra->state = UFO_BEAM_OVER;
        } else {
            f32 fraction = 1.0f - extra->timer / 0.5f;

            FadeGlowAlpha(&extra->colorA, extra->maxAlpha, fraction);
            FadeGlowAlpha(&extra->colorB, extra->maxAlpha, fraction);
        }
        break;
    case UFO_BEAM_OVER:
        break;
    }
    {
        f32 dt = scene->frameDt;

        extra->spinA = DEG_TO_RAD(30.0f) * dt + extra->spinA;
        if (extra->spinA > 2.0f * PI_F) {
            extra->spinA = 0.0f;
        }
        extra->spinB = DEG_TO_RAD(45.0f) * dt + extra->spinB;
        if (extra->spinB > 2.0f * PI_F) {
            extra->spinB = 0.0f;
        }
    }
    actor->pos.x = extra->owner->dome->pos.x;
    actor->pos.y = extra->owner->dome->pos.y;
    actor->pos.z = extra->owner->dome->pos.z;
    anchor = extra->owner;
    child = anchor->frontEffect;
    if (child != NULL) {
        Vec toCamera;

        ComputeNormalizedDelta(&toCamera, &g_scene->activeView->camera.eye, &anchor->dome->pos);
        ScaleAddVec(&child->pos, &toCamera, -2.7f, &anchor->dome->pos);
    }
}

/**
 * @note Address: 0x80078834
 * @note Size: 0x80
 *
 * Picks one of `actor`'s own +0x74 sub-object's +0x30/+0x34 fields (+0x30
 * if its drawCount is 0 or 1, else +0x34) and writes it into the
 * current drawItemList's own +0x18 field, then calls SetDrawItemList(NULL)
 * followed by SetDrawItemList(drawItemList). Always returns 1.
 */
BOOL ApplyUfoBeamColor(Actor *actor, void *item) {
    UfoBeamExtraData *sub = actor->extraData;
    DrawItemList *list = g_renderState.drawItemList;
    u8 kind = sub->drawCount;

    if (kind == 0 || kind == 1) {
        list->tevColor0.rgba = sub->colorA;
        SetDrawItemList(NULL);
        SetDrawItemList(list);
    } else {
        list->tevColor0.rgba = sub->colorB;
        SetDrawItemList(NULL);
        SetDrawItemList(list);
    }
    return 1;
}

/**
 * @note Address: 0x800786C8
 * @note Size: 0x16C
 *
 * Draw callback of a node whose extra data holds two spin angles (+0x1C,
 * +0x20) and a draw counter (drawCount, cleared here). Sets the node's scale and
 * then draws its shape twice per pass, over two passes: first turned by the
 * first angle, then turned by the second and shrunk in X and Y. The first
 * pass culls back faces and writes depth; the second culls the other side and
 * leaves depth alone.
 */
void DrawDoubleSpinShape(Actor *node, void *item) {
    s32 pass;
    UfoBeamExtraData *extra = node->extraData;
    AlignedMtx44 mtx;
    f32 shrink;
    u32 cull;

    extra->drawCount = 0;
    node->scale.x = 1.5f;
    shrink = 1.05f;
    node->scale.y = 1.0f;
    node->scale.z = 1.5f;
    for (pass = 0; pass < 2; pass++) {
        cull = pass == 0 ? GX_CULL_FRONT : GX_CULL_BACK;
        SetRenderOption(RENDER_OPTION_CULL_MODE, cull);
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, pass != 0);
        RotYToMtx44(mtx.m, extra->spinA);
        RotateVectors(mtx.m, &node->rot[0], g_unitAxes, 3);
        BuildNodeLocalToWorldMtx(mtx.m, node);
        SetChannelMtx(RS_MTX_MODEL, mtx.m);
        DrawShapePrimitive(node, item);
        extra->drawCount++;
        RotYToMtx44(mtx.m, extra->spinB);
        node->scale.x *= shrink;
        node->scale.y *= shrink;
        RotateVectors(mtx.m, &node->rot[0], g_unitAxes, 3);
        BuildNodeLocalToWorldMtx(mtx.m, node);
        SetChannelMtx(RS_MTX_MODEL, mtx.m);
        DrawShapePrimitive(node, item);
        extra->drawCount++;
    }
}
