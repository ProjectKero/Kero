#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/BuildRotationMatrices.h"
#include "game/DrawShapePrimitive.h"
#include "game/RenderPipelineState.h"
#include "game/RotateVectors.h"
#include "game/SetChannelMtx.h"
#include "game/UnitAxes.h"
#include "game/sweep_data/DrawDoubleSpinShape.h"
#include "game/DrawEngineFlush.h"
#include "game/UfoBeamExtraData.h"
#include "game/ComputeNormalizedDelta.h"
#include "game/PsVec.h"
#include "game/Scene.h"
#include "game/SharedConstants.h"
#include "game/TickUfoBeam.h"
#include "game/UfoExtraData.h"
#include "game/CarryExtraData.h"
#include "game/PlayUISound.h"
#include "game/PoolNodeList.h"
#include "game/RewindActorSnapshot.h"
#include "game/SetMovementPose.h"
#include "game/StartKeroEvent.h"
#include "game/HitUfo.h"
#include "game/EvaluateEasingCurve.h"
#include "game/GameState.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/JitteredWaves.h"
#include "game/MtxRowConcat.h"
#include "game/MTRandom.h"
#include "game/PoseUfoSwing.h"
#include "game/RenderSlotAnim.h"
#include "game/RenderSlotExtraData.h"
#include "game/MotionSweep.h"
#include "game/ResetWalkerForLaunch.h"
#include "perlin/noise.h"
#include "game/RotatePoint.h"
#include "game/GrabFrog.h"
#include "game/SpawnSfxEmitterActor.h"
#include "game/TickUfo.h"
#include "game/ReleaseUfoPlayer.h"
#include "game/ActorCode.h"
#include "game/DrawItemListSetup.h"
#include "game/GetTextureCacheSlot.h"
#include "game/RefreshDrawItemListField0x18.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/ShapeRecord.h"
#include "game/SnapActorToGroundHeight.h"
#include "game/InitUfo.h"
#include "game/SetUfoFrontEffect.h"














/**
 * @note Address: 0x800786C8
 * @note Size: 0x16C
 * @note Match: 97.66% (fuzzy)
 *
 * Draw callback of a node whose extra data holds two spin angles (+0x1C,
 * +0x20) and a draw counter (+0x25, cleared here). Sets the node's scale
 * and then draws its shape twice per pass, over two passes: first turned by
 * the first angle, then turned by the second and shrunk in X and Y. The first
 * pass culls back faces and writes depth; the second culls the other side and
 * leaves depth alone. Real struct names are unconfirmed - kept as raw
 * offsets.
 *
 * NonMatching: scheduling only - retail loads the cull-mode option id (0x16)
 * before choosing the mode value.
 */
void DrawDoubleSpinShape(Actor *node, void *item) {
    s32 pass;
    UfoBeamExtraData *extra = node->extraData;
    AlignedMtx44 mtx;
    f32 shrink;
    u32 cull;

    extra->unk25 = 0;
    node->scale.x = 1.5f;
    shrink = 1.05f;
    node->scale.y = 1.0f;
    node->scale.z = 1.5f;
    for (pass = 0; pass < 2; pass++) {
        cull = 2;
        if (pass == 0) {
            cull = 1;
        }
        SetRenderOption(RENDER_OPTION_CULL_MODE, cull);
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, pass != 0);
        RotYToMtx44(mtx.m, extra->spinA);
        RotateVectors(mtx.m, &node->basisRow0, g_unitAxes, 3);
        BuildNodeLocalToWorldMtx(mtx.m, node);
        SetChannelMtx(0, mtx.m);
        DrawShapePrimitive(node, item);
        extra->unk25++;
        RotYToMtx44(mtx.m, extra->spinB);
        node->scale.x = node->scale.x * shrink;
        node->scale.y = node->scale.y * shrink;
        RotateVectors(mtx.m, &node->basisRow0, g_unitAxes, 3);
        BuildNodeLocalToWorldMtx(mtx.m, node);
        SetChannelMtx(0, mtx.m);
        DrawShapePrimitive(node, item);
        extra->unk25++;
    }
}

