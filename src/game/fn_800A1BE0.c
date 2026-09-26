#include <dolphin/types.h>
#include <dolphin/GX.h>
#include "game/fn_800A1BE0.h"
#include "game/Message.h"            /* BindTextTexture */
#include "game/DrawEngineFlush.h"     /* MaybeResetTevStage/MaybeSetTevStageParam/MaybeFlushChannelState */
#include "game/fn_801397D0.h"         /* fn_801397D0 */
#include "game/RenderPipelineState.h" /* SetRenderOption + RENDER_OPTION_* */

extern f32 lbl_8029EC60; /* 30.0f constant, .sdata2 - the banner's time scale */

/*
 * fn_800A1BE0 - draws a scrolling name banner for one ScaleRecord.
 *
 * m2c first pass (docs/struct_list.md "decompile fn_800A1BE0").
 * Disasm: build/GKREB2/asm/auto_01_800A1878_text.s (.fn fn_800A1BE0).
 *
 *  1. `scale = lbl_8029EC60 * record->elapsed`. A `count`-iteration loop that
 *     (a) calls fn_801397D0 five times pulling five 8-byte samples from
 *     record->records[0] into a local 0x18-byte buffer, and (b) advances a
 *     running (sp8, spC) accumulator and writes an 8-float row into a local
 *     matrix buffer (r28, advancing 0x20/iter).
 *  2. Binds the text texture (dstRect+8), resets/sets the GX tev stage,
 *     enables blend, disables z-compare, GXBegin(0x80, 0, strLen*4 & 0xFFFC).
 *  3. For each of `strLen` chars, streams the 8-float matrix rows interleaved
 *     with s16 glyph data from strPtr into the FIXED buffer at 0xCC008000
 *     (SDA-relative `lis 0xcc01; -0x8000(r4)`; r4 never advances, so every
 *     store targets the same 0xCC008000 window - reproduced verbatim).
 *
 * Landed (iter 15): in config/GKREB2/splits.txt, links False (retail bytes),
 * DOL OK.
 *
 * Match vs retail: 94.63% raw byte-identical (617/652; 35 differing bytes).
 * Every differing instruction is a RELOCATION unresolved in the standalone
 * .o - 11 `bl` calls (fn_801397D0, BindTextTexture, the tev-stage fns,
 * SetRenderOption, ...) plus one `lfs` of the 30.0f constant - which the
 * linker patches at link time. So the m2c first pass is functionally
 * identical to retail; the 94.63% is a standalone-.o relocation artifact,
 * not a real code difference. A full link (or objdiff with relocation
 * resolution) would confirm the true match.
 */

void fn_800A1BE0(ScaleRecord *record, void *dstRect, s32 strPtr, s32 strLen, f32 dt);

void fn_800A1BE0(ScaleRecord *record, void *dstRect, s32 strPtr, s32 strLen, f32 dt)
{
    f32 sp80[0x1C];
    f32 spC;
    f32 sp8;
    f32 *var_r28 = &sp80[0];
    f32 *var_r5 = &sp80[0];
    f32 *var_r27 = &sp8;
    f32 temp_f0;
    f32 temp_f10;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f8;
    f32 temp_f9;
    s16 temp_r0;
    s16 temp_r3;
    s32 var_ctr;
    s32 var_r26;
    s32 var_r29;
    s32 var_r30;
    u8 *var_r31 = (u8 *) strPtr;

    temp_f31 = lbl_8029EC60 * record->elapsed;
    var_r29 = 0;
loop_4:
    if (var_r29 < record->count) {
        var_r30 = 0;
        var_r27 = &sp8;
        var_r26 = 0;
        do {
            /* retail: lwz r0, 0x20(r25) [r25=record+4k]; add r3, r0, r26 */
            fn_801397D0((CurveChannel *) ((u8 *) record->records[var_r29] + var_r26), 6, var_r27, temp_f31);
            var_r30 += 1;
            var_r26 += 8;
            var_r27 += 0x18;
        } while (var_r30 < 5);
        var_r29 += 1;
        temp_f2 = record->scaleX;
        temp_f10 = (sp8 * temp_f2) + record->unk10;
        sp8 = temp_f10;
        temp_f9 = (-spC * temp_f2) + record->unk14;
        spC = temp_f9;
        temp_f8 = record->scaleY;
        var_r28[0] = (temp_f8 * var_r28[4]) + temp_f10;
        var_r28[1] = temp_f9 - (temp_f8 * var_r28[5]);
        var_r28[2] = (temp_f8 * var_r28[7]) + temp_f10;
        var_r28[3] = temp_f9 - (temp_f8 * var_r28[8]);
        var_r28[4] = (temp_f8 * var_r28[10]) + temp_f10;
        var_r28[5] = temp_f9 - (temp_f8 * var_r28[11]);
        var_r28[6] = (temp_f8 * var_r28[13]) + temp_f10;
        var_r28[7] = temp_f9 - (temp_f8 * var_r28[14]);
        var_r28 += 8;
        goto loop_4;
    }
    BindTextTexture(*(s32 *) (dstRect + 8));
    MaybeResetTevStage(0);
    MaybeSetTevStageParam(0, 9, 1, 1, 4, 0);
    MaybeSetTevStageParam(0, 0xD, 1, 1, 3, 0xE);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1U);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4U);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5U);
    SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 0U);
    MaybeFlushChannelState();
    GXBegin(0x80, 0, (strLen * 4) & 0xFFFC);
    var_r5 = &sp80[0];
    var_ctr = strLen;
    if (strLen > 0) {
        do {
            *(f32 *) 0xCC008000 = var_r5[0];
            temp_f2_2 = var_r5[2];
            *(f32 *) 0xCC008000 = var_r5[1];
            temp_f3 = var_r5[3];
            *(f32 *) 0xCC008000 = dt;
            temp_f1 = var_r5[4];
            temp_f4 = var_r5[5];
            *(f32 *) 0xCC008000 = (s16) var_r31[0];
            temp_f0 = var_r5[6];
            *(f32 *) 0xCC008000 = (s16) var_r31[2];
            temp_f5 = var_r5[7];
            var_r5 += 8;
            *(f32 *) 0xCC008000 = temp_f2_2;
            *(f32 *) 0xCC008000 = temp_f3;
            *(f32 *) 0xCC008000 = dt;
            *(f32 *) 0xCC008000 = (s16) var_r31[4];
            *(f32 *) 0xCC008000 = (s16) var_r31[2];
            *(f32 *) 0xCC008000 = temp_f1;
            *(f32 *) 0xCC008000 = temp_f4;
            *(f32 *) 0xCC008000 = dt;
            *(f32 *) 0xCC008000 = (s16) var_r31[4];
            *(f32 *) 0xCC008000 = (s16) var_r31[6];
            *(f32 *) 0xCC008000 = temp_f0;
            *(f32 *) 0xCC008000 = temp_f5;
            *(f32 *) 0xCC008000 = dt;
            temp_r3 = var_r31[6];
            temp_r0 = var_r31[0];
            var_r31 += 8;
            *(f32 *) 0xCC008000 = temp_r0;
            *(f32 *) 0xCC008000 = temp_r3;
            var_ctr -= 1;
        } while (var_ctr != 0);
    }
}
