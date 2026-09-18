#include <dolphin/types.h>
#include "game/Message.h"
#include "game/DrawEngineFlush.h"
#include "game/MessageChannelParams.h"
#include "game/TevStageSetters.h"
#include "game/RenderPipelineState.h"
#include "game/game.h"
#include "game/DrawWidgetGlyphGrid.h"
#include "game/DrawWidgetGlyphQuad.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/* Real GQR2 byte-dequantize/requantize scale pair - same pooled constants
 * game/ActorEventHandlerCluster_8002772C.c's own OpAllocTaskAndApplySpawnTemplateInlineQuantized1
 * and game/ActorEventHandlerCluster_80029FFC.c already use for the exact
 * same "unpack a GQR2-quantized u8 vec4 to floats, do float math, repack"
 * idiom (see kero_ps_math_asm_blocks memory) - confirmed identical pooled
 * addresses via ground-truth DOL read here. */
extern f32 lbl_8029BFFC[2]; /* {1/255, 1/255} - GQR2 byte-dequantize scale */
extern f32 g_colorQuantizeScale255[2]; /* {255, 255} - the SAME shared GQR2 byte-requantize global game/ActorEventHandlerCluster_8002866C.c/game/DrawChampionAimRibbon.c/game/LevelStateUpdate.c etc. already declare - real symbols.txt name at .sdata:0x8029BFF4, not a lbl_ placeholder */

/* Real Gekko paired-single component-wise `dst[0..3] *= other[0..3]`,
 * already landed (game/MulVec4InPlace.c). */
extern void MulVec4InPlace(f32 *dst, const f32 *other);

/* Real per-glyph single-quad GX emission callee (immediately-following
 * DrawWidgetGlyphQuad, 0x800B9FA8-0x800BA164 - now landed, see
 * game/DrawWidgetGlyphQuad.c/include/game/DrawWidgetGlyphQuad.h). Real
 * 4-arg signature confirmed via its own ground-truth disasm prologue
 * (exactly 4 GPR args saved, r3/r4/r5/r6): `atlas` (this function's own
 * `atlas` argument, forwarded whole), `cursor` (a pointer into THIS
 * function's own stack frame - `local[5]` immediately followed by
 * `color`, together read as one real GlyphQuadCursor - passed BY
 * REFERENCE, confirmed via `addi r4,r1,0x20` at both call sites here),
 * and the glyph's own scaled `u`/`v` atlas-cell coordinates (s16,
 * computed below). */

