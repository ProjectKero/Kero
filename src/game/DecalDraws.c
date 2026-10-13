#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/BlizzardMonster.h"
#include <dolphin/gx.h>
#include "game/DecalDraws.h"
#include "game/RenderPipeline.h"
#include "game/IndexedElementArray.h"
#include "game/Message.h"
#include "game/OctreeCollision.h"
#include "game/DolphinRuntimeState.h"
#include "game/PsVec.h"
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/NowLoadingState.h"
#include "game/Scene.h"
#include <dolphin/mtx.h>
#include "game/Mtx44Identity.h"
#include "game/game.h"
#include "game/main.h"
#include "game/TevSlotOption.h"
#include "game/InitDrawItemRecord.h"
#include "game/RenderPipelineState.h"
#include "game/Vec3Math.h"
#include "game/AlignedVec4.h"
#include "game/MarkerVertex.h"

/* Sends one decal vertex: its position, its normal, and a texture
 * coordinate projected straight down onto the decal's square. */
static inline void SendDecalVertex(ClipVertex *v, OctreeDecal *decal, f32 uvScale) {
    Vec d;
    f32 half = 0.5f;

    GXPosition3f32(v->pos.x, v->pos.y, v->pos.z);
    GXNormal3s16(v->normal.x, v->normal.y, v->normal.z);
    SubVec(&d, &v->pos, &decal->pos);
    GXTexCoord2f32(d.x * uvScale + half, -d.z * uvScale + half);
}

/* Sends one `count`-vertex face of ClipVertex records as a `prim`
 * primitive with SendMarkerVertex; returns the record after the face. */
static inline s32 *SendMarkerFace(s32 *cursor, GXPrimitive prim, s32 count, Vec *center, Vec *side, Vec *across, f32 step) {
    s32 j;

    GXBegin(prim, GX_VTXFMT7, count);
    for (j = 0; j < count; j++) {
        SendMarkerVertex((ClipVertex *) cursor, center, side, across, step);
        cursor += sizeof(ClipVertex) / sizeof(s32);
    }
    GXEnd();
    return cursor;
}

/**
 * @note Address: 0x8004E574
 * @note Size: 0x51C
 * @note Match: 99.72% (fuzzy) 17 (objcmp) 17 (rawdiff)
 *
 * Draws Champion mode's landing marker: the trail texture projected onto
 * the level geometry around `landing`.
 *
 * Builds the marker's frame from the shot: `right` is the horizontal
 * from->landing direction with its component along `normal` removed
 * (normalized), and `up` is normal x right (`up` first holds the removed
 * component as scratch). Six planes bound the marker's box: -right, -up,
 * right, up, -normal and normal, each at distance `scale` from `landing`.
 * SetGqr6AndCullOctree collects the level faces inside them into `trail`.
 *
 * If that produced any faces: sets up the render state (identity channel
 * matrix, the trail texture's cache slot tinted with `packed`, vertex format
 * 7) and streams the faces as DrawActorMarkerGeometry does: each record is
 * a vertex count (3 or 4; anything else is skipped) and that many
 * ClipVertex records, sent with SendMarkerVertex centred on `landing` with
 * `right`/`up` as the texture axes. Finishes with
 * SetRenderOption(RENDER_OPTION_DEPTH_BIAS, 0).
 *
 * NonMatching: retail keeps each face's vertex pointer in its own saved
 * register (copied from the cursor and back) where ours shares one, and
 * the projection's two scaled pairs take f0/f1 the other way round.
 */
