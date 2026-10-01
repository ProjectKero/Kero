#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/CollisionNode.h"
#include "game/DrawEngineFlush.h"
#include "game/Message.h"
#include "game/SetChannelMtx.h"
#include "game/ShapeRecord.h"
#include "game/fn_80140244.h"
#include "game/sweep_data/fn_8004D2A0.h"

/* A sprite's texture rectangle: the left and right texture coordinates and the two rows. */
typedef struct SpriteUvRow {
    s16 left;
    s16 top;
    s16 pad4;
    s16 bottom;
    s16 right;
    u8 pad0A[6];
} SpriteUvRow;

/* The vertical offset of each animation frame (4 bytes per frame). */
typedef struct SpriteFrameOffset {
    s16 pad0;
    s16 offset;
} SpriteFrameOffset;

extern SpriteUvRow lbl_801688D8[8];
extern SpriteFrameOffset lbl_80168958[4];
extern const f32 kHitReactionField0x28Zero; /* 0.0f */

/**
 * @note Address: 0x8004D2A0
 * @note Size: 0x218
 * @note Match: 96.39% (fuzzy)
 *
 * Draw callback of a node whose extra data picks a sprite: positions the
 * node's matrix, binds the texture of `item` and draws one textured quad
 * through indexed vertices. The quad is the face record just past `item`'s
 * vertex array; its four vertex indices go out with the texture coordinates
 * that the extra data's row (+0x24) of lbl_801688D8 selects, the columns
 * swapped when the byte at +0x22 is set, and rows offset by the entry (+0x20)
 * of lbl_80168958. Real struct names are unconfirmed - kept as raw offsets.
 *
 * NonMatching: scheduling only - retail looks up the frame offset before the
 * sprite row.
 */
void fn_8004D2A0(CollisionNode *node, void *item) {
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
    fn_80140244(mtx.m);
    mtx.m[3][0] = node->pos.x;
    mtx.m[3][1] = node->pos.y;
    mtx.m[3][2] = node->pos.z;
    SetChannelMtx(0, mtx.m);
    BindTextTexture(prim->textureId);
    vertices = prim->vertices;
    face = (u16 *) ((u8 *) vertices + prim->vertexCount * 0x18);
    if (extra[0x22] == 0) {
        left = lbl_801688D8[*(u16 *) (extra + 0x24)].left;
        right = lbl_801688D8[*(u16 *) (extra + 0x24)].right;
    } else {
        right = lbl_801688D8[*(u16 *) (extra + 0x24)].left;
        left = lbl_801688D8[*(u16 *) (extra + 0x24)].right;
    }
    frame = lbl_80168958[*(u16 *) (extra + 0x20)].offset;
    row = &lbl_801688D8[*(u16 *) (extra + 0x24)];
    top = frame + row->top;
    bottom = frame + row->bottom;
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
