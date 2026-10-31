#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <stddef.h>

#include "game/BillboardNumber.h"
#include "game/ActorCode.h"
#include "game/BillboardNumberActor.h"
#include "game/RenderPipeline.h"
#include "game/GameState.h"
#include "game/RenderPipelineState.h"
#include "game/AlignedMtx44.h"
#include "game/ModelNodeDraw.h"
#include "game/ScaleMtx44Rows3.h"
#include "game/TransposeMtx44InPlace.h"
#include "game/TevSlotOption.h"
#include "game/Actor.h"
#include "game/PsVec.h"
#include "game/DolphinRuntimeState.h"
#include "game/Scene.h"
#include "game/ShapeRecord.h"
#include "game/DrawPrimitiveStreams.h"
#include "game/CameraMatrices.h"
#include "game/DrawShapePrimitive.h"
#include "game/InitDrawItemRecord.h"
#include "game/MtxRowConcat.h"
#include "game/ClassifyAabbCorners.h"
#include "game/DepthSortedDrawList.h"
#include "game/TransformPoints.h"
#include "game/KeroVM.h"
#include "game/SfxEmitters.h"
#include "game/Mtx44Identity.h"
#include "game/TrigPoly.h"
#include "game/BonusBubbleExtraData.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "perlin/noise.h"
#include "dolphin/gx/GXEnum.h"
#include "dolphin/gx/GXGeometry.h"
#include "dolphin/gx/GXVert.h"
#include "game/RenderSlotExtraData.h"
#include "game/ActorEvent.h"
#include "game/ActorShape.h"
#include "game/VertexFormats.h"
#include "game/SfxIds.h"

Mtx44 g_rotatingTexMtx;

f32 g_texMtxRotateTime;


Vec g_billboardGlyphPositions[8] ATTRIBUTE_ALIGN(32) = {
    {-0.3753903f, 0.013258249f, 0.0f},
    {-0.13674176f, -0.22539029f, 0.0f},
    {-0.16325825f, 0.22539029f, 0.0f},
    {0.07539028f, -0.013258249f, 0.0f},
    {0.0f, 0.16875f, 0.0f},
    {0.0f, -0.16875f, 0.0f},
    {0.3f, 0.16875f, 0.0f},
    {0.3f, -0.16875f, 0.0f},
};


Vec g_billboardTwoDigitPositions[8] ATTRIBUTE_ALIGN(32) = {
    {-0.45f, 0.16875f, 0.0f},
    {-0.45f, -0.16875f, 0.0f},
    {-0.15f, 0.16875f, 0.0f},
    {-0.15f, -0.16875f, 0.0f},
    {0.15f, 0.16875f, 0.0f},
    {0.15f, -0.16875f, 0.0f},
    {0.45f, 0.16875f, 0.0f},
    {0.45f, -0.16875f, 0.0f},
};


Vec g_billboardThreeDigitPositions[10] ATTRIBUTE_ALIGN(32) = {
    {-0.45f, 0.16875f, 0.0f},
    {-0.45f, -0.16875f, 0.0f},
    {-0.225f, 0.16875f, 0.0f},
    {-0.225f, -0.16875f, 0.0f},
    {0.0f, 0.16875f, 0.0f},
    {0.0f, -0.16875f, 0.0f},
    {0.225f, 0.16875f, 0.0f},
    {0.225f, -0.16875f, 0.0f},
    {0.45f, 0.16875f, 0.0f},
    {0.45f, -0.16875f, 0.0f},
};


u8 g_billboardQuadVertices[4][4] = {
    {0, 2, 3, 1},
    {2, 4, 5, 3},
    {4, 6, 7, 5},
    {6, 8, 9, 7},
};


GlyphUVRect g_billboardGlyphs[12] = {
    {0x1000, 0x2924, 0x2000, 0x3DB6},
    {0, 0, 0x1000, 0x1492},
    {0x1000, 0, 0x2000, 0x1492},
    {0x2000, 0, 0x3000, 0x1492},
    {0x3000, 0, 0x4000, 0x1492},
    {0, 0x1492, 0x1000, 0x2924},
    {0x1000, 0x1492, 0x2000, 0x2924},
    {0x2000, 0x1492, 0x3000, 0x2924},
    {0x3000, 0x1492, 0x4000, 0x2924},
    {0, 0x2924, 0x1000, 0x3DB6},
    {0x3000, 0x2924, 0x4000, 0x3DB6},
    {0x2000, 0x2924, 0x3000, 0x3DB6},
};


