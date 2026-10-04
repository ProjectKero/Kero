#include <dolphin/types.h>
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include <dolphin/os.h>
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/DrawBalloonString.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawItemListSetup.h"
#include "game/DrawShapePrimitive.h"
#include "game/GimmickModelExtraData.h"
#include "game/Mtx44Identity.h"
#include "game/PsVec.h"
#include "game/RenderPipelineState.h"
#include "game/SetChannelMtx.h"
#include "game/SharedConstants.h"
#include "game/TransformPoint.h"
#include "game/TransposeMtx44InPlace.h"
#include "game/UnitAxes.h"
#include "game/Vec3NormalizeH.h"
#include "game/ActorCode.h"
#include "game/BuildRotationMatrices.h"
#include "game/EvaluateEasingCurve.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/RotateVectors.h"
#include "game/StartTurningActor.h"
#include "game/ActorEventRecord.h"
#include "game/CarryExtraData.h"
#include "game/ComputeNormalizedDelta.h"
#include "game/GameState.h"
#include "game/PlainMtx44.h"
#include "game/Scene.h"
#include "game/SetActorStateAndForward.h"
#include "game/StartActorEvent.h"
#include "game/TickLandingBonusBalloon.h"
#include "game/AbandonGroundMovement.h"
#include "game/LevelEffectActors.h"
#include "perlin/noise.h"




















/* One corner of the string's ribbon as it is staged before being sent. */
typedef struct BalloonStringVertex {
    Vec pos;           /* 0x00 */
    S16Vec normal;     /* 0x0C */
    s16 normalW;       /* 0x12 */
    s16 u;             /* 0x14 */
    s16 v;             /* 0x16 */
} BalloonStringVertex;



/* The texture coordinates of the corners of a landing bonus balloon's string
 * (DrawBalloonString); the fourth corner reads the entry of the third twice. */
s16 kBalloonStringUv[8] = {
    0x300, 0x000, 0x400, 0x000, 0x400, 0x400, 0x300, 0x400,
};


/* A turning node's extra data. */
typedef struct TurningActorState {
    u8 pad00[0x20];
    u8 mode;          /* 0x20: 1 turning, 2 stopped */
    u8 pad21[3];
    f32 elapsed;      /* 0x24: seconds turning */
    Vec savedBasis[3]; /* 0x28: the orientation to turn from */
    Vec savedPos;     /* 0x4C */
} TurningActorState;



/* The turn lasts this many seconds, and ends a quarter turn round. */

























Vec kGimmickModelOffsets[18] = {
    { 0.0f, -0.2f, 0.0f },
    { 0.0f, -0.2f, 0.0f },
    { 0.0f, 0.3f, 0.0f },
    { 0.0f, 0.1f, 0.0f },
    { 0.0f, 0.0f, 0.1f },
    { 0.0f, -0.2f, 0.0f },
    { 0.0f, 0.1f, 0.0f },
    { 0.0f, -0.1f, 0.0f },
    { 0.0f, -0.2f, 0.0f },
    { 0.0f, -0.2f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, -0.2f, 0.0f },
    { 0.0f, -0.1f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, -0.2f, 0.0f },
    { 0.0f, -0.2f, 0.0f },
    { 0.0f, -0.1f, 0.0f },
    { 0.0f, -0.4f, 0.0f },
};

/**
 * @note Address: 0x8007C4D4
 * @note Size: 0x4F4
 * @note Match: 99.92% (fuzzy)
 *
 * Draws a landing bonus balloon node (kind 11 of the node-item draw table): the
 * balloon's own primitive, then its string, a ribbon turned to face the camera
 * that runs from the balloon down to the ground below its home. The camera's
 * position is the channel 1 matrix's translation taken back through its
 * rotation. Nothing more is drawn when the camera is farther than 400.0f
 * (squared) from the balloon; the ribbon is drawn at 80% alpha out to
 * 150.0f and 50% beyond it, and with whatever alpha the last draw left
 * in a register when the camera is closer than 100.0f. The node's draw item list is copied, given that alpha and set
 * before the ribbon, which is sent as four corners of a position, normal
 * and texture coordinate each.
 *
 * NonMatching: register numbering only.
 */
