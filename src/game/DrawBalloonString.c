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

extern const f32 lbl_8029E378;
extern const f32 lbl_8029E37C;
extern const f32 lbl_8029E380;
extern const f32 lbl_8029E384;
extern const f32 lbl_8029E388;
extern const f32 lbl_8029E38C;
extern const f32 lbl_8029E390;
extern const f32 lbl_8029E394;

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

/**
 * @note Address: 0x8007C4D4
 * @note Size: 0x4F4
 * @note Match: 99.72% (fuzzy)
 *
 * Draws a landing bonus balloon node (kind 11 of the node-item draw table): the
 * balloon's own primitive, then its string, a ribbon turned to face the camera
 * that runs from the balloon down to the ground below its home. The camera's
 * position is the channel 1 matrix's translation taken back through its
 * rotation. Nothing more is drawn when the camera is farther than lbl_8029E37C
 * (squared) from the balloon; the ribbon is drawn at 80% alpha out to
 * lbl_8029E384 and 50% beyond it, and with whatever alpha the last draw left
 * in a register when the camera is closer than lbl_8029E380. The node's draw item list is copied, given that alpha and set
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
    cameraMtx.m[3][2] = cameraMtx.m[3][1] = cameraMtx.m[3][0] = lbl_8029E378;
    TransposeMtx44InPlace(cameraMtx.m);
    TransformPoint(&eye, &eye, cameraMtx.m);
    eye.x = -eye.x;
    eye.y = -eye.y;
    eye.z = -eye.z;
    distSq = SquareDistVec(&eye, &node->pos);
    if (!(lbl_8029E37C < distSq)) {
        u8 *color;

        if (lbl_8029E380 < distSq) {
            if (distSq < lbl_8029E384) {
                alpha = lbl_8029E388;
            } else {
                alpha = lbl_8029E38C;
            }
        }
        list = *g_renderState.drawItemList;
        color = (u8 *) &list.defaultChanColor;
        list.defaultChanColor.packed = (color[0] << 24) | ((color[1] << 16) & 0xFF0000) | (color[2] << 8)
            | (u8) (lbl_8029E390 * alpha);
        SetDrawItemList(&list);
        SubVecXZ(&away, &node->pos, &eye);
        NormalizeVec3(&away);
        CrossVec(&g_unitAxes[1], &away, &side);
        NormalizeVec3(&side);
        normal.x = away.x;
        normal.y = away.y;
        normal.z = away.z;
        ScaleVec(&side, &side, lbl_8029E394);
        normal.x = -normal.x;
        normal.y = -normal.y;
        normal.z = -normal.z;
        ClearVtxDesc(0);
        SetVtxAttr(0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(0, GX_VA_NRM, GX_DIRECT, GX_NRM_XYZ, GX_S16, 0);
        SetVtxAttr(0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 10);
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
        if (node->flags & 0x10000000) {
            SetRenderOption(RENDER_OPTION_0x8F, 0);
        }
    }
}