Vec g_billboardTwoDigitPositionsSmall[8] ATTRIBUTE_ALIGN(32) = {
    {-0.315f, 0.118125f, 0.0f},
    {-0.315f, -0.118125f, 0.0f},
    {-0.105000004f, 0.118125f, 0.0f},
    {-0.105000004f, -0.118125f, 0.0f},
    {0.105000004f, 0.118125f, 0.0f},
    {0.105000004f, -0.118125f, 0.0f},
    {0.315f, 0.118125f, 0.0f},
    {0.315f, -0.118125f, 0.0f},
};


Vec g_billboardThreeDigitPositionsSmall[10] ATTRIBUTE_ALIGN(32) = {
    {-0.315f, 0.118125f, 0.0f},
    {-0.315f, -0.118125f, 0.0f},
    {-0.1575f, 0.118125f, 0.0f},
    {-0.1575f, -0.118125f, 0.0f},
    {0.0f, 0.118125f, 0.0f},
    {0.0f, -0.118125f, 0.0f},
    {0.1575f, 0.118125f, 0.0f},
    {0.1575f, -0.118125f, 0.0f},
    {0.315f, 0.118125f, 0.0f},
    {0.315f, -0.118125f, 0.0f},
};


/* The level's number textures: the glyph sheet for positive numbers and
 * the one for negative numbers. */
#define LEVEL_NUMBER_TEXTURE(index) (g_levelData->textures[3 + (index)])

/* Binds `texture` and sets up blended, unlit drawing of position-indexed,
 * directly textured glyph quads. */
/* A plain (not 16-byte aligned) matrix, copied word by word. */
typedef struct BillboardMtx {
    Mtx44 m;
} BillboardMtx;

