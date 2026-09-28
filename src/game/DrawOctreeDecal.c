#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include <dolphin/gx.h>
#include "game/DrawOctreeDecal.h"
#include "game/DrawEngineFlush.h"
#include "game/IndexedElementArray.h"
#include "game/Message.h"
#include "game/OctreeCollision.h"
#include "game/PsVec.h"


/* Sends one decal vertex: its position, its normal, and a texture
 * coordinate projected straight down onto the decal's square. */
static inline void SendDecalVertex(ClipVertex *v, OctreeDecal *decal, f32 uvScale) {
    Vec d;
    f32 half = kDecalHalf;

    GXPosition3f32(v->pos.x, v->pos.y, v->pos.z);
    GXNormal3s16(v->normal.x, v->normal.y, v->normal.z);
    SubVec(&d, &v->pos, &decal->pos);
    GXTexCoord2f32(d.x * uvScale + half, -d.z * uvScale + half);
}

/**
 * @note Address: 0x8004E2DC
 * @note Size: 0x298
 * @note Match: 100.00% (fuzzy)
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
        uvScale = kDecalHalf / decal->radius;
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