/**
 * @note Address: 0x80078834
 * @note Size: 0x80
 * @note Match: 100% (fuzzy)
 *
 * Picks one of `a`'s own +0x74 sub-object's +0x30/+0x34 fields (+0x30
 * if its own +0x25 byte is 0 or 1, else +0x34) and writes it into the
 * current drawItemList's own +0x18 field, then calls SetDrawItemList(NULL)
 * followed by SetDrawItemList(drawItemList). Always returns 1.
 */
BOOL RefreshDrawItemListField0x18(Actor *a, void *item) {
    UfoBeamExtraData *sub = a->extraData;
    DrawItemList *list = g_renderState.drawItemList;
    u8 kind = sub->unk25;

    if (kind == 0 || kind == 1) {
        list->unk18 = *(u32 *) &sub->colorA;
        SetDrawItemList(NULL);
        SetDrawItemList(list);
    } else {
        list->unk18 = *(u32 *) &sub->colorB;
        SetDrawItemList(NULL);
        SetDrawItemList(list);
    }
    return 1;
}

/* Sets the alpha of a colour, writing the whole packed colour back. */
static inline void SetGlowAlpha(GXColor *color, u8 alpha) {
    *(u32 *) color = (color->r << 24) | (color->g << 16) | (color->b << 8) | alpha;
}

/**
 * @note Address: 0x800788B4
 * @note Size: 0x38C
 * @note Match: 90.72% (fuzzy)
 *
 * Tick callback of a code 0x3D actor, a coloured glow round the child (+0x30)
 * of the actor it follows. It is drawn at a fixed scale (1.5 by 1.0 by 1.5, the
 * middle one the fade-in or out fraction while it fades). Over half a second
 * it fades in (state 0, the alpha of both colours rising to `maxAlpha`), then
 * holds (1) until something sets state 2, which fades it out the same way and
 * hides the actor (flag 0x40, state 3). Its two spin angles turn all the
 * while, it is put on the child's position, and that child's own extra data, if
 * it has any, has its position moved to 2.7 units from the child away from the
 * camera.
 *
 * NonMatching: retail builds each packed colour with a chain of rlwimi (the colour is written as bit fields); this builds it with shifts and ors.
 */
void TickUfoBeam(Scene *scene, Actor *actor) {
    UfoBeamExtraData *extra = actor->extraData;
    Actor *child;
    UfoExtraData *anchor;

    actor->scale.x = 1.5f;
    actor->scale.y = 1.0f;
    actor->scale.z = 1.5f;
    extra->unk25 = 0;
    switch ((s32) extra->state) {
    case 0:
        extra->timer = extra->timer + scene->frameDt;
        if (extra->timer > 0.5f) {
            SetGlowAlpha(&extra->colorA, extra->maxAlpha);
            SetGlowAlpha(&extra->colorB, extra->maxAlpha);
            actor->scale.y = 1.0f;
            extra->timer = 0.0f;
            extra->state = 1;
        } else {
            f32 fraction = extra->timer / 0.5f;

            SetGlowAlpha(&extra->colorA, (s32) ((f32) extra->maxAlpha * fraction));
            SetGlowAlpha(&extra->colorB, (s32) ((f32) extra->maxAlpha * fraction));
            actor->scale.y = fraction;
        }
        break;
    case 1:
        extra->timer = extra->timer + scene->frameDt;
        break;
    case 2:
        extra->timer = extra->timer + scene->frameDt;
        if (extra->timer > 0.5f) {
            SetGlowAlpha(&extra->colorA, 0);
            SetGlowAlpha(&extra->colorB, 0);
            actor->flags |= ACTOR_FLAG_HIDDEN;
            extra->state = 3;
        } else {
            f32 fraction = 1.0f - extra->timer / 0.5f;

            SetGlowAlpha(&extra->colorA, (s32) ((f32) extra->maxAlpha * fraction));
            SetGlowAlpha(&extra->colorB, (s32) ((f32) extra->maxAlpha * fraction));
        }
        break;
    }
    extra->spinA = 0.5235988f * scene->frameDt + extra->spinA;
    if (extra->spinA > 6.2831855f) {
        extra->spinA = 0.0f;
    }
    extra->spinB = 0.7853982f * scene->frameDt + extra->spinB;
    if (extra->spinB > 6.2831855f) {
        extra->spinB = 0.0f;
    }
    actor->pos.x = extra->owner->dome->pos.x;
    actor->pos.y = extra->owner->dome->pos.y;
    actor->pos.z = extra->owner->dome->pos.z;
    anchor = extra->owner;
    if (anchor->frontEffect != NULL) {
        Vec toCamera;

        child = anchor->dome;
        ComputeNormalizedDelta(&toCamera, &g_scene->activeView->camera.eye, &child->pos);
        ScaleAddVec(&anchor->frontEffect->pos, &toCamera, -2.7f, &child->pos);
    }
}