/**
 * @note Address: 0x800B9C2C
 * @note Size: 0x37C
 * @note Match: 86.68% fuzzy (real compiled size 868 vs retail's 892 bytes;
 *       201/223 raw words differ - see residual note below)
 *
 * Entry 0 of the real 4-entry `lbl_8024FFF0` glyph-draw dispatch table
 * (see game/DrawActiveWidgetRecords.c's own top comment for the table and
 * calling convention - the other 3 entries are confirmed no-ops). This is
 * the REAL per-cell glyph-quad draw step for one widget/text-box record's
 * whole typewriter grid: called once per frame as
 * `DrawWidgetGlyphGrid(record + 0x10, SetFontAtlas(record[0x2f]),
 * lbl_8024FFF0)` from game/DrawActiveWidgetRecords.c's own draw loop,
 * immediately after that function's own BindTextTexture/DrawWidgetBoxMesh
 * calls - i.e. this draws the glyphs ON TOP of the box background that
 * function already issued. `self` is the exact same `record + 0x10`
 * sub-pointer game/AdvanceMessageTypewriter.c/game/DrawWidgetBoxMesh.c's
 * own `self` arguments use (same field numbering as
 * game/AllocWidgetRecord.c's own doc comment). `table` (the 3rd argument,
 * this function's own dispatch table) is genuinely unused - confirmed via
 * disasm (no instruction ever saves/reads r5 past the prologue).
 *
 * First computes the TEV_COLOR2 render-option color used for the whole
 * grid: if self's own +0x20 flags word has bit 0x80 set, dequantizes
 * self's own +0x38 packed-RGBA8 color (the SAME field
 * game/AllocWidgetRecord.c's own doc calls a "-1 sentinel" - this disasm
 * confirms it's really a plain packed color, defaulting to opaque white)
 * to 4 normalized [0,1] floats via the project's established GQR2
 * byte-dequantize idiom, multiplies it component-wise by self's own +0x50
 * Vec4 field (a second, separate per-widget color/tint - real meaning
 * beyond "RGBA multiplier" unconfirmed) via MulVec4InPlace, then
 * requantizes back to packed RGBA8 via the paired GQR2 byte-requantize
 * scale - i.e. a real "base color x tint" blend. If bit 0x80 is clear,
 * uses self's own +0x38 color directly, unblended. Sets up TEV stage 0/1
 * for a textured, vertex-color-blended glyph draw (BindTextTexture(atlas's
 * own textureId), 2x SetChannelParams, SetTevOrderChannel, 5x
 * MaybeSetSlotOption, SetRenderOption(RENDER_OPTION_TEV_COLOR2, the
 * blended color above), SetTevColorIn, MaybeResetTevStage, 3x
 * MaybeSetTevStageParam, MaybeFlushChannelState - real args confirmed via
 * disasm; the extra 3rd MaybeSetTevStageParam call and SetTevColorIn's own
 * channel-6 rasterized-color input, both absent from
 * game/DrawWidgetBoxMesh.c's own near-identical setup, are what wire the
 * TEV_COLOR2 blend above into the actual glyph draw).
 *
 * Then walks self's own +0x24 glyph-pointer grid (row-major, `rows`
 * (self+0x11) x `maskedCols` (self+0x10, an already-doubled column count -
 * see game/AllocWidgetRecord.c's own doc) pointer-sized entries - confirmed
 * via disasm: `rows * maskedCols` pointers consumed at 4 bytes/entry
 * exactly matches that file's own `GameHeapAlloc(cols*rows*8)` buffer
 * size). For each row, the draw cursor's X resets to self's own +0x1c
 * (s8, per-widget left margin) and Y only resets ONCE for the whole grid
 * (self's own +0x1d, s8, top margin) before the first row; each column
 * step advances X by the PREVIOUS glyph's own advance width (self's own
 * +0x18 measureCellWidth copy is only the very-first-glyph fallback,
 * confirmed via disasm: the step variable is never reset once inside the
 * grid, so a run of empty/NULL cells keeps advancing by whichever real
 * glyph's advance was last seen - a real, confirmed-faithful quirk, not
 * fixed here); each row step advances Y by self's own +0x1a
 * measureCellHeight copy.
 *
 * For each non-NULL grid cell (a `u8*` pointer to a real 4-byte-stride
 * glyph-table entry - see game/GetGlyphTableEntry.c's own comment), decodes
 * a real, clean, non-overlapping 32-bit-wide packed bitfield (confirmed via
 * disasm's exact shift/mask sequence): bits 0-7 (byte 3) = the glyph's own
 * pixel advance width, bits 8-19 = a 12-bit atlas V-cell index (scaled by
 * `atlas->atlasCellHeight`), bits 20-31 = a 12-bit atlas U-cell index
 * (scaled by `atlas->atlasCellWidth`) - then calls
 * `DrawWidgetGlyphQuad(atlas, cursor, u, v)` to emit that one glyph's quad at the
 * current cursor position. If self's own +0x20 flags word has bit 0x1 set,
 * draws that SAME glyph TWICE per cell: once at `(x+1, y+1)` first, then
 * again at the normal `(x, y)` - a real, disasm-confirmed 1-pixel diagonal
 * double-draw (plausibly a drop-shadow effect; no stronger claim made).
 * `pos[2]` (Z) is self's own +0x68 field (the SAME "1.0f default" field
 * game/DrawActiveWidgetRecords.c's own SetChannelMtx matrix and
 * game/DrawWidgetBoxMesh.c's own vertex Z both already use), set once and
 * never changed.
 *
 * Finally calls `MaybeSetSlotOption(1, 1, 1)` once, unconditionally, after
 * the whole grid.
 *
 * NonMatching: first-time decompile of a large (0x37C-byte), GX-state-heavy
 * function with a genuine Gekko paired-single GQR2 quantize/dequantize
 * island (see kero_ps_math_asm_blocks memory - hand-transcribed as inline
 * asm rather than chased as portable C, same as the cluster's own
 * precedent). Real control flow, every callee/argument, the packed-color
 * blend, the packed-glyph-entry bitfield layout, and the shadow double-draw
 * are all confirmed via ground-truth disasm cross-check (not m2c-only
 * guesses - m2c's own cold read mis-inferred DrawWidgetGlyphQuad's own position
 * argument as 2 float register args rather than a by-reference pointer,
 * corrected above). objdiff-cli's own side-by-side diff confirms every
 * instruction from the first real call (BindTextTexture) onward is the
 * SAME shape/order as retail (identical opcodes, identical immediate
 * args, identical callees) - the entire residual is retail using ONE more
 * non-volatile GPR (`stmw r23,...` vs this compile's `stmw r24,...`) and a
 * correspondingly larger (0x90 vs 0x80) stack frame, i.e. a real -O4
 * register-pressure tie-break, not a logic difference. Tried: merging the
 * separate x/y/z/colStep/rowStep locals into one contiguous 5-float array
 * matching retail's own confirmed contiguous stack layout (real
 * improvement, 78.67% -> 86.68%), re-adding self's own +0x7c dead-store
 * word from the shadow-draw branch as an explicit local (no effect - MWCC
 * dead-code-eliminates it regardless), and a spare unused 6th array slot
 * (no effect). Not chased further given the function's size, same
 * judgment call as game/DrawWidgetBoxMesh.c's own 49.67% landing.
 */