void DrawBalloonString(Actor *node, void *item) {
    AlignedMtx44 cameraMtx;
    DrawItemList list;
    BalloonStringVertex corners[4];
    Vec eye;
    Vec away;
    Vec side;
    Vec normal;
    GimmickModelExtraData *extra;
    f32 alpha;
    f32 distSq;

    DrawShapePrimitive(node, item);
    Mtx44Identity(cameraMtx.m);
    SetChannelMtx(0, cameraMtx.m);
    extra = node->extraData;
    GetChannelMtx(1, cameraMtx.m);
    eye.x = cameraMtx.m[3][0];
    eye.y = cameraMtx.m[3][1];
    eye.z = cameraMtx.m[3][2];
    cameraMtx.m[3][2] = cameraMtx.m[3][1] = cameraMtx.m[3][0] = 0.0f;
    TransposeMtx44InPlace(cameraMtx.m);
    TransformPoint(&eye, &eye, cameraMtx.m);
    eye.x = -eye.x;
    eye.y = -eye.y;
    eye.z = -eye.z;
    distSq = SquareDistVec(&eye, &node->pos);
    if (!(400.0f < distSq)) {
        u8 *color;

        if (100.0f < distSq) {
            if (distSq < 150.0f) {
                alpha = 0.8f;
            } else {
                alpha = 0.5f;
            }
        }
        list = *g_renderState.drawItemList;
        color = (u8 *) &list.defaultChanColor;
        list.defaultChanColor.packed = (color[0] << 24) | ((color[1] << 16) & 0xFF0000) | (color[2] << 8)
            | (u8) (255.0f * alpha);
        SetDrawItemList(&list);
        SubVecXZ(&away, &node->pos, &eye);
        NormalizeVec3(&away);
        CrossVec(&g_unitAxes[1], &away, &side);
        NormalizeVec3(&side);
        normal.x = away.x;
        normal.y = away.y;
        normal.z = away.z;
        ScaleVec(&side, &side, 0.05f);
        normal.x = -normal.x;
        normal.y = -normal.y;
        normal.z = -normal.z;
        ClearVtxDesc(0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_NRM, GX_DIRECT, GX_NRM_XYZ, GX_S16, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 10);
        SetGQR6(PSVEC_GQR6_FIXED14);
        corners[0].pos.x = node->pos.x - side.x;
        corners[0].pos.y = node->pos.y;
        corners[0].pos.z = node->pos.z - side.z;
        VecToS16VecGQR6(&corners[0].normal, &normal);
        corners[0].u = kBalloonStringUv[0];
        corners[0].v = kBalloonStringUv[1];
        corners[1].pos.x = node->pos.x + side.x;
        corners[1].pos.y = node->pos.y;
        corners[1].pos.z = node->pos.z + side.z;
        VecToS16VecGQR6(&corners[1].normal, &normal);
        corners[1].u = kBalloonStringUv[2];
        corners[1].v = kBalloonStringUv[3];
        corners[2].pos.x = extra->home.x + side.x;
        corners[2].pos.y = extra->groundY;
        corners[2].pos.z = extra->home.z + side.z;
        VecToS16VecGQR6(&corners[2].normal, &normal);
        corners[2].u = kBalloonStringUv[4];
        corners[2].v = kBalloonStringUv[5];
        corners[3].pos.x = extra->home.x - side.x;
        corners[3].pos.y = extra->groundY;
        corners[3].pos.z = extra->home.z - side.z;
        VecToS16VecGQR6(&corners[3].normal, &normal);
        corners[3].v = corners[3].u = kBalloonStringUv[6];
        DCFlushRange(corners, 0x60);
        FlushChannelState();
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition3f32(corners[0].pos.x, corners[0].pos.y, corners[0].pos.z);
        GXNormal3s16(corners[0].normal.x, corners[0].normal.y, corners[0].normal.z);
        GXTexCoord2s16(corners[0].u, corners[0].v);
        GXPosition3f32(corners[1].pos.x, corners[1].pos.y, corners[1].pos.z);
        GXNormal3s16(corners[1].normal.x, corners[1].normal.y, corners[1].normal.z);
        GXTexCoord2s16(corners[1].u, corners[1].v);
        GXPosition3f32(corners[2].pos.x, corners[2].pos.y, corners[2].pos.z);
        GXNormal3s16(corners[2].normal.x, corners[2].normal.y, corners[2].normal.z);
        GXTexCoord2s16(corners[2].u, corners[2].v);
        GXPosition3f32(corners[3].pos.x, corners[3].pos.y, corners[3].pos.z);
        GXNormal3s16(corners[3].normal.x, corners[3].normal.y, corners[3].normal.z);
        GXTexCoord2s16(corners[3].u, corners[3].v);
        if (node->flags & ACTOR_FLAG_SCALED) {
            SetRenderOption(RENDER_OPTION_0x8F, 0);
        }
    }
}

/* Puts `node` back to the orientation and position it saved and stops its turn. */
static inline void RestoreSavedTransform(Actor *node) {
    if (node != NULL) {
        TurningActorState *state = (TurningActorState *) node->extraData;

        node->basisRow0 = state->savedBasis[0];
        node->basisRow1 = state->savedBasis[1];
        node->basisRow2 = state->savedBasis[2];
        node->pos = state->savedPos;
        state->elapsed = 0.0f;
        state->mode = 0;
    }
}