/**
 * @note Address: 0x80078C40
 * @note Size: 0xC
 * @note Match: 100% (fuzzy)
 *
 * Sets the UFO's frontEffect, the actor its beam keeps in front of it
 * (script: SetUfoFrontEffect).
 */
void SetUfoFrontEffect(Actor *actor, s32 value) {
    UfoExtraData *extraData = actor->extraData;
    extraData->frontEffect = (Actor *) value;
}

/**
 * @note Address: 0x80078C4C
 * @note Size: 0x1C4
 * @note Match: 98.72% (fuzzy)
 *
 * A frog touches the UFO (the dome, code 0x28, or the saucer, code 0x2C,
 * which points at the dome). The first touch rewinds the frog (snapshot 10)
 * and runs the UFO's event 5. After that, a frog that may land on it, while
 * the UFO is idle, blows it up: the UFO's model plays anim 4, both parts are
 * hidden, the frog takes pose 8, the UFO's event 6 runs, its sound emitter
 * and front effect are released and a sound plays. Returns whether it blew
 * up. For any other subtype the UFO is read from an unset local, as in
 * retail.
 *
 * NonMatching: scheduling only - retail loads the model and computes the
 * flags before storing the state.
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
    extra = (UfoExtraData *) owner->extraData;
    flags = extra->flags;
    if (flags & 4) {
        if (((CarriedExtraData *) mover->extraData)->flags & 0x80) {
            return FALSE;
        }
    } else {
        RewindActorSnapshot(mover, 10);
        extra->flags |= 4;
        if (owner->flags & ACTOR_FLAG_HAS_EVENT) {
            StartKeroEvent(g_scene->vm, owner->unk18, owner, 5);
        }
        return FALSE;
    }
    if (extra->state == 0 && !(flags & 1)) {
        Actor *button = extra->model;
        Actor *part;

        extra->flags = flags | 1;
        ((RenderSlotExtraData *) button->extraData)->pendingAnim = 4;
        extra->state = 7;
        extra->dome->flags &= ~4;
        extra->saucer->flags &= ~4;
        extra->dome->flags |= 0x40;
        extra->saucer->flags |= 0x40;
        SetMovementPose(mover, 8);
        extra->held = mover;
        part = extra->dome;
        if (part->flags & ACTOR_FLAG_HAS_EVENT) {
            StartKeroEvent(g_scene->vm, part->unk18, part, 6);
        }
        if (extra->idleSfx != NULL) {
            ReleasePoolNode(g_scene->actorPool, extra->idleSfx);
            extra->idleSfx = NULL;
        }
        PlayUISound(0x15E);
        if (extra->frontEffect != NULL) {
            ReleasePoolNode(g_scene->actorPool, extra->frontEffect);
            extra->frontEffect = NULL;
        }
        return TRUE;
    }
    return FALSE;
}

/* Starts event `index` of the actor's script, if it has one. */
static inline void FireUfoEvent(Actor *actor, s32 index) {
    if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
        StartKeroEvent(g_scene->vm, actor->eventIndex, actor, index);
    }
}

/**
 * @note Address: 0x80078E10
 * @note Size: 0x6E0
 *
 * Per-frame update of the UFO (code 0x28). In state 0 it waits until the
 * player is walking within two units of `home`, then takes hold of it
 * (event 0) and starts its model's animation 1. When that has played (event 1) the
 * state steps on through 1-11 as animations end or `timer` runs out: it
 * pulls the held player to `target` (4), launches it at a random angle by
 * ResetWalkerForLaunch (6), and goes back to waiting (10, 11). States 7-9
 * leave the swing as it is. Every frame PoseUfoSwing poses the two
 * swing nodes, and the creature's animation advances.
 *
 * NonMatching: the distance test's float registers (retail loads `home.x`
 * straight into f3) and the int-to-float bias constant, which waits on a unit
 * owning that .sdata2 range.
 */