void DrawChampionTrailMarkerDecal(IndexedElementArray *trail, Vec *from, Vec *landing, Vec *normal, s32 packed, f32 scale) {
    Plane planes[6];
    Vec right;
    Vec up;
    s32 count;

    SubVecXZ(&right, landing, from);
    RejectVecByNormal(&right, &up, &right, normal);
    NormalizeVec3(&right);
    CrossVec(normal, &right, &up);

    planes[0].normal.x = -right.x;
    planes[0].normal.y = -right.y;
    planes[0].normal.z = -right.z;
    planes[1].normal.x = -up.x;
    planes[1].normal.y = -up.y;
    planes[1].normal.z = -up.z;
    planes[2].normal.x = right.x;
    planes[2].normal.y = right.y;
    planes[2].normal.z = right.z;
    planes[3].normal.x = up.x;
    planes[3].normal.y = up.y;
    planes[3].normal.z = up.z;
    planes[4].normal.x = -normal->x;
    planes[4].normal.y = -normal->y;
    planes[4].normal.z = -normal->z;
    planes[5].normal = *normal;
    planes[0].d = scale - DotVec(&planes[0].normal, landing);
    planes[1].d = scale - DotVec(&planes[1].normal, landing);
    planes[2].d = scale - DotVec(&planes[2].normal, landing);
    planes[3].d = scale - DotVec(&planes[3].normal, landing);
    planes[4].d = scale - DotVec(&planes[4].normal, landing);
    planes[5].d = scale - DotVec(&planes[5].normal, landing);

    SetGqr6AndCullOctree(g_scene->octree, 6, planes, trail);

    count = trail->count;
    if (count > 0) {
        s32 *cursor = (s32 *) trail->data;
        Mtx44 mtx;
        f32 step;
        s32 kind;
        s32 i;
        u32 texCacheIndex;

        Mtx44Identity(mtx);
        SetChannelMtx(0, mtx);
        texCacheIndex = g_levelData->textures[12].boundIndex;
        *(s32 *) GetTextureCacheSlot(g_renderState.texBindingCache, texCacheIndex) = packed;
        BindTextTexture(texCacheIndex);
        SetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 2);
        SetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_TEXA, 2);
        ClearVtxDesc(7);
        SetVtxAttr(GX_VTXFMT7, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT7, GX_VA_NRM, GX_DIRECT, GX_NRM_XYZ, GX_S16, 0);
        SetVtxAttr(GX_VTXFMT7, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_F32, 0);
        FlushChannelState();

        step = 0.5f / scale;
        for (i = 0; i < count; i += kind * sizeof(ClipVertex) / sizeof(s32) + 1) {
            kind = *cursor++;
            switch (kind) {
            case 3:
                cursor = SendMarkerFace(cursor, GX_TRIANGLES, 3, landing, &right, &up, step);
                break;
            case 4:
                cursor = SendMarkerFace(cursor, GX_QUADS, 4, landing, &right, &up, step);
                break;
            }
        }

        SetRenderOption(RENDER_OPTION_DEPTH_BIAS, 0U);
    }
}

/**
 * @note Address: 0x8004E2DC
 * @note Size: 0x298
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 3 (rawdiff)
 *
 * Draws the faces the decal's clip collected (MeshFaceRecords: a vertex
 * count, then the vertices) with the decal's texture, mapping the square
 * of half-width `radius` around `pos` in the XZ plane onto the texture.
 */
void DrawOctreeDecal(OctreeDecal *decal) {
    IndexedElementArray *faces = decal->vertices;
    s32 *words;
    s32 count;
    s32 i;
    s32 kind;
    s32 n;
    f32 uvScale;

    count = faces->count;
    if (count != 0) {
        uvScale = 0.5f / decal->radius;
        words = (s32 *) faces->data;
        BindTextTexture(decal->textureId);
        ClearVtxDesc(GX_VTXFMT7);
        SetVtxAttr(GX_VTXFMT7, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT7, GX_VA_NRM, GX_DIRECT, GX_NRM_XYZ, GX_S16, 0);
        SetVtxAttr(GX_VTXFMT7, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_F32, 0);
        FlushChannelState();
        for (i = 0; i < count; i += kind * sizeof(ClipVertex) / sizeof(s32) + 1) {
            kind = *words++;
            switch (kind) {
            case 3:
                GXBegin(GX_TRIANGLES, GX_VTXFMT7, 3);
                for (n = 0; n < 3; n++) {
                    SendDecalVertex((ClipVertex *) words, decal, uvScale);
                    words += sizeof(ClipVertex) / sizeof(s32);
                }
                GXEnd();
                break;
            case 4:
                GXBegin(GX_QUADS, GX_VTXFMT7, 4);
                for (n = 0; n < 4; n++) {
                    SendDecalVertex((ClipVertex *) words, decal, uvScale);
                    words += sizeof(ClipVertex) / sizeof(s32);
                }
                GXEnd();
                break;
            }
        }
    }
}
