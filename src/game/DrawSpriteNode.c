#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include <dolphin/gx.h>
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/DrawEngineFlush.h"
#include "game/Message.h"
#include "game/SetChannelMtx.h"
#include "game/ShapeRecord.h"
#include "game/TransposeMtx44InPlace.h"
#include "game/sweep_data/DrawSpriteNode.h"

/* A sprite cell's texture rectangle. */
typedef struct SpriteUvRow {
    s16 uv[4][2]; /* (u, v) corners: (u0, v0), (u0, v1), (u1, v0), (u1, v1) */
} SpriteUvRow;

/* How far each animation frame moves the texture rectangle. */
typedef struct SpriteFrameOffset {
    s16 du;
    s16 dv;
} SpriteFrameOffset;

SpriteUvRow g_spriteCellUvs[8] = {
    { { { 0x0000, 0x0000 }, { 0x0000, 0x0100 }, { 0x0080, 0x0000 }, { 0x0080, 0x0100 } } },
    { { { 0x0080, 0x0000 }, { 0x0080, 0x0100 }, { 0x0100, 0x0000 }, { 0x0100, 0x0100 } } },
    { { { 0x0100, 0x0000 }, { 0x0100, 0x0100 }, { 0x0180, 0x0000 }, { 0x0180, 0x0100 } } },
    { { { 0x0180, 0x0000 }, { 0x0180, 0x0100 }, { 0x0200, 0x0000 }, { 0x0200, 0x0100 } } },
    { { { 0x0200, 0x0000 }, { 0x0200, 0x0100 }, { 0x0280, 0x0000 }, { 0x0280, 0x0100 } } },
    { { { 0x0280, 0x0000 }, { 0x0280, 0x0100 }, { 0x0300, 0x0000 }, { 0x0300, 0x0100 } } },
    { { { 0x0300, 0x0000 }, { 0x0300, 0x0100 }, { 0x0380, 0x0000 }, { 0x0380, 0x0100 } } },
    { { { 0x0380, 0x0000 }, { 0x0380, 0x0100 }, { 0x0400, 0x0000 }, { 0x0400, 0x0100 } } },
};

SpriteFrameOffset g_spriteFrameOffsets[4] = {
    { 0x0000, 0x0000 },
    { 0x0000, 0x0100 },
    { 0x0000, 0x0200 },
    { 0x0000, 0x0000 },
};

/**
 * @note Address: 0x8004D2A0
 * @note Size: 0x218
 * @note Match: 96.39% (fuzzy)
 *
 * Draw callback of a node whose extra data picks a sprite: positions the
 * node's matrix, binds the texture of `item` and draws one textured quad
 * through indexed vertices. The quad is the face record just past `item`'s
 * vertex array; its four vertex indices go out with the texture coordinates
 * that the extra data's row (+0x24) of g_spriteCellUvs selects, the columns
 * swapped when the byte at +0x22 is set, and rows offset by the entry (+0x20)
 * of g_spriteFrameOffsets. Real struct names are unconfirmed - kept as raw offsets.
 *
 * NonMatching: scheduling only - retail looks up the frame offset before the
 * sprite row.
 */
void DrawSpriteNode(Actor *node, void *item) {
    u8 *extra = (u8 *) ((Actor *) node)->extraData;
    ShapePrimitive *prim = (ShapePrimitive *) item;
    AlignedMtx44 mtx;
    ShapeVertex *vertices;
    u16 *face;
    SpriteUvRow *row;
    s16 left;
    s16 right;
    s16 frame;
    s32 top;
    s32 bottom;

    GetChannelMtx(1, mtx.m);
    mtx.m[3][0] = kHitReactionField0x28Zero;
    mtx.m[3][1] = kHitReactionField0x28Zero;
    mtx.m[3][2] = kHitReactionField0x28Zero;
    TransposeMtx44InPlace(mtx.m);
    mtx.m[3][0] = node->pos.x;
    mtx.m[3][1] = node->pos.y;
    mtx.m[3][2] = node->pos.z;
    SetChannelMtx(0, mtx.m);
    BindTextTexture(prim->textureId);
    vertices = prim->vertices;
    face = (u16 *) ((u8 *) vertices + prim->vertexCount * 0x18);
    if (extra[0x22] == 0) {
        left = g_spriteCellUvs[*(u16 *) (extra + 0x24)].uv[0][0];
        right = g_spriteCellUvs[*(u16 *) (extra + 0x24)].uv[2][0];
    } else {
        right = g_spriteCellUvs[*(u16 *) (extra + 0x24)].uv[0][0];
        left = g_spriteCellUvs[*(u16 *) (extra + 0x24)].uv[2][0];
    }
    frame = g_spriteFrameOffsets[*(u16 *) (extra + 0x20)].dv;
    row = &g_spriteCellUvs[*(u16 *) (extra + 0x24)];
    top = frame + row->uv[0][1];
    bottom = frame + row->uv[1][1];
    ClearVtxDesc(0);
    SetVtxAttr(0, 9, 3, 1, 4, 0);
    SetVtxAttr(0, 0xA, 3, 0, 3, 0);
    SetVtxAttr(0, 0xD, 1, 1, 3, 0xA);
    FlushChannelState();
    GXSetArray(GX_VA_POS, vertices, 0x18);
    GXSetArray(GX_VA_NRM, (u8 *) vertices + 0xC, 0x18);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition1x16(face[2]);
    GXNormal1x16(face[2]);
    GXTexCoord1x16(left);
    GXTexCoord1x16(top);
    GXPosition1x16(face[3]);
    GXNormal1x16(face[3]);
    GXTexCoord1x16(right);
    GXTexCoord1x16(top);
    GXPosition1x16(face[4]);
    GXNormal1x16(face[4]);
    GXTexCoord1x16(right);
    GXTexCoord1x16(bottom);
    GXPosition1x16(face[5]);
    GXNormal1x16(face[5]);
    GXTexCoord1x16(left);
    GXTexCoord1x16(bottom);
    GXEnd();
}