void TickUfo(Scene *scene, Actor *actor) {
    RenderSlotExtraData *creature;
    Actor *player;
    UfoExtraData *extra = actor->extraData;

    switch (extra->state) {
    case 0: {
        player = g_levelData->player;
        creature = extra->model->extraData;

        if (!(g_levelData->flags & 0x820) && extra->flags == 0) {
            if (player != NULL) {
                RenderSlotExtraData *playerExtra = player->extraData;

                if (playerExtra->pose == 6 && !(playerExtra->flags & 0x80)) {
                    f32 dz = extra->home.z - player->pos.z;
                    f32 dx = extra->home.x - player->pos.x;

                    if (dz * dz + dx * dx < 4.0f) {
                        FireUfoEvent(actor, 0);
                        GrabFrog(player, -1, 1);
                        extra->held = player;
                        creature->pendingAnim = 1;
                    }
                }
            }
            if (extra->held != NULL && creature->animIndex == 1) {
                FireUfoEvent(actor, 1);
                creature->flags |= RENDER_SLOT_ANIM_HOLD;
                extra->target = player->pos;
                extra->timer = 0.0f;
                extra->state = 1;
            }
        }
        break;
    }
    case 1: {
        creature = extra->model->extraData;

        if (creature->flags & RENDER_SLOT_ANIM_DONE) {
            creature->pendingAnim = 2;
            creature->flags &= ~RENDER_SLOT_ANIM_HOLD;
            extra->timer = 0.0f;
            extra->state = 2;
        }
        break;
    }
    case 2:
        extra->timer = extra->timer + scene->frameDt;
        if (extra->timer >= 2.0f) {
            Actor *markerActor;

            extra->timer = 0.0f;
            extra->state = 3;
            markerActor = extra->beam;
            if (markerActor != NULL) {
                UfoBeamExtraData *marker;

                markerActor->flags &= ~(ACTOR_FLAG_DISABLED | 0x40);
                marker = markerActor->extraData;
                marker->state = 0;
                marker->timer = 0.0f;
            }
        }
        break;
    case 3: {
        Actor *held = extra->held;

        extra->timer = extra->timer + scene->frameDt;
        if (extra->timer >= 2.0f) {
            Mtx44 mtx;

            extra->timer = 0.0f;
            extra->state = 4;
            extra->holdSfx = SpawnSfxEmitterActor(0xCC, extra->dome, 30.0f);
            SwitchAnimChannel(held, 0x10);
            AxisAngleToMtx44(mtx, &held->rot[0], 0.69813174f);
            RotateVectors(mtx, &held->rot[0], &held->rot[0], 3);
        }
        break;
    }
    case 4:
        extra->timer = extra->timer + scene->frameDt;
        if (extra->timer >= 3.0f) {
            Actor *markerActor;

            FireUfoEvent(actor, 2);
            if (extra->holdSfx != NULL) {
                ReleasePoolNode(g_scene->actorPool, extra->holdSfx);
            }
            extra->timer = 0.0f;
            extra->state = 5;
            PlaySfxAtPositionB(0xCD, &extra->dome->pos, 50.0f);
            markerActor = extra->beam;
            if (markerActor != NULL) {
                UfoBeamExtraData *marker = markerActor->extraData;

                marker->timer = 0.0f;
                marker->state = 2;
            }
        } else {
            f32 ease = EvaluateEasingCurve(0, extra->timer, 3.0f);
            Vec dir;
            f32 dist = ComputeNormalizedDelta(&dir, &extra->target, &extra->pos);

            ScaleAddVec(&extra->held->pos, &dir, dist * ease, &extra->target);
        }
        break;
    case 5:
        extra->timer = extra->timer + scene->frameDt;
        if (extra->timer >= 1.5f) {
            ((RenderSlotExtraData *) extra->model->extraData)->pendingAnim = 3;
            extra->timer = 0.0f;
            extra->state = 6;
        }
        break;
    case 6: {
        creature = extra->model->extraData;

        if (creature->animIndex == 3) {
            creature->flags |= RENDER_SLOT_ANIM_HOLD;
            if (creature->flags & RENDER_SLOT_ANIM_DONE) {
                Actor *held = extra->held;
                RenderSlotExtraData *walker = held->extraData;
                MotionSweep *walkerMtx = walker->sweep;

                extra->dome->flags &= ~4;
                extra->saucer->flags &= ~4;
                if (extra->launchYaw < 0) {
                    extra->launchYaw = MTRandomSmall() % 360;
                }
                {
                    Mtx44 rot;

                    RotYToMtx44(rot, 3.1415927f * (f32) extra->launchYaw / 180.0f);
                    RotatePoint(&walkerMtx->anchor, &g_unitAxes[2], rot);
                }
                ResetWalkerForLaunch(held, 0, extra->launchSpeed, -0.7853982f);
                extra->held = NULL;
                extra->timer = 0.0f;
                extra->state = 10;
                FireUfoEvent(actor, 3);
                FireUfoEvent(actor, 4);
            }
        }
        break;
    }
    case 7: {
        creature = extra->model->extraData;

        if (creature->animIndex == 4) {
            creature->flags |= RENDER_SLOT_ANIM_HOLD;
            extra->state = 8;
        }
        break;
    }
    case 8: {
        creature = extra->model->extraData;

        if (creature->flags & RENDER_SLOT_ANIM_DONE) {
            extra->timer = 0.0f;
            creature->flags &= ~RENDER_SLOT_ANIM_HOLD;
            creature->pendingAnim = 5;
            extra->state = 9;
            FireUfoEvent(actor, 7);
        }
        break;
    }
    case 9:
        if (extra->held != NULL && (extra->flags & 2)) {
            f32 speed = extra->launchSpeed;

            extra->dome->flags &= ~4;
            extra->saucer->flags &= ~4;
            ResetWalkerForLaunch(extra->held, 0, speed, -0.7853982f);
            extra->held = NULL;
        }
        break;
    case 10:
        if (g_levelData->player == NULL) {
            extra->dome->flags |= 4;
            extra->saucer->flags |= 4;
            extra->state = 11;
        }
        break;
    case 11: {
        creature = extra->model->extraData;

        extra->timer = 0.0f;
        extra->flags = 0;
        extra->state = 0;
        creature->flags &= ~RENDER_SLOT_ANIM_HOLD;
        SwitchAnimChannel(extra->model, 0);
        break;
    }
    }

    if (extra->state != 7 && extra->state != 8 && extra->state != 9) {
        PoseUfoSwing(actor, extra, &extra->pos, scene);
    }
    AdvanceAnimTimerAndEvaluate(extra->model, scene->frameDt);
}