static inline void BeginBillboardNumber(s32 texture) {
    BindTexture(texture);
    SetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 2);
    SetSlotOption(0, SLOT_OPTION_REMAP_COLOR_TEXC_TEXA, 2);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, TRUE);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, GX_BL_SRCALPHA);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, GX_BL_INVSRCALPHA);
    SetTevOrder(0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    ClearVtxDesc(GX_VTXFMT0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_INDEX8, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    FlushChannelState();
}

/* One glyph quad: the positions `quad` indexes, textured with `rect`. */
static inline void DrawGlyphQuad(u8 *quad, GlyphUVRect *rect) {
    GXPosition1x8(quad[0]);
    GXTexCoord2s16(rect->u0, rect->v0);
    GXPosition1x8(quad[1]);
    GXTexCoord2s16(rect->u1, rect->v0);
    GXPosition1x8(quad[2]);
    GXTexCoord2s16(rect->u1, rect->v1);
    GXPosition1x8(quad[3]);
    GXTexCoord2s16(rect->u0, rect->v1);
}

/**
 * @note Address: 0x80062804
 * @note Size: 0xA8
 * @note Match: 100%
 *
 * Fills a new bonus bubble's extra data: random points (0 to 70 in tens),
 * the position and scale it wobbles around, waiting state; then gives the
 * node draw kind 9, flags 0x10200020 and the callback ApplySharedTexMtxTexGen.
 */
void InitBonusBubble(Actor *node) {
    BonusBubbleExtraData *extra = (BonusBubbleExtraData *) node->extraData;

    extra->points = (MTRandomSmall() & 7) * 10;
    extra->base = node->pos;
    extra->scaleBase = node->scale;
    extra->state = BONUS_BUBBLE_WAITING;
    node->drawKind = 9;
    node->flags |= ACTOR_FLAG_SCALED | ACTOR_FLAG_NOT_WALL | ACTOR_FLAG_ARRAY_TABLE;
    node->callback = ApplySharedTexMtxTexGen;
}

/**
 * @note Address: 0x800627BC
 * @note Size: 0x48
 * @note Match: 100%
 *
 * Brings a popped bonus bubble back (waiting, visible and solid again),
 * unless it is a one-shot bubble that has been popped (mode 0x30).
 */
void ResetBonusBubble(Actor *actor) {
    BonusBubbleExtraData *extra = (BonusBubbleExtraData *) actor->extraData;

    if ((extra->mode & BONUS_BUBBLE_MODE_ONE_SHOT_HIT) != BONUS_BUBBLE_MODE_ONE_SHOT_HIT) {
        extra->state = BONUS_BUBBLE_WAITING;
        extra->timer = 0.0f;
        actor->flags &= ~(ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
        actor->flags |= ACTOR_FLAG_SOLID;
    }
}

/**
 * @note Address: 0x800627B0
 * @note Size: 0xC
 * @note Match: 100%
 *
 * Sets what the bonus bubble awards (OpSetBonusBubblePoints).
 */
void SetBonusBubblePoints(Actor *actor, s32 value) {
    BonusBubbleExtraData *extra = (BonusBubbleExtraData *) actor->extraData;
    extra->points = value;
}

/**
 * @note Address: 0x8006279C
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Whether the bonus bubble is still waiting to be popped.
 */
BOOL IsBonusBubbleUnpopped(Actor *actor) {
    BonusBubbleExtraData *extra = (BonusBubbleExtraData *) actor->extraData;
    return extra->state == BONUS_BUBBLE_WAITING;
}

/**
 * @note Address: 0x800624E0
 * @note Size: 0x2BC
 * @note Match: 100%
 *
 * The tick of a bonus bubble. While it waits (state 0) it wobbles: unless
 * mode bit 8 is set the position, and always the scale, follow noise2 of the
 * start values and the running time. While the actor has flag 0x80000 a
 * flicker runs, and in each even half of it a new random angle is picked. An
 * event bubble (code 0x42)
 * also fires its event (-1) once the level player, in state 0x13, comes
 * within its radius, but only if the player is hurt (bit 1 of its record) or
 * the level asks for sub-state 0xD. State 1 counts `timer` to 1 and then
 * hides it (state 2): the pop takes a second.
 */
void TickBonusBubble(Scene *scene, Actor *actor) {
    Actor *player;
    BonusBubbleExtraData *extra = (BonusBubbleExtraData *) actor->extraData;

    player = g_levelData->player;
    switch (extra->state) {
    case BONUS_BUBBLE_WAITING:
        if (!(extra->mode & BONUS_BUBBLE_MODE_STILL)) {
            actor->pos.x = 0.1f * noise2(extra->base.x, scene->elapsedTime) + extra->base.x;
            actor->pos.y = 0.1f * noise2(extra->base.y, scene->elapsedTime) + extra->base.y;
            actor->pos.z = 0.1f * noise2(extra->base.z, scene->elapsedTime) + extra->base.z;
        }
        actor->scale.x = 0.1f * noise2(extra->base.x, 2.0f * scene->elapsedTime) + extra->scaleBase.x;
        actor->scale.y = 0.1f * noise2(extra->base.y, 2.0f * scene->elapsedTime) + extra->scaleBase.y;
        actor->scale.z = 0.1f * noise2(extra->base.z, 2.0f * scene->elapsedTime) + extra->scaleBase.z;
        if (actor->flags & ACTOR_FLAG_FLICKER) {
            s32 half;

            extra->flickerTime += scene->frameDt;
            SplitFloatToInt(&half, 2.5f * extra->flickerTime);
            if (!(half & 1)) {
                if (!(extra->bits & BONUS_BUBBLE_BITS_FLICKER_ODD)) {
                    extra->flickerAngle = 3.1415927f * MTRandomFloat();
                }
                extra->bits |= BONUS_BUBBLE_BITS_FLICKER_ODD;
            } else {
                extra->bits &= ~BONUS_BUBBLE_BITS_FLICKER_ODD;
            }
        } else {
            extra->bits &= ~BONUS_BUBBLE_BITS_FLICKER_ODD;
            extra->flickerTime = 0.0f;
        }
        if (actor->subtype == ACTOR_CODE_EVENT_BONUS_BUBBLE && player != NULL && ((RenderSlotExtraData *) player->extraData)->pose == MOVEMENT_POSE_SWING_ROTATE) {
            LevelData *level = g_levelData;
            s32 event;

            if (!(level->playerStates[level->activePlayer].preset.abilityFlags & ABILITY_FLAG_SCUBA_EVENTS)) {
                if (level->flags & LEVEL_FLAG_ITEM_HIDDEN) {
                    event = -1;
                } else {
                    event = level->activeItem;
                }
                if (event != ITEM_SCUBA_FROG) {
                    break;
                }
            }
            {
                f32 radius = actor->extentMax.z * actor->scale.z;
                f32 term;
                f32 dz = actor->pos.z;
                f32 dx = actor->pos.x;

                term = player->pos.z;
                dz -= term;
                dx -= player->pos.x;
                dx *= dx;
                dx += dz * dz;
                term = radius;
                term *= radius;
                if (dx < term && (actor->flags & ACTOR_FLAG_HAS_EVENT)) {
                    StartKeroEvent(g_scene->vm, actor->eventIndex, (s32) actor, -1);
                }
            }
        }
        break;
    case BONUS_BUBBLE_POPPING:
        extra->timer += scene->frameDt;
        if (extra->timer > 1.0f) {
            extra->state = BONUS_BUBBLE_GONE;
            actor->flags |= (ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
        }
        break;
    }
}

/**
 * @note Address: 0x80062460
 * @note Size: 0x80
 * @note Match: 100%
 *
 * Called once per frame from UpdateLevelState: rebuilds g_rotatingTexMtx as a
 * Z rotation by 0.2 * g_scene->elapsedTime.
 */
void UpdateRotatingTexMatrix(void) {
    f32 sinV;
    f32 cosV;

    Mtx44Identity(g_rotatingTexMtx);
    SinCosPoly(&sinV, &cosV, 0.2f * g_scene->elapsedTime);

    g_rotatingTexMtx[0][0] = cosV;
    g_rotatingTexMtx[0][1] = sinV;
    g_rotatingTexMtx[1][0] = -sinV;
    g_rotatingTexMtx[1][1] = cosV;
    g_rotatingTexMtx[2][1] = (g_rotatingTexMtx[2][0] = 0.5f);

    g_texMtxRotateTime = g_scene->elapsedTime;
}

/**
 * @note Address: 0x80062350
 * @note Size: 0x110
 * @note Match: 100%
 *
 * Pops a bonus bubble that is still waiting. A multiplier bubble raises the
 * level's combo to (combo + 1) * points - 1 (at most 3) and scores nothing;
 * any other bubble scores points * (combo + 1). The score goes to the
 * bubble's event, then the bubble stops being solid, is marked hit (mode
 * 0x20), plays SFX_BONUS_BUBBLE_HIT and starts popping (state 1).
 */
s32 HitBonusBubble(Actor *target, Actor *mover, Vec *moverPos) {
    BonusBubbleExtraData *sub = (BonusBubbleExtraData *) target->extraData;

    if (sub->state == BONUS_BUBBLE_WAITING) {
        s32 leftover;

        if (sub->multiplier) {
            s16 stride = sub->points;
            u8 counter = g_levelData->combo;

            counter = ((counter + 1) * stride - 1);
            g_levelData->combo = counter;

            if (g_levelData->combo >= 4) {
                g_levelData->combo = 3;
            }

            leftover = 0;
        } else {
            u8 counter = g_levelData->combo;

            if (counter != 0) {
                s16 stride = sub->points;
                sub->points = (stride * (counter + 1));
            }

            leftover = sub->points;
        }

        target->flags &= ~ACTOR_FLAG_SOLID;

        StartActorEvent(target, leftover);

        sub->mode |= BONUS_BUBBLE_MODE_HIT;

        PlaySfxAtPositionB(SFX_BONUS_BUBBLE_HIT, &target->pos, 50.0f);

        sub->state = BONUS_BUBBLE_POPPING;
        sub->timer = 0.0f;
    }

    return 0;
}

/**
 * @note Address: 0x80062300
 * @note Size: 0x50
 * @note Match: 100%
 *
 * Calls SetChannelMtx(RS_MTX_TEX_FIRST, g_rotatingTexMtx) (whatever that shared matrix
 * currently holds), marks texture slot 0 in g_renderState.texMtxSlotMask
 * (so the matrix is put back to identity later), and calls SetTexCoordGenMtx(0, 0x1e). Always returns 1. No direct caller is
 * known.
 */
BOOL ApplySharedTexMtxTexGen(Actor *node, void *item) {
    SetChannelMtx(RS_MTX_TEX_FIRST, g_rotatingTexMtx);

    g_renderState.texMtxSlotMask |= 1;

    SetTexCoordGenMtx(0, 0x1e);

    return 1;
}

/**
 * @note Address: 0x80062174
 * @note Size: 0x18C
 * @note Match: 100%
 *
 * Unless level flag 0x800 is set, and only when `node`'s box is at least
 * partly in view: queues the first primitive of `node`'s shape for depth
 * sorting by the view depth of its box centre, then loads a model matrix
 * that keeps the view's rotation undone (so the node faces the camera),
 * scaled by the node's scale and placed at its position, and draws the
 * node's extra data through DrawBillboardNumber.
 */
void DrawBillboardNode(SceneView *view, Actor *node, ShapeTable *table) {
    ShapePrimitive *prim = &table->entries[node->shapeIndex].shape->firstPrimitive;
    Vec center;
    AlignedMtx44 mtx;
    Vec corners[8];

    if (g_levelData->flags & LEVEL_FLAG_FORCE_ADVANCE) {
        return;
    }
    BuildNodeLocalToWorldMtx(view->modelMtx.m, node);
    ConcatMtx44(view->modelViewMtx.m, view->modelMtx.m, view->viewMtx);
    BuildAabbCorners(corners, &node->extentMin, &node->extentMax, view->modelMtx.m);
    switch (ClassifyAabbCorners(corners, 6, view->planes)) {
    case 0:
    case 1:
        MidpointVec(&center, &prim->min, &prim->max);
        TransformPoint(&center, &center, view->modelViewMtx.m);
        AddDepthSortedDrawNoVertices(view->drawStream, center.z, node, prim);
        GetChannelMtx(1, mtx.m);
        mtx.m[3][0] = 0.0f;
        mtx.m[3][1] = 0.0f;
        mtx.m[3][2] = 0.0f;
        TransposeMtx44InPlace(mtx.m);
        if (node->flags & ACTOR_FLAG_SCALED) {
            ScaleMtx44Rows3(mtx.m, &node->scale);
        }
        mtx.m[3][0] = node->pos.x;
        mtx.m[3][1] = node->pos.y;
        mtx.m[3][2] = node->pos.z;
        SetChannelMtxMirrored(RS_MTX_MODEL, mtx.m, node->flags & ACTOR_FLAG_SCALED);
        DrawBillboardNumber(node->extraData);
        SetRenderOption(RENDER_OPTION_NOP_8F, 0);
        break;
    }
}

/**
 * @note Address: 0x80062008
 * @note Size: 0x16C
 * @note Match: 100%
 *
 * Draw callback of a bonus bubble: loads the node's model matrix (position, plus its scale when it has one) and, unless
 * its `state` is 1, draws it through DrawShapePrimitiveSeparateUvs. When
 * node flag 0x80000 is set, render slot 47 exists and bit 0 of `bits` is
 * set, also draws that slot's shape once more turned by `flickerAngle`
 * about Z.
 */
void DrawBonusBubble(Actor *node, void *item) {
    BonusBubbleExtraData *extra = (BonusBubbleExtraData *) ((Actor *) node)->extraData;
    AlignedMtx44 mtx;
    AlignedMtx44 roll;
    ShapeRecord *shape;
    Actor *slot;

    GetChannelMtx(1, mtx.m);
    mtx.m[3][0] = 0.0f;
    mtx.m[3][1] = 0.0f;
    mtx.m[3][2] = 0.0f;
    TransposeMtx44InPlace(mtx.m);
    if (node->flags & ACTOR_FLAG_SCALED) {
        ScaleMtx44Rows3(mtx.m, &node->scale);
    }
    mtx.m[3][0] = node->pos.x;
    mtx.m[3][1] = node->pos.y;
    mtx.m[3][2] = node->pos.z;
    SetChannelMtxMirrored(RS_MTX_MODEL, mtx.m, node->flags & ACTOR_FLAG_SCALED);
    if (extra->state != BONUS_BUBBLE_POPPING) {
        DrawShapePrimitiveSeparateUvs(node, item);
        if (node->flags & ACTOR_FLAG_FLICKER) {
            slot = g_actorTable[47];
            if (slot != NULL && (extra->bits & BONUS_BUBBLE_BITS_FLICKER_ODD)) {
                shape = GetActorShape(slot);
                GetTextureCacheSlot(g_renderState.texBindingCache, shape->firstPrimitive.textureId);
                RotZToMtx44(roll.m, extra->flickerAngle);
                ConcatMtx44(roll.m, roll.m, mtx.m);
                SetChannelMtxMirrored(RS_MTX_MODEL, roll.m, node->flags & ACTOR_FLAG_SCALED);
                DrawShapePrimitive(slot, &shape->firstPrimitive);
            }
        }
    }
}

/**
 * @note Address: 0x80061DAC
 * @note Size: 0x25C
 * @note Match: 100%
 *
 * Draws the shape primitive `item` of `node` with separate texture
 * coordinate arrays and no vertex colors (the layout of DrawShapePrimitive's
 * SHAPE_PRIMITIVE_SEPARATE_UVS branch), textured through the rotating
 * texture matrix (channel 6). When the camera is within 100.0f of the
 * node, first draws the back faces (front-face culling), then draws the
 * front faces.
 */
void DrawShapePrimitiveSeparateUvs(Actor *node, void *item) {
    ShapePrimitive *prim;
    u8 *uv;
    s32 stride;
    u16 *stream;
    s32 uvSetCount;
    s32 i;
    u8 *vertices;
    s32 triangleCount;
    s32 quadCount;
    void *next;

    prim = item;
    BindTexture(prim->textureId);
    SetChannelMtx(RS_MTX_TEX_FIRST, g_rotatingTexMtx);
    g_renderState.texMtxSlotMask |= 1;
    SetTexCoordGenMtx(0, GX_TEXMTX0);
    vertices = (u8 *) prim->vertices;
    uvSetCount = prim->uvSetCount;
    uv = vertices + prim->vertexCount * 0x14;
    SetIndexedPosNrmVtxFormat();
    GXSetArray(GX_VA_POS, vertices, 0x14);
    GXSetArray(GX_VA_NRM, vertices + 0xC, 0x14);
    stride = uvSetCount << 2;
    stream = (u16 *) (uv + prim->uvCount * uvSetCount * 4);
    for (i = 0; i < uvSetCount; i++) {
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0 + i, GX_INDEX16, GX_TEX_ST, GX_S16, 10);
        GXSetArray(i + GX_VA_TEX0, uv, stride);
        uv += 4;
    }
    triangleCount = *stream++;
    quadCount = *stream++;
    if (100.0f > SquareDistVec(&g_scene->activeView->camera.eye, &((Actor *) node)->pos)) {
        SetRenderOption(RENDER_OPTION_CULL_MODE, GX_CULL_FRONT);
        FlushChannelState();
        next = stream;
        if (triangleCount > 0) {
            next = g_triangleDrawFns[18 + uvSetCount](GX_VTXFMT0, triangleCount, stream);
        }
        if (quadCount > 0) {
            g_quadDrawFns[18 + uvSetCount](GX_VTXFMT0, quadCount, next);
        }
        SetRenderOption(RENDER_OPTION_CULL_MODE, GX_CULL_BACK);
    }
    FlushChannelState();
    if (triangleCount > 0) {
        stream = g_triangleDrawFns[18 + uvSetCount](GX_VTXFMT0, triangleCount, stream);
    }
    if (quadCount > 0) {
        g_quadDrawFns[18 + uvSetCount](GX_VTXFMT0, quadCount, stream);
    }
}

/**
 * @note Address: 0x800619FC
 * @note Size: 0x3B0
 * @note Match: 100%
 *
 * Draw callback of a billboard number node's queued primitive (queued by
 * DrawBillboardNode): sets the channel matrix to face the camera (or, with
 * BILLBOARD_NUMBER_WORLD_ORIENTED, to the node's own transform), then draws
 * the number by its mode. With no mode bit it is DrawBillboardNumber. With
 * BILLBOARD_NUMBER_FADED it is the value faded by `*number->alpha`, drawn at
 * the node (after a second camera-facing matrix when WORLD_ORIENTED is also
 * set). With BILLBOARD_NUMBER_SMALL_ABOVE it is the value in the small rows,
 * fully opaque, a quarter of the node's height above it. Afterwards the
 * node's own matrix is put back if it was WORLD_ORIENTED, and unless
 * `number->hidden` is set the node's shape primitive is drawn with culling
 * set to the back faces.
 */
void DrawBillboardNodePrimitive(Actor *node, void *item) {
    AlignedMtx44 mtx3;
    AlignedMtx44 worldMtx;
    AlignedMtx44 camMtx;
    AlignedMtx44 mtx;
    BillboardMtx mtx2;
    BillboardNumber *number = (BillboardNumber *) node->extraData;
    s32 mode;

    GetChannelMtx(1, camMtx.m);
    if (number->flags >> 1 & 4) {
        BuildNodeLocalToWorldMtx(worldMtx.m, node);
        mtx = worldMtx;
    } else {
        mtx = camMtx;
        mtx.m[3][2] = mtx.m[3][1] = mtx.m[3][0] = 0.0f;
        TransposeMtx44InPlace(mtx.m);
        if (node->flags & ACTOR_FLAG_SCALED) {
            ScaleMtx44Rows3(mtx.m, &node->scale);
        }
        mtx.m[3][0] = node->pos.x;
        mtx.m[3][1] = node->pos.y;
        mtx.m[3][2] = node->pos.z;
    }
    SetChannelMtxMirrored(RS_MTX_MODEL, mtx.m, node->flags & ACTOR_FLAG_SCALED);

    mode = number->flags >> 1 & 0x7F; /* the BILLBOARD_NUMBER_ flags past GLYPH, shifted down: 1 SMALL_ABOVE, 2 FADED, 4 WORLD_ORIENTED */
    if (mode == 0) {
        DrawBillboardNumber(number);
    } else if (mode & 2) {
        if (mode & 4) {
            mtx2 = *(BillboardMtx *) &camMtx;
            mtx2.m[3][2] = mtx2.m[3][1] = mtx2.m[3][0] = 0.0f;
            TransposeMtx44InPlace(mtx2.m);
            if (node->flags & ACTOR_FLAG_SCALED) {
                ScaleMtx44Rows3(mtx2.m, &node->scale);
            }
            mtx2.m[3][0] = node->pos.x;
            mtx2.m[3][1] = node->pos.y;
            mtx2.m[3][2] = node->pos.z;
            SetChannelMtxMirrored(RS_MTX_MODEL, mtx2.m, node->flags & ACTOR_FLAG_SCALED);
        }
        DrawBillboardNumberFaded(number->value, FALSE, *number->alpha);
    } else if (mode & 1) {
        mtx3 = camMtx;
        mtx3.m[3][2] = mtx3.m[3][1] = mtx3.m[3][0] = 0.0f;
        TransposeMtx44InPlace(mtx3.m);
        if (node->flags & ACTOR_FLAG_SCALED) {
            ScaleMtx44Rows3(mtx3.m, &node->scale);
        }
        mtx3.m[3][0] = node->pos.x;
        mtx3.m[3][1] = 0.25f * node->scale.y + node->pos.y;
        mtx3.m[3][2] = node->pos.z;
        SetChannelMtxMirrored(RS_MTX_MODEL, mtx3.m, node->flags & ACTOR_FLAG_SCALED);
        DrawBillboardNumberFaded(number->value, TRUE, 1.0f);
    }

    if (number->flags >> 1 & 4) {
        BuildNodeLocalToWorldMtx(worldMtx.m, node);
        mtx = worldMtx;
    }
    SetChannelMtxMirrored(RS_MTX_MODEL, mtx.m, node->flags & ACTOR_FLAG_SCALED);
    if (number->hidden == 0) {
        SetRenderOption(RENDER_OPTION_CULL_MODE, GX_CULL_BACK);
        DrawShapePrimitiveSeparateUvs(node, item);
    }
}

/**
 * @note Address: 0x80061338
 * @note Size: 0x6C4
 * @note Match: 100%
 *
 * Draws a billboard number node's value as glyph quads. With
 * BILLBOARD_NUMBER_GLYPH it is a single glyph after a tilted plus sign (a
 * times sign). Otherwise it is the value's sign followed by two digits (up
 * to 99) or three, from the level's positive or negative number texture.
 */
void DrawBillboardNumber(BillboardNumber *number) {
    GlyphUVRect *rects[4];
    s16 value;
    s32 absValue;
    s32 i;

    if (number->flags & BILLBOARD_NUMBER_GLYPH) {
        BeginBillboardNumber(LEVEL_NUMBER_TEXTURE(0).boundIndex);
        rects[0] = &g_billboardGlyphs[BILLBOARD_GLYPH_PLUS];
        rects[1] = &g_billboardGlyphs[number->value];
        GXSetArray(GX_VA_POS, g_billboardGlyphPositions, sizeof(Vec));
        GXBegin(GX_QUADS, GX_VTXFMT0, 8);
        for (i = 0; i < 2; i++) {
            GlyphUVRect *rect = rects[i];
            u8 *quad = g_billboardQuadVertices[i * 2];

            DrawGlyphQuad(quad, rect);
        }
        GXEnd();
        return;
    }

    value = number->value;
    absValue = value;
    if (absValue < 0) {
        absValue = -absValue;
    }
    if (absValue < 100) {
        if (value >= 0) {
            BeginBillboardNumber(LEVEL_NUMBER_TEXTURE(0).boundIndex);
            rects[0] = &g_billboardGlyphs[BILLBOARD_GLYPH_PLUS];
        } else {
            BeginBillboardNumber(LEVEL_NUMBER_TEXTURE(1).boundIndex);
            rects[0] = &g_billboardGlyphs[BILLBOARD_GLYPH_MINUS];
        }
        rects[1] = &g_billboardGlyphs[absValue / 10];
        rects[2] = &g_billboardGlyphs[absValue % 10];
        GXSetArray(GX_VA_POS, g_billboardTwoDigitPositions, sizeof(Vec));
        GXBegin(GX_QUADS, GX_VTXFMT0, 12);
        for (i = 0; i < 3; i++) {
            GlyphUVRect *rect = rects[i];
            u8 *quad = g_billboardQuadVertices[i];

            DrawGlyphQuad(quad, rect);
        }
        GXEnd();
        return;
    }

    if (value >= 0) {
        BeginBillboardNumber(LEVEL_NUMBER_TEXTURE(0).boundIndex);
        rects[0] = &g_billboardGlyphs[BILLBOARD_GLYPH_PLUS];
    } else {
        BeginBillboardNumber(LEVEL_NUMBER_TEXTURE(1).boundIndex);
        rects[0] = &g_billboardGlyphs[BILLBOARD_GLYPH_MINUS];
    }
    rects[1] = &g_billboardGlyphs[absValue / 100];
    absValue %= 100;
    rects[2] = &g_billboardGlyphs[absValue / 10];
    rects[3] = &g_billboardGlyphs[absValue % 10];
    GXSetArray(GX_VA_POS, g_billboardThreeDigitPositions, sizeof(Vec));
    GXBegin(GX_QUADS, GX_VTXFMT0, 16);
    for (i = 0; i < 4; i++) {
        GlyphUVRect *rect = rects[i];
        u8 *quad = g_billboardQuadVertices[i];

        DrawGlyphQuad(quad, rect);
    }
    GXEnd();
}

/**
 * @note Address: 0x80060F38
 * @note Size: 0x400
 * @note Match: 100%
 *
 * Draws `value` (a sign and two digits below 100, else a sign and three) as
 * glyph quads from the level's positive number texture, faded by `alpha`
 * (clamped to 0 to 1 and fed to the texture stage's constant colour). With
 * `small` it uses the rows at 0.7 scale. A negative value under 100 takes its
 * sign from glyph 21, which is past the 12 glyphs of the table (it reads
 * the small position rows there), so only non-negative values are ever drawn
 * that way.
 */
void DrawBillboardNumberFaded(s32 value, BOOL small, f32 alpha) {
    GlyphUVRect *rects[4];
    s32 i;

    BindTexture(LEVEL_NUMBER_TEXTURE(0).boundIndex);
    SetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 2);
    SetSlotOption(0, SLOT_OPTION_REMAP_COLOR_TEXC_TEXA, 2);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, TRUE);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, GX_BL_SRCALPHA);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, GX_BL_INVSRCALPHA);
    SetTevOrder(0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    ClearVtxDesc(GX_VTXFMT0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_INDEX8, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    if (alpha > 1.0f) {
        alpha = 1.0f;
    } else if (alpha < 0.0f) {
        alpha = 0.0f;
    }
    SetRenderOption(RENDER_OPTION_TEV_COLOR0_ALIAS, (u8) (s32) (255.0f * alpha));
    SetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 4);
    SetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_TEXA, 3);
    SetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_APREV, 2);
    FlushChannelState();

    if (value < 100) {
        if (value >= 0) {
            rects[0] = &g_billboardGlyphs[BILLBOARD_GLYPH_PLUS];
        } else {
            rects[0] = &g_billboardGlyphs[21];
        }
        rects[1] = &g_billboardGlyphs[value / 10];
        rects[2] = &g_billboardGlyphs[value % 10];
        if (small) {
            GXSetArray(GX_VA_POS, g_billboardTwoDigitPositionsSmall, sizeof(Vec));
        } else {
            GXSetArray(GX_VA_POS, g_billboardTwoDigitPositions, sizeof(Vec));
        }
        GXBegin(GX_QUADS, GX_VTXFMT0, 12);
        for (i = 0; i < 3; i++) {
            GlyphUVRect *rect = rects[i];
            u8 *quad = g_billboardQuadVertices[i];

            DrawGlyphQuad(quad, rect);
        }
        GXEnd();
        return;
    }

    if (value >= 0) {
        rects[0] = &g_billboardGlyphs[BILLBOARD_GLYPH_PLUS];
    } else {
        rects[0] = &g_billboardGlyphs[BILLBOARD_GLYPH_MINUS];
    }
    rects[1] = &g_billboardGlyphs[value / 100];
    {
        s32 rem = value % 100;

        rects[2] = &g_billboardGlyphs[rem / 10];
        rects[3] = &g_billboardGlyphs[rem % 10];
    }
    if (small) {
        GXSetArray(GX_VA_POS, g_billboardThreeDigitPositionsSmall, sizeof(Vec));
    } else {
        GXSetArray(GX_VA_POS, g_billboardThreeDigitPositions, sizeof(Vec));
    }
    GXBegin(GX_QUADS, GX_VTXFMT0, 16);
    for (i = 0; i < 4; i++) {
        GlyphUVRect *rect = rects[i];
        u8 *quad = g_billboardQuadVertices[i];

        DrawGlyphQuad(quad, rect);
    }
    GXEnd();
}
