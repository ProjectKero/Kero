#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/DrawEngineFlush.h"
#include "game/DrawFloatUvRectQuad.h"
#include "game/Message.h"
#include "game/ScaleRecord.h"
#include "game/DrawScaleRecordQuadRuns.h"

/**
 * @note Address: 0x8000E18C
 * @note Size: 0x218
 * @note Match: 100% (TRUE)
 *
 * Draws the quads of the ScaleRecord at ctx+0x85F4 (its animated corners
 * from EvaluateScaleRecordCorners) in two runs with `texture` bound: the
 * first `countA` quads take their UVs from `uvA` and the next `countB` from
 * `uvB`, all at depth `depth`.
 */
void DrawScaleRecordQuadRuns(void *ctx, s32 texture, FloatUvUvCorners *uvA, s32 countA, FloatUvUvCorners *uvB, s32 countB, f32 depth) {
    f32 corners[50][8];
    f32 *quad;
    s32 i;

    EvaluateScaleRecordCorners(*(ScaleRecord **) ((u8 *) ctx + 0x85F4), corners[0]);
    BindTextTexture(texture);
    ClearVtxDesc(0);
    SetVtxAttr(0, 9, 1, 1, 4, 0);
    SetVtxAttr(0, 0xD, 1, 1, 3, 0xE);
    FlushChannelState();
    GXBegin(GX_QUADS, GX_VTXFMT0, (countA + countB) * 4);
    quad = corners[0];
    for (i = 0; i < countA; i++) {
        GXPosition3f32(quad[0], quad[1], depth);
        GXTexCoord2s16(uvA->u0, uvA->v0);
        GXPosition3f32(quad[2], quad[3], depth);
        GXTexCoord2s16(uvA->u1, uvA->v0);
        GXPosition3f32(quad[4], quad[5], depth);
        GXTexCoord2s16(uvA->u1, uvA->v1);
        GXPosition3f32(quad[6], quad[7], depth);
        GXTexCoord2s16(uvA->u0, uvA->v1);
        quad += 8;
        uvA++;
    }
    for (i = 0; i < countB; i++) {
        GXPosition3f32(quad[0], quad[1], depth);
        GXTexCoord2s16(uvB->u0, uvB->v0);
        GXPosition3f32(quad[2], quad[3], depth);
        GXTexCoord2s16(uvB->u1, uvB->v0);
        GXPosition3f32(quad[4], quad[5], depth);
        GXTexCoord2s16(uvB->u1, uvB->v1);
        GXPosition3f32(quad[6], quad[7], depth);
        GXTexCoord2s16(uvB->u0, uvB->v1);
        quad += 8;
        uvB++;
    }
    GXEnd();
}