/**
 * @note Address: 0x800794F0
 * @note Size: 0x3CC
 * @note Match: 100.00% (fuzzy)
 *
 * Poses code 0x28's two swing nodes about `pos`. Most states shake the first
 * node by noise and tilt it from the same noise; state 5 swings it by a
 * jittered triangle wave and keeps the tilt it ends on in `tiltX` and
 * `tiltZ`; states 3, 4, 6 and 10 reuse that tilt. The second node follows
 * the first, with the tilt turned about the vertical by `spin`, which
 * advances 1.05 radians a second and wraps at a full turn. `actor` is not
 * read; the caller passes it so `extra` lands in r4.
 *
 * NonMatching: the int-to-float bias constant (see TickUfo).
 */
void PoseUfoSwing(Actor *actor, UfoExtraData *extra, Vec *pos, Scene *scene) {
    AlignedMtx44 turn;
    AlignedMtx44 tiltX;
    AlignedMtx44 tiltZ;

    switch (extra->state) {
    case 0:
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
    case 5: {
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
    case 3:
    case 4:
    case 6:
    case 10:
        RotXToMtx44(tiltX.m, extra->tiltX);
        RotZToMtx44(tiltZ.m, extra->tiltZ);
        ConcatMtx44(turn.m, tiltX.m, tiltZ.m);
        RotateVectors(turn.m, &extra->dome->rot[0], g_unitAxes, 3);
        break;
    }

    extra->spin = 1.0471976f * scene->frameDt + extra->spin;
    if (extra->spin > 6.2831855f) {
        extra->spin = 0.0f;
    }
    RotYToMtx44(turn.m, extra->spin);
    ConcatMtx44(turn.m, turn.m, tiltX.m);
    ConcatMtx44(turn.m, turn.m, tiltZ.m);
    RotateVectors(turn.m, &extra->saucer->rot[0], g_unitAxes, 3);
    extra->dome->flags |= ACTOR_FLAG_ROTATED;
    extra->saucer->flags |= ACTOR_FLAG_ROTATED;
}

/**
 * @note Address: 0x800798BC
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Sets bit 0x2 of a u8 field at the actor's own extra-data buffer +0x21.
 * Confirmed caller is OpReleaseUfoPlayer
 * (game/KeroNatives_8002D9D4.c).
 */
void ReleaseUfoPlayer(Actor *actor) {
    UfoExtraData *extraData = actor->extraData;
    extraData->flags |= 2;
}

/**
 * @note Address: 0x800798D0
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Sibling of ReleaseUfoPlayer above
 * (retail-contiguous, immediately following it): stores 2 values into
 * the actor's own extra-data buffer at once - a s16 at +0x22 and a
 * f32 at +0x60. Confirmed caller is OpSetUfoLaunch
 * (game/KeroNatives_8002D9D4.c).
 */
void SetUfoLaunch(Actor *actor, s32 shortValue, f32 floatValue) {
    UfoExtraData *extraData = actor->extraData;
    extraData->launchYaw = shortValue;
    extraData->launchSpeed = floatValue;
}

/**
 * @note Address: 0x800798E0
 * @note Size: 0x1C4
 * @note Match: 100% (fuzzy)
 *
 * Builds a UFO: `dome` gets code 0x28, `saucer` code 0x2C pointing back at
 * the dome, and `model` is its animated creature. The
 * model is snapped to the ground, the UFO's home is worked out from it, a
 * sound emitter starts on the saucer and the UFO waits in state 0xB.
 * `beamActor`, if any, becomes its tractor beam (code 0x3D), coloured from its own
 * texture slot. Returns `dome`.
 */
Actor *InitUfo(Actor *model, Actor *dome, Actor *saucer, Actor *beamActor) {
    UfoExtraData *extra;
    UfoBeamExtraData *partExtra;
    Actor *third;

    InitCtxSubtypeAndAllocExtraData(dome, ACTOR_CODE_UFO);
    extra = (UfoExtraData *) dome->extraData;
    InitCtxSubtypeAndAllocExtraData(saucer, ACTOR_CODE_UFO_SAUCER);
    ((UfoSaucerExtraData *) saucer->extraData)->dome = dome;
    extra->model = model;
    extra->dome = dome;
    extra->saucer = saucer;
    extra->beam = beamActor;
    extra->dome->flags |= 0x20;
    extra->saucer->flags |= 0x20;
    SnapActorToGroundHeight(extra->model);
    ScaleAddVec(&extra->home, (Vec *) ((u8 *) model + 0x5C), 2.0f, &model->pos);
    extra->pos.x = extra->home.x;
    extra->pos.y = extra->dome->pos.y;
    extra->pos.z = extra->home.z;
    extra->state = 0xB;
    extra->idleSfx = SpawnSfxEmitterActor(0xD6, saucer, 13.0f);
    extra->launchYaw = -1;
    extra->launchSpeed = 2.5f;
    third = extra->beam;
    if (third != NULL) {
        third->flags |= ACTOR_FLAG_SCALED | 0x40;
        third->flags &= ~ACTOR_FLAG_DISABLED;
        third->pos.x = extra->pos.x;
        third->pos.y = extra->pos.y;
        third->pos.z = extra->pos.z;
        third->callback = RefreshDrawItemListField0x18;
        third->unk1B_lo = 0xE;
        InitCtxSubtypeAndAllocExtraData(third, ACTOR_CODE_UFO_BEAM);
        partExtra = (UfoBeamExtraData *) third->extraData;
        partExtra->owner = extra;
        partExtra->colorWords[0] = partExtra->colorWords[1] = partExtra->colorWords[2] =
            GetTextureCacheSlot(g_renderState.texBindingCache, g_scene->shapeTable->entries[third->param2].shape->firstPrimitive.textureId)->unk18;
        partExtra->state = 3;
    }
    return dome;
}