/**
 * @note Address: 0x8007CA00
 * @note Size: 0xBC
 *
 * The per-frame update of a turning node: while its mode is 1 the elapsed
 * time grows by the frame time; at two seconds the mode becomes 2 and a sound
 * plays; before that the node's three basis vectors are the saved ones
 * rotated about the first saved vector by the eased fraction of a
 * quarter turn.
 */
void UpdateTurningActor(Scene *scene, Actor *node) {
    TurningActorState *state = (TurningActorState *) node->extraData;

    switch (state->mode) {
    case 0:
        break;
    case 1:
        state->elapsed += scene->frameDt;
        if (state->elapsed >= 2.0f) {
            state->mode = 2;
            PlaySfxAtPositionB(0x10F, &node->pos, 20.0f);
            return;
        }
        {
            Mtx44 turn;

            AxisAngleToMtx44(turn, &state->savedBasis[0], -1.5707964f * EvaluateEasingCurve(0, state->elapsed, 2.0f));
            RotateVectors(turn, &node->basisRow0, &state->savedBasis[0], 3);
        }
        break;
    case 2:
        break;
    }
}

/**
 * @note Address: 0x8007CABC
 * @note Size: 0xB4
 *
 * Restores the saved orientation and position, starts `node` turning
 * (mode 1) and plays its sound. Does nothing for NULL.
 */
void StartTurningActor(Actor *node) {
    if (node != NULL) {
        TurningActorState *state = (TurningActorState *) node->extraData;

        RestoreSavedTransform(node);
        state->mode = 1;
        PlaySfxAtPositionB(0x10E, &node->pos, 20.0f);
    }
}

/**
 * @note Address: 0x8007CB70
 * @note Size: 0x80
 *
 * Puts `node` back to the orientation and position it saved and stops
 * its turn (mode 0). Does nothing for NULL. StartTurningActor inlines it.
 */
void ResetTurningActor(Actor *node) {
    RestoreSavedTransform(node);
}

/**
 * @note Address: 0x8007CBF0
 * @note Size: 0x110
 *
 * Gives `node` the extra data of a turning node (code 0x32), saves its
 * orientation and position in it, and resets it to them (which also clears
 * the elapsed time and the mode).
 */
void InitTurningActor(Actor *node) {
    TurningActorState *state;

    InitCtxSubtypeAndAllocExtraData(node, ACTOR_CODE_32);
    state = (TurningActorState *) node->extraData;
    state->savedBasis[0] = node->basisRow0;
    state->savedBasis[1] = node->basisRow1;
    state->savedBasis[2] = node->basisRow2;
    state->savedPos = node->pos;
    RestoreSavedTransform(node);
}

/**
 * @note Address: 0x8007CD00
 * @note Size: 0x5A0
 * @note Match: 98.97% (fuzzy)
 *
 * Tick of a code 0x31 actor, the landing bonus balloon (InitGimmickModel).
 * 0: armed and the level's player (a kind-6 carriable the level lets act)
 * lands inside its radius: runs event 0 with a sound, takes hold of the
 * player and goes to 1. 1: waits for that event, runs event 1 and goes to 2.
 * 2: waits 0.5f seconds. 3: event 2 with a sound, the balloon hides
 * and its gimmick model is shown at its place (moved by the row of
 * kGimmickModelOffsets for its kind), with a burst actor set in front of the
 * balloon towards the camera. 4: the model turns about the vertical for
 * 4.0f seconds, a sound playing partway. 5-7 step on (the model is
 * hidden again at 6, with event 3). 8: event 4, lets the player go
 * (AbandonGroundMovement) and stops ticking (flag 0x20000000). 9 un-hides the balloon
 * once the level has no player; 10 puts it back to its start. Except while
 * popped, in modes 1 and 2 the balloon bobs about its home on perlin noise
 * during states 0-2.
 *
 * NonMatching: the same instructions as retail; the float registers of the
 * landing test and the jump table (this compile's own copy) differ.
 */
