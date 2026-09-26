#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/fn_800A1BE0.h"
#include "game/Message.h"            /* BindTextTexture */
#include "game/DrawEngineFlush.h"     /* MaybeResetTevStage/MaybeSetTevStageParam/MaybeFlushChannelState */
#include "game/fn_801397D0.h"         /* fn_801397D0 */
#include "game/RenderPipelineState.h" /* SetRenderOption + RENDER_OPTION_* */

/*
 * Draws a ScaleRecord's animated banner as `quadCount` textured quads.
 *
 * For each of the record's `count` channel sets, samples its 5 channels at
 * the record's current frame: sample 0 is the quad's position, samples 1-4
 * are its 4 corner offsets. The position is scaled by scaleX and offset by
 * (unk10, unk14) with y flipped; each corner is scaled by scaleY. Then
 * binds the texture named at `texture`+8 and draws one quad per UV rect.
 */
void fn_800A1BE0(ScaleRecord *record, void *texture, FloatUvUvCorners *uvRects, s32 quadCount, f32 depth)
{
    f32 samples[5][6];
    f32 corners[50][8];
    f32 frame = kScaleRecordFrameRate * record->elapsed;
    f32 *quad = corners[0];
    f32 x, y, scale;
    s32 i, j;

    for (i = 0; i < record->count; i++) {
        for (j = 0; j < 5; j++) {
            fn_801397D0(&record->records[i][j], 6, samples[j], frame);
        }
        x = samples[0][0] * record->scaleX + record->unk10;
        samples[0][0] = x;
        y = -samples[0][1] * record->scaleX + record->unk14;
        samples[0][1] = y;
        scale = record->scaleY;
        quad[0] = scale * samples[1][0] + x;
        quad[1] = y - scale * samples[1][1];
        quad[2] = scale * samples[2][0] + x;
        quad[3] = y - scale * samples[2][1];
        quad[4] = scale * samples[3][0] + x;
        quad[5] = y - scale * samples[3][1];
        quad[6] = scale * samples[4][0] + x;
        quad[7] = y - scale * samples[4][1];
        quad += 8;
    }

    BindTextTexture(((s32 *) texture)[2]);
    MaybeResetTevStage(0);
    MaybeSetTevStageParam(0, 9, 1, 1, 4, 0);
    MaybeSetTevStageParam(0, 0xD, 1, 1, 3, 0xE);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1U);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4U);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5U);
    SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 0U);
    MaybeFlushChannelState();

    GXBegin(GX_QUADS, GX_VTXFMT0, quadCount * 4);
    quad = corners[0];
    for (i = 0; i < quadCount; i++) {
        GXPosition3f32(quad[0], quad[1], depth);
        GXTexCoord2s16(uvRects->u0, uvRects->v0);
        GXPosition3f32(quad[2], quad[3], depth);
        GXTexCoord2s16(uvRects->u1, uvRects->v0);
        GXPosition3f32(quad[4], quad[5], depth);
        GXTexCoord2s16(uvRects->u1, uvRects->v1);
        GXPosition3f32(quad[6], quad[7], depth);
        GXTexCoord2s16(uvRects->u0, uvRects->v1);
        quad += 8;
        uvRects++;
    }
    GXEnd();
}