void DrawWidgetGlyphGrid(void *self, void *fontAtlasArg, void *table) {
    u8 *rec = (u8 *) self;
    FontAtlasContext *atlas = (FontAtlasContext *) fontAtlasArg;
    u32 color;
    /* {x, y, z, colStep, rowStep} - matches retail's own confirmed
     * contiguous sp0x20-sp0x30 stack layout (ground-truth disasm). */
    f32 local[5];
    u8 **glyphGrid = (u8 **) *(void **) (rec + 0x24);
    s32 row;

    if (*(u16 *) (rec + 0x20) & 0x80) {
        f32 tint[4];
        u32 packedColor = *(u32 *) (rec + 0x38);

        {
            register void *pIn = &packedColor;
            register f32 *pOut = tint;
            register f32 *pConst = lbl_8029BFFC;
#ifdef __MWERKS__ // clang-format off
            ASM {
                psq_l  f2, 0(pIn), 0, 2
                psq_l  f1, 2(pIn), 0, 2
                psq_l  f0, 0(pConst), 0, 0
                ps_mul f2, f2, f0
                ps_mul f1, f1, f0
                psq_st f2, 0(pOut), 0, 0
                psq_st f1, 8(pOut), 0, 0
            }
#endif // clang-format on
        }

        MulVec4InPlace(tint, (f32 *) (rec + 0x50));

        {
            register f32 *pIn = tint;
            register f32 *pConst = g_colorQuantizeScale255;
            register void *pOut = &color;
#ifdef __MWERKS__ // clang-format off
            ASM {
                psq_l  f2, 0(pIn), 0, 0
                psq_l  f0, 0(pConst), 0, 0
                psq_l  f1, 8(pIn), 0, 0
                ps_mul f2, f2, f0
                ps_mul f1, f1, f0
                psq_st f2, 0(pOut), 0, 2
                psq_st f1, 2(pOut), 0, 2
            }
#endif // clang-format on
        }
    } else {
        color = *(u32 *) (rec + 0x38);
    }

    BindTextTexture((s32) atlas->textureId);
    SetChannelParams(0, 8, 1);
    SetChannelParams(2, 8, 1);
    SetTevOrderChannel(0, 4);
    MaybeSetSlotOption(1, 1, 4);
    MaybeSetSlotOption(1, 4, 3);
    MaybeSetSlotOption(1, 6, 1);
    MaybeSetSlotOption(2, 1, 1);
    MaybeSetSlotOption(2, 4, 1);
    SetRenderOption(RENDER_OPTION_TEV_COLOR2, color);
    SetTevColorIn(1, 0xf, 0, 6, 0xf);
    MaybeResetTevStage(0);
    MaybeSetTevStageParam(0, 9, 1, 1, 4, 0);
    MaybeSetTevStageParam(0, 0xd, 1, 1, 3, 0xe);
    MaybeSetTevStageParam(0, 0xb, 1, 1, 5, 0);
    MaybeFlushChannelState();

    local[3] = (f32) *(s16 *) (rec + 0x18);
    local[1] = (f32) (s8) rec[0x1d];
    local[2] = *(f32 *) (rec + 0x68);
    local[4] = (f32) *(s16 *) (rec + 0x1a);

    for (row = 0; row < *(u8 *) (rec + 0x11); row++) {
        s32 col;

        local[0] = (f32) (s8) rec[0x1c];

        for (col = 0; col < *(u8 *) (rec + 0x10); col++) {
            u8 *glyphEntry = *glyphGrid;
            glyphGrid++;

            if (glyphEntry != NULL) {
                u32 packed = *(u32 *) glyphEntry;
                u8 advance = glyphEntry[3];
                s16 v = (s16) (((packed >> 8) & 0xfff) * atlas->atlasCellHeight);
                s16 u = (s16) (((packed >> 20) & 0xfff) * atlas->atlasCellWidth);

                local[3] = (f32) advance;

                if (*(u16 *) (rec + 0x20) & 1) {
                    local[0] += 1.0f;
                    local[1] += 1.0f;
                    DrawWidgetGlyphQuad(atlas, (GlyphQuadCursor *) local, u, v);
                    local[0] -= 1.0f;
                    local[1] -= 1.0f;
                }
                DrawWidgetGlyphQuad(atlas, (GlyphQuadCursor *) local, u, v);
            }

            local[0] += local[3];
        }

        local[1] += local[4];
    }

    MaybeSetSlotOption(1, 1, 1);
}