void TickLandingBonusBalloon(Scene *scene, Actor *actor) {
    GimmickModelExtraData *extra = actor->extraData;
    Actor *player;
    Actor *burst;
    Actor *model;

    switch (extra->state) {
    case 0:
        player = g_levelData->player;
        if ((extra->flags & 1) && player != NULL) {
            CarriedExtraData *playerExtra = (CarriedExtraData *) player->extraData;

            if (!(playerExtra->flags & 0x80) && !(g_levelData->flags & 0x820) && playerExtra->kind == 6) {
                Vec probe;
                f32 radiusSq;

                probe.x = extra->home.x;
                probe.y = extra->groundY;
                probe.z = extra->home.z;
                radiusSq = extra->radius * extra->radius;
                if (SquareDistVec(&player->pos, &probe) <= 2.0f * radiusSq) {
                    f32 dz = player->pos.z - actor->pos.z;
                    f32 dx = player->pos.x - actor->pos.x;

                    if (dz * dz + dx * dx <= radiusSq) {
                        if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                            extra->event = StartActorEvent(g_scene->eventRecords, actor->eventIndex, actor, 0);
                        }
                        PlaySfxAtPositionB(0x176, &actor->pos, 40.0f);
                        SetActorStateAndForward(player, -1, 1);
                        extra->target = player;
                        extra->state = 1;
                    }
                }
            }
        }
        break;
    case 1:
        if (extra->event != NULL) {
            if (extra->event->flags1 & 0x80) {
                extra->event = NULL;
            }
        } else {
            if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                StartActorEvent(g_scene->eventRecords, actor->eventIndex, actor, 1);
            }
            extra->state = 2;
        }
        break;
    case 2:
        extra->timer = extra->timer + scene->frameDt;
        if (extra->timer >= 0.5f) {
            extra->timer = 0.0f;
            extra->state = 3;
        }
        break;
    case 3:
        if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
            StartActorEvent(g_scene->eventRecords, actor->eventIndex, actor, 2);
        }
        PlaySfxAtPositionB(0x15D, &actor->pos, 20.0f);
        actor->flags |= ACTOR_FLAG_HIDDEN;
        extra->model->flags &= ~0x40;
        AddVec(&extra->model->pos, &actor->pos, &kGimmickModelOffsets[extra->kind - 1]);
        burst = GetLevelEffectActor(0);
        if (burst != NULL) {
            Vec offset;
            Vec delta;

            offset.x = 0.0f;
            offset.y = 0.2f;
            offset.z = 0.0f;
            ComputeNormalizedDelta(&delta, &g_scene->activeView->camera.eye, &actor->pos);
            ScaleAddVec(&offset, &delta, -0.2f, &offset);
            AddVec(&burst->pos, &actor->pos, &offset);
            burst->flags |= ACTOR_FLAG_ROTATED;
        }
        extra->timer = 0.0f;
        extra->state = 4;
        break;
    case 4:
        extra->timer = extra->timer + scene->frameDt;
        if (extra->timer >= 4.0f) {
            extra->timer = 0.0f;
            extra->state = 5;
        } else {
            PlainMtx44 turn;

            if (extra->timer >= 1.3333334f && !(extra->flags & 2)) {
                PlaySfxAtPositionB(0x18C, &actor->pos, 20.0f);
                extra->flags |= 2;
            }
            RotYToMtx44(turn.m, 1.0471976f * scene->frameDt);
            RotateVectors(turn.m, &extra->model->rot[0], &extra->model->rot[0], 3);
        }
        break;
    case 5:
        extra->timer = 0.0f;
        extra->state = 6;
        break;
    case 6:
        if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
            StartActorEvent(g_scene->eventRecords, actor->eventIndex, actor, 3);
        }
        extra->timer = 0.0f;
        extra->model->flags |= 0x40;
        extra->state = 7;
        break;
    case 7:
        extra->timer = 0.0f;
        extra->state = 8;
        break;
    case 8:
        if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
            StartActorEvent(g_scene->eventRecords, actor->eventIndex, actor, 4);
        }
        AbandonGroundMovement(extra->target, extra->target->extraData);
        extra->target = NULL;
        actor->flags |= ACTOR_FLAG_DISABLED;
        break;
    case 9:
        if (g_levelData->player == NULL) {
            actor->flags &= ~ACTOR_FLAG_HIDDEN;
        }
        break;
    case 10:
        if (g_levelData->player == NULL) {
            extra->timer = 0.0f;
            extra->model = NULL;
            extra->kind = -1;
            extra->unk30 = 0.0f;
            extra->state = 0;
        }
        break;
    }
    if (!(actor->flags & ACTOR_FLAG_DISABLED) && !(actor->flags & ACTOR_FLAG_HIDDEN) && (extra->mode == 1 || extra->mode == 2)
        && (extra->state == 0 || extra->state == 1 || extra->state == 2)) {
        actor->pos.x = 0.5f * noise2(extra->home.x, scene->elapsedTime * 0.5f) + extra->home.x;
        actor->pos.y = 0.1f * noise2(extra->home.y, scene->elapsedTime * 0.5f) + extra->home.y;
        actor->pos.z = 0.5f * noise2(extra->home.z, scene->elapsedTime * 0.5f) + extra->home.z;
    }
}
