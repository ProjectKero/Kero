#include <dolphin/types.h>
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawParticleQuads.h"
#include "game/Message.h"
#include "game/QuadParticleTask.h"
#include "game/RenderPipelineState.h"
#include "game/Scene.h"
#include "game/SharedConstants.h"
#include "game/SinCosPoly.h"
#include "game/TransformPoint.h"
#include "game/TransformPoints.h"
#include "game/fn_800ABD74.h"

extern u8 lbl_80167E2C[]; /* the first texture-coordinate table, 4 bytes a cell */
extern u8 lbl_80167E3C[]; /* the second */

extern s32 SetMessageBlendState(void *ctx);

/**
 * @note Address: 0x8003851C
 * @note Size: 0x3F4
 *
 * Draw callback of a QuadParticleTask: every live particle is a quad facing
 * the camera, `size` either side of its position (turned by `angle` when that
 * is not 0), white with the particle's alpha, whose texture coordinates are
 * four entries of the table `frame` selects. The camera matrix is moved to
 * each particle (to the task's own position when `drawFlags` has bit 2), in
 * the node's space when `flags` has bit 0x20. Fog is put back afterwards
 * if SetMessageBlendState had switched it off.
 *
 * NonMatching: register numbering, and where the zero constant is loaded.
 */
void DrawParticleQuads(SceneView *view, Actor *node, QuadParticleTask *task) {
    AlignedMtx44 worldMtx;
    AlignedMtx44 cameraMtx;
    f32 in[4][3];
    f32 out[4][3];
    u32 packed;
    s32 fogWasOn;
    s32 i;
    QuadParticle *p;

    if (task->liveCount > 0) {
        fn_800ABD74(task, node, cameraMtx.m);
        fogWasOn = SetMessageBlendState(task);
        if (task->flags & 0x20) {
            BuildNodeLocalToWorldMtx(worldMtx.m, node);
        }
        ClearVtxDesc(GX_VTXFMT0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_INDEX8, GX_TEX_ST, GX_F32, 0xE);
        FlushChannelState();
        if (task->table != 3) {
            GXSetArray(GX_VA_TEX0, lbl_80167E2C, 4);
        } else {
            GXSetArray(GX_VA_TEX0, lbl_80167E3C, 4);
        }
        p = task->particles;
        for (i = 0; i < task->count; i++, p++) {
            if (p->age >= lbl_8029D1A0) {
                u8 *c = (u8 *) &packed;

                packed = (u8) (u32) (lbl_8029D1E0 * p->alpha) | 0xFFFFFF00;
                if (p->angle != lbl_8029D1A0) {
                    f32 sinA;
                    f32 cosA;
                    f32 a;
                    f32 b;

                    SinCosPoly(&sinA, &cosA, p->angle);
                    a = p->size * (cosA + sinA);
                    b = p->size * (cosA - sinA);
                    in[0][0] = -a;
                    in[0][1] = b;
                    in[0][2] = lbl_8029D1A0;
                    in[1][0] = b;
                    in[1][1] = a;
                    in[1][2] = lbl_8029D1A0;
                    in[2][0] = a;
                    in[2][1] = -b;
                    in[2][2] = lbl_8029D1A0;
                    in[3][0] = -b;
                    in[3][1] = -a;
                    in[3][2] = lbl_8029D1A0;
                } else {
                    f32 s = p->size;

                    in[0][0] = -s;
                    in[0][1] = s;
                    in[0][2] = lbl_8029D1A0;
                    in[1][0] = s;
                    in[1][1] = s;
                    in[1][2] = lbl_8029D1A0;
                    in[2][0] = s;
                    in[2][1] = -s;
                    in[2][2] = lbl_8029D1A0;
                    in[3][0] = -s;
                    in[3][1] = -s;
                    in[3][2] = lbl_8029D1A0;
                }
                if (task->flags & 0x20) {
                    if (task->drawFlags & 2) {
                        TransformPoint(&cameraMtx.m[3][0], &task->pos, worldMtx.m);
                    } else {
                        TransformPoint(&cameraMtx.m[3][0], &p->pos, worldMtx.m);
                    }
                } else if (task->drawFlags & 2) {
                    cameraMtx.m[3][0] = task->pos.x;
                    cameraMtx.m[3][1] = task->pos.y;
                    cameraMtx.m[3][2] = task->pos.z;
                } else {
                    cameraMtx.m[3][0] = p->pos.x;
                    cameraMtx.m[3][1] = p->pos.y;
                    cameraMtx.m[3][2] = p->pos.z;
                }
                TransformPoints(cameraMtx.m, out, in, 4);
                GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                GXPosition3f32(out[0][0], out[0][1], out[0][2]);
                GXColor4u8(c[0], c[1], c[2], c[3]);
                GXWGFifo.u8 = (p->frame * 4) & 0xFC;
                GXPosition3f32(out[1][0], out[1][1], out[1][2]);
                GXColor4u8(c[0], c[1], c[2], c[3]);
                GXWGFifo.u8 = p->frame * 4 + 2;
                GXPosition3f32(out[2][0], out[2][1], out[2][2]);
                GXColor4u8(c[0], c[1], c[2], c[3]);
                GXWGFifo.u8 = p->frame * 4 + 3;
                GXPosition3f32(out[3][0], out[3][1], out[3][2]);
                GXColor4u8(c[0], c[1], c[2], c[3]);
                GXWGFifo.u8 = p->frame * 4 + 1;
            }
        }
        if (fogWasOn != 0) {
            SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 1);
        }
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 0);
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 1);
    }
}
