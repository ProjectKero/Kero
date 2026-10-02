#include <dolphin/types.h>
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/BuildRotationMatrices.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawWavePool.h"
#include "game/FloatEpsilon.h"
#include "game/Message.h"
#include "game/MessageChannelParams.h"
#include "game/SetSlotOption.h"
#include "game/TevStageSetters.h"
#include "game/MtxRowConcat.h"
#include "game/ParticleTexCoords.h"
#include "game/RenderPipelineState.h"
#include "game/ResolveTaskManagerTexture.h"
#include "game/Scene.h"
#include "game/SetChannelMtx.h"
#include "game/SharedConstants.h"
#include "game/WavePool.h"
#include "game/fabsf.h"

/**
 * @note Address: 0x8003BC88
 * @note Size: 0x580
 * @note Match: 98.62% (fuzzy)
 *
 * Draw callback of a WavePool: a triangle strip with a pair of vertices per
 * particle, one on the ground at its position and one `height` above it, each
 * with a texture coordinate from the pool's `vertexArray` row (the row's two
 * corners, swapped every pair). The colors are the pool's own while its mode's
 * low three bits are 4 (the hue-shifting one) and each particle's otherwise.
 * The strip is drawn in the node's space turned about the vertical by `spin`,
 * with blending on, Z not written and the culled face flipped every draw
 * (flag 0x200); the first pair is repeated at the end to close the loop.
 *
 * NonMatching: retail walks the particles with a pointer that starts at
 * `particles` while this indexes them from `item`, which moves the loop's
 * registers around.
 */
void DrawWavePool(SceneView *view, Actor *node, void *item) {
    AlignedMtx44 worldMtx;
    AlignedMtx44 spinMtx;
    s16 *row;
    s32 i;
    s32 corner;

    if (((WavePool *) item)->active > 0) {
        BuildNodeLocalToWorldMtx(worldMtx.m, node);
        if (fabsf(((WavePool *) item)->spin) > kFloatEpsilon) {
            RotYToMtx44(spinMtx.m, ((WavePool *) item)->spin);
            ConcatMtx44(worldMtx.m, spinMtx.m, worldMtx.m);
        }
        SetChannelMtx(0, worldMtx.m);
        if (((WavePool *) item)->texture == -1U) {
            ResolveTaskManagerTexture(item, ((WavePool *) item)->textureName);
        }
        BindTextTexture(-1);
        SetTexObjByIndex(0, ((WavePool *) item)->texture);
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
        SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 1);
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 0);
        if (((WavePool *) item)->flags & 0x200) {
            SetRenderOption(RENDER_OPTION_CULL_MODE, 2);
        } else {
            SetRenderOption(RENDER_OPTION_CULL_MODE, 1);
        }
        ((WavePool *) item)->flags ^= 0x200;
        SetChannelParams(0, 0xF, 0, 0, 0, 1);
        SetChannelParams(2, 0xF, 0, 0, 0, 1);
        DisableTexCoordGen(0, 0, 4, 0x3C);
        SetTevOrder(0, 0, 0, 4);
        SetTexCoordGenCount(1);
        ClearVtxDesc(GX_VTXFMT0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 0xE);
        FlushChannelState();
        row = (s16 *) (lbl_8024FAA0 + ((WavePool *) item)->vertexArray * 8);
        if ((((WavePool *) item)->mode & 7) == 4) {
            GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, (((WavePool *) item)->active + 1) * 2);
            corner = 0;
            for (i = 0; i < ((WavePool *) item)->count; i++) {
                GXPosition3f32(((WavePool *) item)->particles[i].pos.x, ((WavePool *) item)->particles[i].pos.y, ((WavePool *) item)->particles[i].pos.z);
                GXColor4u8(((u8 *) &((WavePool *) item)->color)[0], ((u8 *) &((WavePool *) item)->color)[1],
                           ((u8 *) &((WavePool *) item)->color)[2], ((u8 *) &((WavePool *) item)->color)[3]);
                GXTexCoord2s16(row[corner * 2 + 2], row[corner * 2 + 3]);
                GXPosition3f32(((WavePool *) item)->particles[i].pos.x, ((WavePool *) item)->particles[i].pos.y + ((WavePool *) item)->particles[i].height, ((WavePool *) item)->particles[i].pos.z);
                GXColor4u8(((u8 *) &((WavePool *) item)->color)[0], ((u8 *) &((WavePool *) item)->color)[1],
                           ((u8 *) &((WavePool *) item)->color)[2], ((u8 *) &((WavePool *) item)->color)[3]);
                GXTexCoord2s16(row[corner * 2], row[corner * 2 + 1]);
                corner = (corner == 0) << 1;
            }
            GXPosition3f32(((WavePool *) item)->particles[0].pos.x, ((WavePool *) item)->particles[0].pos.y, ((WavePool *) item)->particles[0].pos.z);
            GXColor4u8(((u8 *) &((WavePool *) item)->color)[0], ((u8 *) &((WavePool *) item)->color)[1],
                       ((u8 *) &((WavePool *) item)->color)[2], ((u8 *) &((WavePool *) item)->color)[3]);
            GXTexCoord2s16(row[corner * 2 + 2], row[corner * 2 + 3]);
            GXPosition3f32(((WavePool *) item)->particles[0].pos.x, ((WavePool *) item)->particles[0].pos.y + ((WavePool *) item)->particles[0].height, ((WavePool *) item)->particles[0].pos.z);
            GXColor4u8(((u8 *) &((WavePool *) item)->color)[0], ((u8 *) &((WavePool *) item)->color)[1],
                       ((u8 *) &((WavePool *) item)->color)[2], ((u8 *) &((WavePool *) item)->color)[3]);
            GXTexCoord2s16(row[corner * 2], row[corner * 2 + 1]);
        } else {
            GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, (((WavePool *) item)->active + 1) * 2);
            corner = 0;
            for (i = 0; i < ((WavePool *) item)->count; i++) {
                GXPosition3f32(((WavePool *) item)->particles[i].pos.x, ((WavePool *) item)->particles[i].pos.y, ((WavePool *) item)->particles[i].pos.z);
                GXColor4u8(((u8 *) &((WavePool *) item)->particles[i].colorA)[0], ((u8 *) &((WavePool *) item)->particles[i].colorA)[1], ((u8 *) &((WavePool *) item)->particles[i].colorA)[2], ((u8 *) &((WavePool *) item)->particles[i].colorA)[3]);
                GXTexCoord2s16(row[corner * 2 + 2], row[corner * 2 + 3]);
                GXPosition3f32(((WavePool *) item)->particles[i].pos.x, ((WavePool *) item)->particles[i].pos.y + ((WavePool *) item)->particles[i].height, ((WavePool *) item)->particles[i].pos.z);
                GXColor4u8(((u8 *) &((WavePool *) item)->particles[i].colorB)[0], ((u8 *) &((WavePool *) item)->particles[i].colorB)[1], ((u8 *) &((WavePool *) item)->particles[i].colorB)[2], ((u8 *) &((WavePool *) item)->particles[i].colorB)[3]);
                GXTexCoord2s16(row[corner * 2], row[corner * 2 + 1]);
                corner = (corner == 0) << 1;
            }
            GXPosition3f32(((WavePool *) item)->particles[0].pos.x, ((WavePool *) item)->particles[0].pos.y, ((WavePool *) item)->particles[0].pos.z);
            GXColor4u8(((u8 *) &((WavePool *) item)->particles[0].colorA)[0], ((u8 *) &((WavePool *) item)->particles[0].colorA)[1], ((u8 *) &((WavePool *) item)->particles[0].colorA)[2], ((u8 *) &((WavePool *) item)->particles[0].colorA)[3]);
            GXTexCoord2s16(row[corner * 2 + 2], row[corner * 2 + 3]);
            GXPosition3f32(((WavePool *) item)->particles[0].pos.x, ((WavePool *) item)->particles[0].pos.y + ((WavePool *) item)->particles[0].height, ((WavePool *) item)->particles[0].pos.z);
            GXColor4u8(((u8 *) &((WavePool *) item)->particles[0].colorB)[0], ((u8 *) &((WavePool *) item)->particles[0].colorB)[1], ((u8 *) &((WavePool *) item)->particles[0].colorB)[2], ((u8 *) &((WavePool *) item)->particles[0].colorB)[3]);
            GXTexCoord2s16(row[corner * 2], row[corner * 2 + 1]);
        }
        SetRenderOption(RENDER_OPTION_CULL_MODE, 2);
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 1);
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1);
    }
}
