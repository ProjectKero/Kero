#include <dolphin/types.h>
#include "game/Message.h"
#include "game/DrawEngineFlush.h"
#include "game/MessageChannelParams.h"
#include "game/TevStageSetters.h"
#include "game/RenderPipelineState.h"
#include "game/game.h"
#include "game/DrawWidgetGlyphGrid.h"
#include "game/DrawWidgetGlyphQuad.h"
#include "game/MulVec4InPlace.h"
#include <dolphin/gx.h>
#include "game/DrawWidgetBoxMesh.h"
#include "game/SharedConstants.h"
#include <string.h>
#include "m2c_macros.h"
#include <stdio.h>
#include "game/PlayUISound.h"
#include "game/ResolveRelOffsetEntry.h"
#include "game/Scene.h"
#include "game/GetGlyphTableEntry.h"
#include "game/GameHeap.h"
#include <game/GameHeap.h>
#include "game/WidgetRecord.h"
#include "game/AllocWidgetRecord.h"
#include "game/ResetResourceSlotToUnloaded.h"
#include <dolphin/mtx.h>
#include "game/GameState.h"
#include "game/Mtx44Identity.h"
#include "game/SetChannelMtx.h"
#include "game/MtxRowConcat.h"
#include "game/fn_8012D7E0.h"
#include "game/DrawActiveWidgetRecords.h"
#include "game/AlignedMtx44.h"
#include "game/fn_800BB594.h"
#include "game/AdvanceMessageTypewriter.h"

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
 * @note Match: 86.68% (fuzzy) (real compiled size 868 vs retail's 892 bytes;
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

/**
 * @note Address: 0x800B9FA8
 * @note Size: 0x1BC
 * @note Match: 97.12% (fuzzy) (25/91 raw words differ; a pure register-
 *       allocation tie-break, not a logic gap - see residual note below)
 *
 * The real per-glyph single-quad GX emission primitive for the widget/
 * text-box typewriter's glyph grid - called as
 * `DrawWidgetGlyphQuad(atlas, cursor, u, v)` from
 * game/DrawWidgetGlyphGrid.c's own per-cell loop (twice per cell, offset by
 * 1px, for the shadow double-draw case - see that file's own top comment).
 * Real 4-argument signature confirmed via ground-truth disasm: exactly 4
 * GPR args are saved into non-volatile registers in the prologue (r3->r28
 * `atlas`, r4->r29 `cursor`, r5->r30 `u`, r6->r31 `v`).
 *
 * `cursor` is a pointer into the CALLER's own stack frame, read as a real
 * GlyphQuadCursor (see that struct's own comment in
 * include/game/DrawWidgetGlyphQuad.h for why the trailing `color` field is
 * safe to read past the caller's nominal 5-float array).
 *
 * First computes `duU`, the UV-space X advance for this glyph: `(s16)
 * (cursor->advance * (f32) atlas->atlasCellWidth)` (real disasm-confirmed
 * float-multiply + `fctiwz` truncate, then a genuine s16 truncate/re-
 * extend - retail's own `extsh` on the converted value confirms the real
 * type is s16, not s32; MWCC's own standard int<->float "magic double"
 * bias sequence for the `(f32)s16` conversion of `atlas->atlasCellWidth`,
 * not hand-written asm). Then issues ONE `GXBegin(GX_QUADS, GX_VTXFMT0, 4)`
 * for this single glyph's quad and streams 4 vertices directly to the GX
 * FIFO (GXPosition3f32 + GXColor4u8 + GXTexCoord2s16 per vertex, real
 * args/order confirmed via disasm - `cursor->color`'s 4 bytes are re-read
 * from memory at every single GXColor4u8 call, never hoisted into locals,
 * matching retail's own instruction-for-instruction shape) in TL/TR/BR/BL
 * order:
 *   - TL: pos=(x,        y,             z), uv=(u,      v)
 *   - TR: pos=(x+advance, y,             z), uv=(u+duU,  v)
 *   - BR: pos=(x+advance, y+rowStep,     z), uv=(u+duU,  v+atlas->unk2A)
 *   - BL: pos=(x,         y+rowStep,     z), uv=(u,      v+atlas->unk2A)
 * `atlas->unk2A` (a raw s16 field, NOT scaled/multiplied - unlike the U
 * axis) is added directly to `v` for the bottom-edge V coordinate, real
 * disasm-confirmed asymmetry with the U axis (whose delta is a real
 * per-glyph-advance-scaled computation, `duU` above) - same shape as
 * game/DrawTextGlyphs.c's own DrawGlyphQuadsForAtlas, which uses the SAME
 * FontAtlasContext fields (atlasCellWidth feeds its own params->unk8 scale,
 * unk2A feeds params->unkA directly) for the exact same TL/TR/BR/BL 4-
 * vertex shape, just against a precomputed DrawGlyphParams instead of
 * reading atlas fields directly per call.
 *
 * NonMatching: first-time decompile of a large (0x1BC-byte) direct-GX-FIFO
 * vertex-streaming function. objdiff-cli's own side-by-side diff confirms
 * every instruction is the SAME shape/order/register as retail (same 5
 * non-volatile GPR assignments r27-r31, same `duU`-before-`GXBegin`
 * scheduling, same per-vertex re-read pattern) with ONE exception: the
 * scratch volatile register MWCC picks to hold the GX FIFO's high address
 * (0xCC01____) - retail uses r6, this compile uses r4 - which cascades
 * into a second, dependent register choice (retail keeps `v`'s sign-
 * extension alive in r7 across both V3/V4 uses; this compile reuses r3).
 * Tried: computing `duU` as s32 vs s16 (s16 was required and IS correct -
 * see above), hoisting vs. not hoisting `x+advance`/`y+rowStep`/`v+unk2A`
 * into named locals (not hoisting matches retail and is used here),
 * declaration-order swaps between `colorBytes`/`duU`, and inlining the
 * color-byte pointer expression directly instead of a named local - none
 * of these moved the r4-vs-r6 choice. A decomp-permuter run (genetic
 * mode, ~300 iterations before being stopped) found only degraded-further
 * candidates or candidates reaching this same 25-raw-word residual via
 * semantically-empty perturbations (a dead `new_var` assignment, a
 * `v & 0xFFFFFFFFFFFFFFFFu` no-op mask, a pointless `(long)` cast) with no
 * plausible basis in retail's real source and no full byte-match found -
 * not landed. Same class of residual as game/DrawWidgetGlyphGrid.c's own
 * 86.68% (a genuine -O4 register-allocation tie-break), not chased
 * further.
 */
void DrawWidgetGlyphQuad(FontAtlasContext *atlas, GlyphQuadCursor *cursor, s16 u, s16 v) {
    u8 *colorBytes = (u8 *) &cursor->color;
    s16 duU = (s16) (cursor->advance * (f32) atlas->atlasCellWidth);

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);

    GXPosition3f32(cursor->x, cursor->y, cursor->z);
    GXColor4u8(colorBytes[0], colorBytes[1], colorBytes[2], colorBytes[3]);
    GXTexCoord2s16(u, v);

    GXPosition3f32(cursor->x + cursor->advance, cursor->y, cursor->z);
    GXColor4u8(colorBytes[0], colorBytes[1], colorBytes[2], colorBytes[3]);
    GXTexCoord2s16((s16) (u + duU), v);

    GXPosition3f32(cursor->x + cursor->advance, cursor->y + cursor->rowStep, cursor->z);
    GXColor4u8(colorBytes[0], colorBytes[1], colorBytes[2], colorBytes[3]);
    GXTexCoord2s16((s16) (u + duU), (s16) (v + atlas->unk2A));

    GXPosition3f32(cursor->x, cursor->y + cursor->rowStep, cursor->z);
    GXColor4u8(colorBytes[0], colorBytes[1], colorBytes[2], colorBytes[3]);
    GXTexCoord2s16(u, (s16) (v + atlas->unk2A));
    GXEnd();
}

/* A row of 3 (u,v) atlas cell-origins - real byte layout confirmed via
 * direct DOL read at .data:0x80250000 (already declared `u8[0x24]`
 * elsewhere - see game/sweep_data/sweep_data_8024B138.c's own comment):
 * 9 total {s16 u, s16 v} pairs forming a 3x3 grid at u={0,8,0x10},
 * v={0,0x10,0x20} - a classic 3-column x 3-row "cap/repeat/cap" texture-
 * atlas lookup table for a 9-slice-scaled UI panel (left/middle/right
 * column styles x top/middle/bottom row styles). */
typedef struct BoxMeshTileUV {
    s16 u;
    s16 v;
} BoxMeshTileUV;

extern u8 lbl_80250000[0x24];


/* One row-band's worth of quads (up to `cols` 16-unit grid columns, drawn 2
 * at a time as 32-unit-wide quads except a genuine odd-leftover last column
 * which is drawn 16-unit-wide) - written as a macro (not a shared static
 * function) because ground-truth disasm confirms retail really did fully
 * duplicate this same ~20-instruction quad-emission body inline at each of
 * its 4 real call sites below (no shared `bl` target anywhere in this
 * function besides the TEV-setup calls at the very top) - a genuine
 * project-precedented "branch duplication" case (see
 * kero_branch_duplication_pattern memory), not an oversight. Each quad's 4
 * vertices are emitted bottom-left/top-left-equivalent order (X0,y0),
 * (X1,y0),(X1,y1),(X0,y1) with GXPosition3f32 (world X/Y/`z`) +
 * GXTexCoord2s16 (the table's own u/v, offset by +0x400/+0x800 for the far
 * X edge and +0x1000 for the far Y edge - real confirmed per-vertex
 * offsets, exact atlas-texel meaning beyond that unconfirmed). Which of the
 * table's 3 {u,v} entries is used advances left->middle->right exactly
 * twice per row (on the first column and again on the last-or-second-to-
 * last column), regardless of the real column count - real confirmed
 * control flow via ground-truth disasm/rawdiff cross-check. */
#define DRAW_BOX_MESH_ROW(tileRowBase, y0Init, y1Init, colsVal, zVal)        \
    do {                                                                     \
        const BoxMeshTileUV *tile__ = (tileRowBase);                         \
        f32 x__ = 0.0f;                                              \
        f32 y0__ = (y0Init);                                                 \
        f32 y1__ = (y1Init);                                                 \
        s32 col__;                                                           \
        for (col__ = 0; col__ < (colsVal); col__ += 2) {                     \
            s32 remaining__ = (colsVal) -col__;                              \
            s32 lastCol__ = (remaining__ == 3);                              \
            f32 step__ = lastCol__ ? 16.0f : 32.0f;            \
            s16 u0__ = tile__->u;                                            \
            s16 v0__ = tile__->v;                                            \
            s16 u1__ = (s16) (u0__ + (lastCol__ ? 0x400 : 0x800));           \
            s16 v1__ = (s16) (v0__ + 0x1000);                                \
            f32 x1__ = x__ + step__;                                         \
                                                                               \
            GXPosition3f32(x__, y0__, (zVal));                               \
            GXTexCoord2s16(u0__, v0__);                                      \
            GXPosition3f32(x1__, y0__, (zVal));                              \
            GXTexCoord2s16(u1__, v0__);                                      \
            GXPosition3f32(x1__, y1__, (zVal));                              \
            GXTexCoord2s16(u1__, v1__);                                      \
            GXPosition3f32(x__, y1__, (zVal));                               \
            GXTexCoord2s16(u0__, v1__);                                      \
                                                                               \
            if (col__ == 0 || remaining__ == 4 || remaining__ == 3) {        \
                tile__++;                                                    \
            }                                                                \
            x__ = x1__;                                                      \
        }                                                                    \
    } while (0)

/**
 * @note Address: 0x800BA164
 * @note Size: 0x604
 * @note Match: 48.23% (fuzzy)
 *
 * The tiled 9-slice background-panel mesh draw step for the shared widget/
 * text-box widget record manager (see game/AllocWidgetRecord.c's own
 * top comment for the record layout) - called as
 * `DrawWidgetBoxMesh(record + 0x10)` from game/DrawActiveWidgetRecords.c's own
 * per-frame draw loop, immediately after that function's own
 * `BindTextTexture(texId)` call and immediately before it dispatches
 * through the per-record glyph-draw function-pointer table (lbl_8024FFF0) -
 * i.e. this draws the panel/box BACKGROUND that the typewriter's glyphs are
 * then drawn on top of, using the SAME already-bound texture atlas. Real
 * 1-arg `void` signature confirmed via ground-truth disasm (only `r3` is
 * live into the very first real instruction).
 *
 * `self` is the exact same `record + 0x10` sub-pointer
 * game/AdvanceMessageTypewriter.c's own `self` argument uses. Only 2 of its
 * fields are read here (both already-documented `record`-relative fields,
 * confirmed via this function's own disasm to be numerically the same
 * bytes game/DrawActiveWidgetRecords.c already documents):
 *   - self+4/self+6 (= record's own +0x14/+0x16 "rounded-up box width/
 *     height" fields, per game/AllocWidgetRecord.c's own doc): converted to
 *     a 16-unit cell grid via `(size + 15) / 16` (real ceiling-divide
 *     idiom, confirmed via disasm) - `cols`/`rows` below
 *   - self+0x68 (= record's own +0x78 "1.0f default" field, per
 *     game/DrawActiveWidgetRecords.c's own doc - that function uses this
 *     SAME field as a world-space Z position for its own SetChannelMtx
 *     matrix): here it's added to the pooled constant 0.1f
 *     (`0.1f`) to form the Z coordinate of every emitted vertex
 *     below - a second, real, disasm-confirmed use of that same field
 *     (plausibly still "Z position", just biased by a small constant
 *     offset to avoid z-fighting with whatever this box is drawn against;
 *     no stronger claim made).
 *
 * Sets up TEV stage 0 for a textured, vertex-colorless quad draw
 * (MaybeResetTevStage(0), 2x MaybeSetTevStageParam, MaybeFlushChannelState -
 * real args confirmed via disasm), then issues ONE
 * `GXBegin(GX_QUADS, GX_VTXFMT0, nverts)` for the WHOLE mesh, where
 * `nverts = ((rows+1)/2) * ((cols+1)/2) * 4` (real formula confirmed via
 * disasm - `rows`/`cols` grid cells are drawn 2-at-a-time as 32-unit-wide/
 * tall "super-cell" quads, so the real quad count is
 * `ceil(rows/2) * ceil(cols/2)`, times 4 vertices each).
 *
 * Draws the grid as 4 real row-bands, top to bottom, using the shared
 * DRAW_BOX_MESH_ROW column-loop (see its own comment above) with the
 * lbl_80250000 atlas table's own row 0 (top)/row 1 (middle)/row 2 (bottom)
 * 3-entry groups:
 *   - one top-cap row-band (32 units tall, table row 0);
 *   - a real loop of full 32-unit-tall middle row-bands (table row 1,
 *     "repeat" style) while there are at least 3 more grid-rows left
 *     to account for (mirrors the column loop's own "process 2 at a time"
 *     idiom on the row axis);
 *   - if that loop's own row-counter lands EXACTLY 3 grid-rows short (i.e.
 *     `rows` was odd), one extra HALF-height (16-unit-tall) leftover
 *     middle-style row-band (same table row 1) - the row-axis mirror of
 *     the column loop's own single-leftover-column case;
 *   - one final bottom-cap row-band (32 units tall, table row 2).
 * All real control flow (the `remaining==3`/`remaining==4`/`col==0` table-
 * advance conditions, the exact `+0x400`/`+0x800`/`+0x1000` texcoord
 * offsets, the top/middle-loop/leftover/bottom row-band structure and which
 * table row each uses) is confirmed via ground-truth disasm and m2c's own
 * structural read of build/GKREB2/asm/auto_01_800B9C2C_text.s.
 *
 * NonMatching (49.67% fuzzy; real compiled size 1204 bytes vs retail's
 * 1540): this is a first-time decompile of a very large (0x604-byte),
 * heavily hand-unrolled direct-GX-FIFO vertex-streaming function - m2c
 * could read its structure (confirming the algorithm above) but, as
 * expected for a function this size/shape, produced an unrecognizable
 * temp-soup rather than anything portable directly. Written here as
 * genuine, behaviorally-exact structured C (real `for` loops + one shared
 * macro instead of 4 hand-copied unrolled blocks) rather than a literal
 * transliteration of retail's own instruction-for-instruction unrolling.
 * raw_bytes_match confirms the ENTIRE prologue, both MaybeSetTevStageParam
 * calls, MaybeFlushChannelState, the real nverts formula, and the GXBegin
 * call itself are byte-identical to retail (every relocation/callee up
 * through +0xb4 matches) - real behavior (vertex count, position/texcoord
 * values, draw order, which atlas table row each row-band uses) is fully
 * confirmed correct via the disasm cross-check above. The divergence
 * starts exactly where the per-row/per-column quad emission begins
 * (+0xb8): MWCC's own -O4 loop unrolling does not reproduce retail's exact
 * fully-unrolled/scheduled shape byte-for-byte from a plain `for` loop,
 * and literally re-duplicating all 4 row-band blocks by hand to chase a
 * byte match was judged not worth it for a function this size - see
 * kero_no_stopping_points / this project's own precedent for landing large
 * hand-derived functions with an honest partial/behavioral match (e.g.
 * game/AdvanceMessageTypewriter.c's own 73.5%).
 */
void DrawWidgetBoxMesh(void *self) {
    u8 *rec = (u8 *) self;
    s32 boxWidth = *(s16 *) (rec + 4);
    s32 boxHeight = *(s16 *) (rec + 6);
    s32 cols = (boxWidth + 15) / 16;
    s32 rows = (boxHeight + 15) / 16;
    s32 nverts = ((rows + 1) / 2) * ((cols + 1) / 2) * 4;
    f32 z;
    const BoxMeshTileUV *table;
    f32 y0;
    f32 y1;
    s32 rowLimit;
    s32 row;

    MaybeResetTevStage(0);
    MaybeSetTevStageParam(0, 9, 1, 1, 4, 0);
    MaybeSetTevStageParam(0, 0xd, 1, 1, 3, 0xe);
    MaybeFlushChannelState();

    GXBegin(GX_QUADS, GX_VTXFMT0, nverts);

    y0 = 0.0f;
    table = (const BoxMeshTileUV *) lbl_80250000;
    z = 0.1f + *(f32 *) (rec + 0x68);
    y1 = y0 + 32.0f;
    DRAW_BOX_MESH_ROW(&table[0], y0, y1, cols, z);
    y0 = y1;

    rowLimit = rows - 3;
    for (row = 2; row < rowLimit; row += 2) {
        y1 = y0 + 32.0f;
        DRAW_BOX_MESH_ROW(&table[3], y0, y1, cols, z);
        y0 = y1;
    }

    if (row == rowLimit) {
        y1 = y0 + 16.0f;
        DRAW_BOX_MESH_ROW(&table[3], y0, y1, cols, z);
        y0 = y1;
    }

    y1 = y0 + 32.0f;
    DRAW_BOX_MESH_ROW(&table[6], y0, y1, cols, z);
    GXEnd();
}

/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */

/* INVESTIGATED, not graduated (2026-09 sweep-depth pass): 11 bl callers
 * (0x80045828/0x80082954/0x8008495c/0x8009b664/0x8009b95c/0x8009bcd4/
 * 0x8009bf98/0x8009c1d8/0x8009c42c/0x8009d4f0/0x8009f438), all still
 * undecompiled, no independently-landed context to borrow. Likely a
 * SIBLING of game/DrawableQuadSetters.c's own cluster (see that file's
 * comment for the full writeup, now graduated - a callback-driven
 * drawable quad object whose draw callback binds a texture via
 * game/MessageTextureCache.c's real BindTextTexture and draws it with
 * DrawQuad): this function zeroes a pixel-sized buffer at +0x24 (memset,
 * size = +0x10 * +0x11 * 4 - i.e. "cell width" * "cell height" * 4
 * bytes/pixel, the same +0x10/+0x11 fields DrawableQuadSetters.c's own
 * fn_800BAF34 uses to compute an aligned row stride) and touches the
 * SAME +0x20 flags halfword that cluster's fn_8006F690 caller also sets
 * a bit in (clears bit 0x200 here vs sets bit 0x400 there - different
 * bits, same field, consistent with 2 different init/reset paths for the
 * same struct type rather than 2 different structs). +0x24 is confirmed
 * to be a POINTER (memset's own target, not inline storage) to a
 * separately-allocated CPU-side pixel buffer sized in whole 4-byte
 * (RGBA8-shaped) pixels - consistent with a small dynamically-rendered
 * texture (e.g. a glyph/text cache tile) rather than a generic geometry
 * buffer, reinforcing DrawableQuadSetters.c's "message/text-cache
 * texture" reading over an earlier, weaker "render-target" guess.
 * Checked against game/GetTextureCacheSlot.h's own message-tex-cache
 * slot layout (base+index*0x24+0x14, a tight 0x24-byte stride) - NOT the
 * same struct, since this function's own field 0x82 access requires a
 * struct considerably larger than 0x24 bytes; a distinct, larger
 * "drawable tile" struct that happens to serve a similar purpose.
 * Not confirmed as literally the same struct/caller chain as
 * DrawableQuadSetters.c's cluster though - fn_800BA768's own 11 callers
 * are a disjoint set from fn_8006F690, and none are decompiled yet. */
void fn_800BA768(void *arg0) {
    memset((void *) M2C_FIELD(arg0, s32 *, 0x24), 0, M2C_FIELD(arg0, u8 *, 0x10) * M2C_FIELD(arg0, u8 *, 0x11) * 4);

    M2C_FIELD(arg0, u8 *, 0x12) = (u8) M2C_FIELD(arg0, u8 *, 0x14);

    M2C_FIELD(arg0, s16 *, 0x82) = (s16) (M2C_FIELD(arg0, u8 *, 0x14) * M2C_FIELD(arg0, s16 *, 0x18));

    M2C_FIELD(arg0, s8 *, 0x13) = 0;

    M2C_FIELD(arg0, u16 *, 0x20) = (u16) (M2C_FIELD(arg0, u16 *, 0x20) & 0xFFFFFDFF);

    M2C_FIELD(arg0, s32 *, 0x34) = 0;

    M2C_FIELD(arg0, s32 *, 0x30) = 0;

    M2C_FIELD(arg0, s16 *, 0x2E) = 0;

    M2C_FIELD(arg0, s16 *, 0x2C) = 0;

}

/* Auto-integrated by tools/m2c_sweep.py: byte-exact match confirmed by
 * objdiff against the retail DOL. Real name/struct layout unconfirmed -
 * treat "fn_"/arg0 as placeholders, not verified beyond the offsets this
 * function itself touches. */
void fn_800BA7E8(void *arg0, u32 arg1, s32 arg2) {
    *(s32 *) ((u8 *) arg0 + 0x28) = arg2;
    if (*(u32 *) ((u8 *) arg0 + 0x30) != 0) {
        *(u32 *) ((u8 *) arg0 + 0x34) = arg1;
        *(s16 *) ((u8 *) arg0 + 0x2E) = 0;
    } else {
        *(u32 *) ((u8 *) arg0 + 0x30) = arg1;
        *(s16 *) ((u8 *) arg0 + 0x2C) = 0;
    }
}

/**
 * @note Address: 0x800BA818
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Writes `value` into whichever of 2 slots (+0x30/+0x34, both u32) is still
 * "empty" (0), and zeroes that slot's own s16 companion field (+0x2C/+0x2E
 * respectively) - a simple "first empty of 2" pending-value store. 19 direct
 * `bl` callers scattered across a wide address range (0x800452C8 onward) - a
 * generic, widely-used utility, not tied to any one subsystem.
 */
void MaybeStoreDualSlotValue(void *ctx, u32 value) {
    u32 *slot = (u32 *) ctx;

    if (slot[0xC] != 0) {
        slot[0xD] = value;
        *(s16 *) ((u8 *) ctx + 0x2E) = 0;
        return;
    }
    slot[0xC] = value;
    *(s16 *) ((u8 *) ctx + 0x2C) = 0;
}

/* Pooled sprintf format-string cluster - real bytes confirmed via direct
 * retail DOL read at .sdata2:0x8029EDCC/D0/D4/D8 ("%d\0\0" / "%u\0\0" /
 * "%c\0\0" / "%.3f\0", sizes 3/3/3/5 matching symbols.txt exactly). */
extern const char lbl_8029EDCC[3]; /* "%d" */
extern const char lbl_8029EDD0[3]; /* "%u" */
extern const char lbl_8029EDD4[3]; /* "%c" */
extern const char lbl_8029EDD8[5]; /* "%.3f" */

/* game/GetGlyphTableEntry.c - no dedicated header yet, only local extern
 * declarations exist at each of its (still few) call sites. */

/**
 * @note Address: 0x800BA844
 * @note Size: 0x61C
 * @note Match: 74.41% (fuzzy)
 *
 * The record's own per-frame "reveal one more character" typewriter step
 * for the widget record manager's text/message job type (see
 * game/fn_800BB594.c's own top comment for the shared manager layout -
 * this function is called as `AdvanceMessageTypewriter(record + 0x10,
 * flags, dt)` once that record's own countdown timer hits 0). `dt` is real per the
 * caller's own confirmed signature but is never actually read anywhere in
 * this function's body - confirmed via full ground-truth disasm (no `f1`
 * use anywhere except a local vararg's OWN `%f`-case float, unrelated to
 * the parameter).
 *
 * `arg0` points at a private, previously-unidentified typewriter/text-box
 * state block (distinct from the outer manager record's own fields the
 * caller reads - none of ITS offsets below are related to that record's
 * +0x30/+0x34/+0x40/etc fields the caller already documents):
 *   +0x10/+0x11: glyph-layout grid width/height (columns/rows)
 *   +0x12/+0x13: current column/row cursor into that grid
 *   +0x14: current row's character capacity (0 means "unset"; a control
 *     code can freeze/toggle it to the current column)
 *   +0x18: per-glyph pixel advance used for row pixel-width accounting
 *   +0x1e: max characters revealed per call (the "processed" budget)
 *   +0x1f: font atlas index, passed to SetFontAtlas every call
 *   +0x20: persistent bitfield flags (bits 0x2/0x200/0x400/0x4000/0x8000
 *     confirmed read/written here; real per-bit meaning beyond the
 *     control-code effects below unconfirmed)
 *   +0x22: mirrors +0x78 on every return (also used as transient control-
 *     code scratch mid-call)
 *   +0x24: row-major array of resolved glyph-table-entry pointers
 *     (rows*cols slots, 4 bytes each - the actual typewriter "reveal
 *     buffer" GetGlyphTableEntry's own results are stored into)
 *   +0x28: a raw, manually-advanced 4-byte-stride vararg cursor consumed
 *     by the %d/%u/%c/%f/%s/%S format codes below (not initialized here)
 *   +0x2c/+0x2e: current/saved read cursor into the active text buffer
 *   +0x30/+0x34: current/saved (one level of nesting) text buffer pointer
 *     - a %-format substitution pushes the current buffer here and swaps
 *     in either +0x84 (an internal sprintf scratch buffer) or a resolved
 *     string pointer; hitting that sub-buffer's own NUL pops back
 *   +0x82: accumulated row pixel width, checked against
 *     (+0x10 columns * +0x18 advance) for line-wrap
 *   +0x84: internal sprintf() scratch destination for the numeric/char
 *     format codes
 *
 * Reads one byte at a time from the active buffer (+0x30) at cursor
 * (+0x2c), advancing it, and dispatches on the byte value:
 *   - 0x00 (NUL): if a saved parent buffer (+0x34) exists, pops back to
 *     it (restoring +0x30/+0x2c from +0x34/+0x2e) and keeps going;
 *     otherwise this is real end-of-message - sets +0x20 bit 0x4000 and
 *     rewinds the cursor by 1 (so it re-hits this same NUL forever) the
 *     first time, or (once already marked, or once the caller's own
 *     `flags & 0xf70` is set) also handles a row/column overflow check
 *     (playing UI sound 0x181 via MaybePlayUISound if +0x12 > +0x14) and
 *     NULLs out +0x30.
 *   - 0x0b: a "wait for the caller's own `flags & 0x340`" gate control
 *     code - stalls (rewinds 1 byte and returns immediately) until that
 *     flag is set, then clears +0x20 bit 0x4000, optionally sets bit 0x2
 *     (if `flags & 0x200`), and does the same +0x12/+0x14 overflow check.
 *   - 0x0d: sets +0x20 bit 0x200, then falls through to the normal glyph
 *     render path below (still rendered as a visible character).
 *   - 0x0e: toggles the row-capacity freeze - if +0x14 is 0, sets it to
 *     the current column (+0x12); otherwise clears it back to 0.
 *   - 0x0f: reads one more control byte and dispatches: 0 stores it
 *     (sign-extended) into +0x22; 1 either continues (if `flags & 0xf70`)
 *     or un-reads both control bytes and stops; 2 clears the whole
 *     +0x24 glyph grid and resets column/row/+0x82 (clearing +0x20 bit
 *     0x200) then stops; 3 skips 2 more bytes then stops; anything else
 *     stops without side effects. "Stops" here means finishing this call
 *     without falling into the normal per-iteration budget accounting
 *     (goes straight to the shared +0x78->+0x22 sync-and-return tail).
 *   - 0x25 ('%'): a printf-style format-code prefix. A second '%' is a
 *     literal escaped percent (rendered as a glyph). Otherwise the next
 *     byte selects one of a real 35-entry (`'S'..'u'`) function-pointer
 *     jump table (jumptable_80250024): 'S' substitutes a raw `char*`
 *     vararg directly as the new active buffer (no formatting); 'd'/'u'/
 *     'c'/'f' sprintf() the next vararg into the +0x84 scratch buffer via
 *     the pooled "%d"/"%u"/"%c"/"%.3f" format strings above and swap it
 *     in; 's' resolves the next vararg through
 *     `ResolveRelOffsetEntry((s32) g_scene->eventRecords, arg)`
 *     and swaps in ITS return value directly as the new buffer (some
 *     kind of actor-name/label substitution); any other letter is
 *     unrecognized - the '%' itself is rendered as a literal glyph and
 *     the letter byte is un-read so the next call processes it fresh.
 *   - anything else (0x01-0x0a, 0x0c, and every unrecognized %-letter):
 *     falls into the shared glyph-render path - GetGlyphTableEntry(atlas,
 *     charCode); if it resolves, stores the entry pointer into the
 *     +0x24 grid at [row*cols+col], advances column, and accumulates the
 *     entry's own advance byte (`entry[3]`) into +0x82.
 *
 * After rendering (or skipping) a glyph, checks for line-wrap: unless
 * +0x20 bit 0x200 forces it, wraps only once +0x82 reaches (+0x10 *
 * +0x18); wrapping resets column to +0x14, resets +0x82 to
 * (+0x14 * +0x18), advances the row, and - once the row count overflows
 * +0x11 - shifts the whole +0x24 grid up by one row (memcpy) and clears
 * the new last row (memset). Whether or not a wrap happened, the
 * per-call "processed" iteration budget (bounded by +0x1e) either
 * increments normally, or resets to 0 (effectively granting another full
 * budget) whenever +0x20 bit 0x402 is set or the caller's own
 * `flags & 0x240` is nonzero - i.e. those conditions make this call
 * reveal characters continuously instead of pacing one (or +0x1e) at a
 * time. Every return path syncs +0x22 from +0x78 first, except the two
 * "stop early" exits noted above (real end-of-message, and the 0x0b
 * stall gate), which return directly without that sync.
 *
 * NonMatching (73.5% fuzzy per report.json): a large, mechanical
 * block-for-block transliteration of every branch in the real disasm
 * (including the exact rlwinm bit-clear masks and the real
 * jumptable_80250024 case set) - m2c could not decompile this function at
 * all (its own `bctr` jump-table decode fails without a matching context
 * entry for jumptable_80250024's cross-TU home in sweep_data_8024B138.c),
 * so this was hand-derived directly from ground-truth disasm. Every
 * branch target/callee/relocation is confirmed correct via raw_bytes_match
 * cross-checking against the real disasm; the residual is register
 * allocation (a systematic register-class shift throughout, e.g. self in
 * r24 vs r25) plus a handful of remaining instruction-selection/argument-
 * evaluation-order tie-breaks (e.g. the glyph-grid store uses a plain
 * `add`+`stw` here where retail folds it into one `stwx`) - not chased
 * further given the function's size and this project's own precedent for
 * accepting an honest partial match on a first-cut landing this large.
 */
void AdvanceMessageTypewriter(void *arg0, s32 flags, f32 dt) {
    u8 *self = (u8 *) arg0;
    void *atlas = SetFontAtlas(self[0x1f]);
    s32 flags340 = flags & 0x340;
    s32 flagsF70 = flags & 0xf70;
    s32 flags240 = flags & 0x240;
    s32 flags200 = flags & 0x200;
    s32 processed = 0;
    s32 curChar;

    goto L_800BAE38;

L_800BA880:
    {
        u16 cursor = *(u16 *) (self + 0x2c);
        u8 *buf = *(u8 **) (self + 0x30);
        *(u16 *) (self + 0x2c) = cursor + 1;
        curChar = buf[cursor];
    }
    switch (curChar) {
    case 0xd:
        goto L_800BA9EC;
    case 0xb:
        goto L_800BA97C;
    case 0:
        goto L_800BA8D8;
    case 0x25:
        goto L_800BAB08;
    case 0xf:
        goto L_800BAA20;
    case 0xe:
        goto L_800BA9FC;
    default:
        goto L_800BAD0C;
    }

L_800BA8D8:
    {
        u8 *pending = *(u8 **) (self + 0x34);
        u16 f;

        if (pending != NULL) {
            *(u8 **) (self + 0x30) = pending;
            *(u16 *) (self + 0x2c) = *(u16 *) (self + 0x2e);
            *(u8 **) (self + 0x34) = NULL;
            goto L_800BAE34;
        }

        f = *(u16 *) (self + 0x20);
        if (f & 0x8000) {
            goto L_800BA964;
        }
        if (flagsF70 == 0) {
            *(u16 *) (self + 0x20) = f | 0x4000;
            *(u16 *) (self + 0x2c) -= 1;
            return;
        } else {
            f &= ~0x4000;
            *(u16 *) (self + 0x20) = f;
            if (self[0x12] > self[0x14]) {
                *(u16 *) (self + 0x20) |= 0x200;
            }
            MaybePlayUISound(0x181);
            goto L_800BA964;
        }
    }

L_800BA964:
    *(u16 *) (self + 0x20) &= ~0x2;
    *(void **) (self + 0x30) = NULL;
    return;

L_800BA97C:
    {
        u16 f = *(u16 *) (self + 0x20);
        f &= ~0x2;
        *(u16 *) (self + 0x20) = f;

        if (flags340 == 0) {
            f = *(u16 *) (self + 0x20);
            *(u16 *) (self + 0x20) = f | 0x4000;
            *(u16 *) (self + 0x2c) -= 1;
            return;
        }

        f = *(u16 *) (self + 0x20);
        f &= ~0x4000;
        *(u16 *) (self + 0x20) = f;
        if (flags200 != 0) {
            *(u16 *) (self + 0x20) |= 0x2;
        }
    }
    if (self[0x12] > self[0x14]) {
        *(u16 *) (self + 0x20) |= 0x200;
    }
    goto L_800BAE34;

L_800BA9EC:
    *(u16 *) (self + 0x20) |= 0x200;
    goto L_800BAD0C;

L_800BA9FC:
    if (self[0x14] != 0) {
        self[0x14] = 0;
    } else {
        self[0x14] = self[0x12];
    }
    goto L_800BAE34;

L_800BAA20:
    {
        u16 cursor = *(u16 *) (self + 0x2c);
        u8 *buf = *(u8 **) (self + 0x30);
        s8 subOp;

        *(u16 *) (self + 0x2c) = cursor + 1;
        subOp = (s8) buf[cursor];

        switch (subOp) {
        case 0:
            goto L_800BAA60;
        case 1:
            goto L_800BAA80;
        case 2:
            goto L_800BAAA0;
        case 3:
            goto L_800BAAEC;
        default:
            goto L_800BAE44;
        }
    }

L_800BAA60:
    {
        u16 cursor = *(u16 *) (self + 0x2c);
        u8 *buf = *(u8 **) (self + 0x30);
        *(u16 *) (self + 0x2c) = cursor + 1;
        *(s16 *) (self + 0x22) = (s8) buf[cursor];
    }
    goto L_800BAE44;

L_800BAA80:
    if (flagsF70 == 0) {
        *(u16 *) (self + 0x2c) -= 2;
        goto L_800BAE44;
    } else {
        goto L_800BAE34;
    }

L_800BAAA0:
    memset(self + 0x24, 0, (s32) self[0x10] * self[0x11] * 4);
    self[0x12] = self[0x14];
    self[0x13] = 0;
    *(u16 *) (self + 0x82) = (u16) (self[0x14] * *(s16 *) (self + 0x18));
    *(u16 *) (self + 0x20) &= ~0x200;
    goto L_800BAE44;

L_800BAAEC:
    *(u16 *) (self + 0x2c) += 2;
    goto L_800BAE44;

L_800BAB08:
    {
        u16 cursor = *(u16 *) (self + 0x2c);
        u8 *buf = *(u8 **) (self + 0x30);
        s8 letter = (s8) buf[cursor];
        s32 letterIndex;

        *(u16 *) (self + 0x2c) = cursor + 1;

        if (letter == 0x25) {
            goto L_800BAD0C;
        }

        letterIndex = letter - 0x53;

        if ((u32) letterIndex > 0x22) {
            goto L_800BACE8;
        }

        switch (letterIndex) {
        case 0: /* 'S': raw string-pointer substitution */
        {
            u8 *argp = *(u8 **) (self + 0x28);
            char *arg = *(char **) argp;

            *(u8 **) (self + 0x28) = argp + 4;
            *(u16 *) (self + 0x2e) = *(u16 *) (self + 0x2c);
            *(u8 **) (self + 0x34) = *(u8 **) (self + 0x30);
            *(u16 *) (self + 0x2c) = 0;
            *(u8 **) (self + 0x30) = (u8 *) arg;
            goto L_800BAE34;
        }
        case 0x10: /* 'c' */
        {
            u8 *argp = *(u8 **) (self + 0x28);
            s32 arg = *(s32 *) argp;

            *(u8 **) (self + 0x28) = argp + 4;
            sprintf((char *) (self + 0x84), lbl_8029EDD4, arg);
            *(u16 *) (self + 0x2e) = *(u16 *) (self + 0x2c);
            *(u8 **) (self + 0x34) = *(u8 **) (self + 0x30);
            *(u16 *) (self + 0x2c) = 0;
            *(u8 **) (self + 0x30) = self + 0x84;
            goto L_800BAE34;
        }
        case 0x11: /* 'd' */
        {
            u8 *argp = *(u8 **) (self + 0x28);
            s32 arg = *(s32 *) argp;

            *(u8 **) (self + 0x28) = argp + 4;
            sprintf((char *) (self + 0x84), lbl_8029EDCC, arg);
            *(u16 *) (self + 0x2e) = *(u16 *) (self + 0x2c);
            *(u8 **) (self + 0x34) = *(u8 **) (self + 0x30);
            *(u16 *) (self + 0x2c) = 0;
            *(u8 **) (self + 0x30) = self + 0x84;
            goto L_800BAE34;
        }
        case 0x13: /* 'f' */
        {
            u8 *argp = *(u8 **) (self + 0x28);
            f32 arg = *(f32 *) argp;

            *(u8 **) (self + 0x28) = argp + 4;
            sprintf((char *) (self + 0x84), lbl_8029EDD8, arg);
            *(u16 *) (self + 0x2e) = *(u16 *) (self + 0x2c);
            *(u8 **) (self + 0x34) = *(u8 **) (self + 0x30);
            *(u16 *) (self + 0x2c) = 0;
            *(u8 **) (self + 0x30) = self + 0x84;
            goto L_800BAE34;
        }
        case 0x20: /* 's' */
        {
            u8 *argp = *(u8 **) (self + 0x28);
            s32 arg = *(s32 *) argp;
            u8 *resolved;

            *(u8 **) (self + 0x28) = argp + 4;
            resolved = (u8 *) ResolveRelOffsetEntry((s32) g_scene->eventRecords, arg);
            *(u16 *) (self + 0x2e) = *(u16 *) (self + 0x2c);
            *(u8 **) (self + 0x34) = *(u8 **) (self + 0x30);
            *(u16 *) (self + 0x2c) = 0;
            *(u8 **) (self + 0x30) = resolved;
            goto L_800BAE34;
        }
        case 0x22: /* 'u' */
        {
            u8 *argp = *(u8 **) (self + 0x28);
            s32 arg = *(s32 *) argp;

            *(u8 **) (self + 0x28) = argp + 4;
            sprintf((char *) (self + 0x84), lbl_8029EDD0, arg);
            *(u16 *) (self + 0x2e) = *(u16 *) (self + 0x2c);
            *(u8 **) (self + 0x34) = *(u8 **) (self + 0x30);
            *(u16 *) (self + 0x2c) = 0;
            *(u8 **) (self + 0x30) = self + 0x84;
            goto L_800BAE34;
        }
        default:
            goto L_800BACE8;
        }
    }

L_800BACE8:
    goto L_800BAD0C;

L_800BAD0C:
    {
        u8 *entry = GetGlyphTableEntry((FontAtlasContext *) atlas, curChar);

        if (entry != NULL) {
            u8 col = self[0x12];
            u8 row = self[0x13];
            u8 cols = self[0x10];
            void **grid = (void **) (self + 0x24);

            self[0x12] = col + 1;
            grid[row * cols + col] = entry;
            *(u16 *) (self + 0x82) += entry[3];
        }
    }

L_800BAD58:
    if (!(*(u16 *) (self + 0x20) & 0x200)) {
        u8 cols = self[0x10];
        s16 advance = *(s16 *) (self + 0x18);
        u16 accumWidth = *(u16 *) (self + 0x82);

        if (accumWidth < cols * advance) {
            goto L_800BAE1C;
        }
    }

    /* line-wrap */
    {
        u8 rowCap = self[0x14];
        u8 maxRows = self[0x11];
        u8 cols = self[0x10];
        s16 advance = *(s16 *) (self + 0x18);
        u8 row;

        self[0x12] = rowCap;
        *(u16 *) (self + 0x82) = (u16) (rowCap * advance);
        row = self[0x13] + 1;
        self[0x13] = row;

        if (row >= maxRows) {
            self[0x13] = maxRows - 1;
            memcpy(self + 0x24, self + 0x24 + cols * 4, (maxRows - 1) * cols * 4);
            memset(self + 0x24 + (maxRows - 1) * cols * 4, 0, cols * 4);
        }
    }

    *(u16 *) (self + 0x20) &= ~0x200;
    if (!(*(u16 *) (self + 0x20) & 0x402)) {
        goto L_800BAE44;
    }

L_800BAE1C:
    if (*(u16 *) (self + 0x20) & 0x402) {
        goto L_800BAE30;
    }
    if (flags240 == 0) {
        goto L_800BAE34;
    }
L_800BAE30:
    processed = 0;
L_800BAE34:
    processed++;
L_800BAE38:
    if (processed < self[0x1e]) {
        goto L_800BA880;
    }

L_800BAE44:
    *(u16 *) (self + 0x22) = *(u16 *) (self + 0x78);
}

/**
 * @note Address: 0x800BAE60
 * @note Size: 0xBC
 * @note Match: 100% (fuzzy)
 *
 * Advances a small ring-buffer-like history log inside `ctx`: copies ctx+0x14
 * into ctx+0x12, recomputes a s16 field (+0x82) as ctx[0x14] * ctx's own s16
 * at +0x18, then increments an entry counter (+0x13). Once the counter
 * reaches capacity (+0x11), it's clamped back down by 1 and the record array
 * at ctx+0x24 (raw bytes, record size ctx[0x10]) is shifted down by one
 * record via memcpy, with the freed last record zeroed via memset - a classic
 * "drop oldest, shift the rest down" ring buffer advance. Clears flag bit
 * 0x200 on a u16 at +0x20 unconditionally at the end.
 */
void AdvanceHistoryRing(void *ctx) {
    u8 *base = (u8 *) ctx;
    u8 itemSize;
    u8 count;
    u8 *records;

    base[0x12] = base[0x14];
    *(s16 *) (base + 0x82) = (s16) (base[0x14] * *(s16 *) (base + 0x18));

    count = base[0x13] + 1;
    base[0x13] = count;
    if (count >= base[0x11]) {
        base[0x13] = base[0x11] - 1;
        itemSize = base[0x10];
        records = *(u8 **) (base + 0x24);
        memcpy(records, records + ((itemSize * 4) & 0x3FC), itemSize * (base[0x11] - 1) * 4);
        count = base[0x10];
        memset(*(u8 **) (base + 0x24) + ((base[0x11] - 1) * count * 4), 0, count * 4);
    }
    *(u16 *) (base + 0x20) &= ~0x0200;
}

/**
 * @note Address: 0x800BAF1C (4 functions, through 0x800BAFC4)
 * @note Match: 100% (fuzzy)
 *
 * Graduated out of game/sweep/sweep_800BAF1C.c and game/sweep/
 * sweep_800BAF78.c: these 4 setters build up a small callback-driven
 * drawable object ("newObj" below - real struct/type name unconfirmed).
 * Confirmed via full disasm of this cluster's sole traced caller,
 * still-undecompiled fn_8006F690 (0x8006F690, size 0xDC):
 *
 *   fn_8006F690(a,b,c,d):
 *     conditionally releases (fn_800bb074), then always reallocates
 *     (fn_800bb0f4(a,b,c,d)) a "newObj" pointer cached at a persistent
 *     manager singleton's own +0xC field (the manager itself lives at
 *     -0x7b68(r13), a fixed global slot);
 *     newObj->flags(+0x20) |= 0x400;
 *     fn_800BAF1C(newObj, K, K)     // K = one shared f32 sdata2 constant
 *                                   // for BOTH farg0/farg1 - looks like a
 *                                   // default uniform scale of 1.0
 *     fn_800BAF78(newObj, fn_8006F5A4, 0x10, 0)
 *     newObj->0x38 = 0x80FF; newObj->4/6 = 192/80 (both literal, already
 *     16-aligned pixel dimensions); newObj->0x1C/0x1D = 0/0xA (literal,
 *     matches fn_800BAF28's own [0]/[1] shape but inlined here instead of
 *     called through it).
 *
 * fn_800BAF78's arg1 here is fn_8006F5A4 itself - a REAL, still-
 * undecompiled function (0x8006F5A4/0xAC bytes) - stored verbatim into
 * newObj+0x74 and later invoked as a draw callback. Disasm of fn_8006F5A4
 * traces a complete, real draw sequence that pins down what this object
 * actually is: it loads the persistent manager's own +0x88 field as a
 * texture id and calls `BindTextTexture(texId)` (game/
 * MessageTextureCache.c - the project's own real, already-landed message/
 * glyph-texture binder), sets `SetRenderOption(RENDER_OPTION_..=0x18,
 * 1)`, resets tev stage 0 (`MaybeResetTevStage(0)`), configures 2 tev
 * stages (`MaybeSetTevStageParam(0,9,1,1,3,0)` /
 * `MaybeSetTevStageParam(0,0xd,1,1,3,0xe)`), calls
 * `MaybeFlushChannelState()`, then `DrawQuad(&literalTexturedRect, 1)`
 * (game/DrawQuad.h's real 2-arg (TexturedRect*, s16 depth) signature,
 * matched exactly by the call's own register setup) against a hardcoded
 * literal rect at 0x8017C4D8. In short: this specific caller configures
 * newObj as a small on-screen textured quad that draws whatever texture
 * id the manager singleton currently has cached - i.e. a generic
 * "drawable panel/quad with a callback" object being set up here to draw
 * a message/text-cache texture (192x80 px), not a render-target/pixel-
 * buffer allocator as an earlier pass's weaker hypothesis suggested.
 *
 * newObj+0x74 is confirmed to be a CALLBACK function pointer here (a real
 * function's address stored and later called through), not a sub-object
 * pointer - a genuine case of this project's generic "+0x74" offset
 * meaning something different on this struct than the task/channel
 * pointer role it plays on many other structs in this codebase.
 *
 * fn_800BAF34's own +0x10/+0x11 ("cell width/height" multiplier bytes)
 * and the aligned stride it computes into +4/+6 are shared with game/
 * sweep/sweep_800BA768.c's fn_800BA768 (same 2 offsets, same roles) -
 * see that file's own comment; fn_800BA768's callers are a disjoint set
 * from fn_8006F690's, so it's not confirmed to be literally the same
 * struct, just very likely a sibling/cousin type using the same layout
 * convention.
 */
void fn_800BAF1C(f32 *arg0, f32 farg0, f32 farg1) {
    arg0[2] = farg0;

    arg0[3] = farg1;
}

void fn_800BAF28(s16 *arg0, s16 arg1, s16 arg2) {
    arg0[0] = arg1;

    arg0[1] = arg2;
}

void fn_800BAF34(void *arg0, s16 arg1, s16 arg2) {
    M2C_FIELD(arg0, s16 *, 0x18) = arg1;

    M2C_FIELD(arg0, s16 *, 0x1A) = arg2;

    M2C_FIELD(arg0, s16 *, 4) = (s16) ((((M2C_FIELD(arg0, u8 *, 0x10) * M2C_FIELD(arg0, s16 *, 0x18)) + 0xF) & 0xFFFFFFF0) + 0x20);

    M2C_FIELD(arg0, s16 *, 6) = (s16) ((((M2C_FIELD(arg0, u8 *, 0x11) * M2C_FIELD(arg0, s16 *, 0x1A)) + 0xF) & 0xFFFFFFF0) + 0x20);
}

void fn_800BAF78(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    *(s32 *) ((u8 *) arg0 + 0x74) = arg1;
    *(s32 *) ((u8 *) arg0 + 0x6C) = arg2;
    if (arg2 & 2) {
        *(s32 *) ((u8 *) arg0 + 0x70) = (s32) GameHeapAlloc(arg3);
    } else {
        *(s32 *) ((u8 *) arg0 + 0x70) = arg3;
    }
}


/**
 * @note Address: 0x800BAFC4
 * @note Size: 0xB0
 * @note Match: 100.00% (fuzzy)
 *
 * Toggles a record's 0x20 flags-bit-0x20 state. If already set: clears a
 * bit in the shared g_widgetRecordManager bitfield (index from the record's own
 * +0x15 byte) and frees the record's +0x24/+0x70 heap buffers if set.
 * If not yet set: sets flags bit 0x1000, stores default +0x60/+0x64 f32
 * fields from 2 shared constants, and fires a UI sound. Real logic
 * confirmed via ground-truth disasm; struct/field semantics unconfirmed.
 *
 * NonMatching: raw_bytes_match confirms an honest 1-instruction-position
 * gap (2 relocation-order diffs, down from the original 4 - closed half
 * by block-scoping `volume`/`soundId`/`tone` together right after the
 * `newFlags` store, matching retail's real per-value evaluation order) -
 * retail's `li r3,0x183` (soundId) still schedules ahead of the
 * `0.0f` FPU load where this compile keeps them in source order;
 * a pure MWCC instruction-scheduling tie-break between independent
 * GPR/FPU ops, not reachable via further reordering.
 */
void ToggleRecordFlagAndTeardown(WidgetRecord *arg0) {
    u16 flags = *(u16 *)((u8 *)arg0 + 0x20);

    if (flags & 0x20) {
        g_widgetRecordManager[1] &= ~(1 << *((u8 *)arg0 + 0x15));
        if (*(u32 *)((u8 *)arg0 + 0x24) != 0) {
            GameHeapFree(*(void **)((u8 *)arg0 + 0x24));
            *(u32 *)((u8 *)arg0 + 0x24) = 0;
        }
        if (*(u32 *)((u8 *)arg0 + 0x70) != 0) {
            if (*(s32 *)((u8 *)arg0 + 0x6C) & 1) {
                GameHeapFree(*(void **)((u8 *)arg0 + 0x70));
            }
            *(u32 *)((u8 *)arg0 + 0x70) = 0;
        }
    } else {
        u16 newFlags = flags | 0x1000;
        s32 soundId;
        f32 tone;

        *(u16 *)((u8 *)arg0 + 0x20) = newFlags;
        {
            f32 volume = 0.0f;
            soundId = 0x183;
            tone = 2.0f;
            *(f32 *)((u8 *)arg0 + 0x60) = volume;
            *(f32 *)((u8 *)arg0 + 0x64) = tone;
            MaybePlayUISound(soundId);
        }
    }
}

/**
 * @note Address: 0x800BB074
 * @note Size: 0x80
 * @note Match: 100% (fuzzy)
 *
 * Releases one record's runtime-owned resources: clears its bit in the
 * shared g_widgetRecordManager bitfield (index from the record's own +0x15 byte,
 * same idiom as game/ToggleRecordFlagAndTeardown.c's own true-branch) and frees its
 * +0x24/+0x70 heap buffers if set (the +0x70 buffer only if its own
 * +0x6C flags word has bit 0 set). This is the exact same body as
 * ToggleRecordFlagAndTeardown.c's "flags & 0x20" branch, standing alone as its own
 * function here - not a call target of that function (both are real,
 * separately-compiled copies of the same source logic). Real struct/
 * field names unconfirmed. Caller: game/fn_8006F650.c, passing the
 * pointer stored at g_resultsScreenContext+0xC.
 */
void FreeRecordHeapBuffers(WidgetRecord *arg0) {
    g_widgetRecordManager[1] &= ~(1 << *((u8 *)arg0 + 0x15));
    if (*(u32 *)((u8 *)arg0 + 0x24) != 0) {
        GameHeapFree(*(void **)((u8 *)arg0 + 0x24));
        *(u32 *)((u8 *)arg0 + 0x24) = 0;
    }
    if (*(u32 *)((u8 *)arg0 + 0x70) != 0) {
        if (*(s32 *)((u8 *)arg0 + 0x6C) & 1) {
            GameHeapFree(*(void **)((u8 *)arg0 + 0x70));
        }
        *(u32 *)((u8 *)arg0 + 0x70) = 0;
    }
}

/* Local extern rather than game/GameHeap.h's own `u32`(=`unsigned long`)-
 * typed prototype - real disasm cross-check (decomp-permuter search)
 * confirms this call site needs the `unsigned int` parameter type to
 * reproduce retail's exact register allocation, an identical-width but
 * distinct-typedef tie-break (see kero_mwcc_typedef_register_alloc
 * memory). */


/**
 * @note Address: 0x800BB0F4
 * @note Size: 0x16C
 * @note Match: 97.36% (fuzzy)
 *
 * NonMatching, 8/92 insns: a pure register-renaming tiebreak around
 * `maskedCols`/`cols2`/`cellCount`/`bufSize` (retail keeps a different
 * subset live across the `GetFontAtlas`/`GameHeapAlloc` calls). Tried
 * moving the `y`-field store earlier (right after `x`, before the
 * `maskedCols`/`cols2` computations) - zero effect on the compiled
 * bytes either way, so not landed (kept the more readable field-order-
 * matching original). Not chased further.
 *
 * Allocates and initializes one "widget"/"record" from the shared
 * widget record manager `g_widgetRecordManager` - the real callee behind every
 * "AllocWidgetRecord-allocated UI widget" reference already documented
 * project-wide (game/CharacterSelectState.c, game/SaveSlotSelectState.c,
 * game/MaybeInitSaveScreenState.c, game/MaybeUpdateCourseSelectSelection.c,
 * game/UpdateAttractModeDialogPhase.c, game/fn_8006F690.c, and the 2
 * table-driven actor-event callers game/ActorEventHandlerCluster_80135220.c /
 * game/ActorEventLowOpCluster_80135394.c).
 *
 * Scans the manager's own `count` (+0) capacity against its own
 * active-record bitset (+1) for the first unset bit; if every slot is
 * already in use, returns NULL. Otherwise marks that slot's bit used,
 * zeroes the whole 0xD0-byte record, and initializes it as a text/
 * message-capable widget:
 *   - +0x0/+0x2: the caller's own `x`/`y` screen position, truncated to
 *     s16
 *   - +0x10: `((cols & 0x7f) << 1)` truncated to u8 - a doubled column
 *     count (glyph-grid width for the message typewriter - see
 *     game/AdvanceMessageTypewriter.c's own self+0x0/self+0x10 doc, since
 *     that function's own `arg0` is this exact record pointer, confirmed
 *     via game/fn_800BB594.c's `AdvanceMessageTypewriter(record+0x10, ...)`
 *     call using ITS OWN 0-based record-walk framing, i.e. numerically
 *     the same record this function returns)
 *   - +0x11: `rows` truncated to u8
 *   - +0x18/+0x1a: the shared `GetFontAtlas(0)` context's own
 *     `measureCellWidth`/`measureCellHeight` fields, copied in verbatim
 *   - +0x4/+0x6: a rounded-up-to-16 pixel box width/height, computed
 *     from those same cell metrics times `cols<<1`/`rows` respectively,
 *     plus a fixed 0x20 byte header/padding allowance
 *   - +0x8/+0xc: 0.0f (`0.0f`)
 *   - +0x1c/+0x1d: a default 0x10/0x10 (later overwritten per-widget by
 *     every real caller - see e.g. game/CharacterSelectState.c's own
 *     "+0x1C/+0x1D/+0x20/+0x38" comment)
 *   - +0x15: this record's own bit index into the manager's bitset
 *     (consumed by game/FreeRecordHeapBuffers.c/game/
 *     ToggleRecordFlagAndTeardown.c to clear that same bit on release)
 *   - +0x68: 1.0f (`1.0f`)
 *   - +0x24: a fresh `GameHeapAlloc(cols*rows*8)` glyph-pointer-grid
 *     buffer (`cols*rows` slots, 8 bytes each), zeroed - the same buffer
 *     game/AdvanceMessageTypewriter.c's own self+0x24 doc describes as
 *     "row-major array of resolved glyph-table-entry pointers", and the
 *     same one game/FreeRecordHeapBuffers.c/game/
 *     ToggleRecordFlagAndTeardown.c free back via their own +0x24 field
 *   - +0x7a: `cols*rows` (the glyph-grid's own cell count)
 *   - +0x20: a default 0x2000 flags value
 *   - +0x38: -1 (sentinel - "no texture/index allocated yet")
 *   - +0x64: 2.0f (`2.0f`) - the same pooled literal
 *     game/fn_800BB594.c's own +0x74 "rate" field default uses (this
 *     record's +0x64 is numerically that same +0x74 field once viewed
 *     through fn_800BB594.c's own 0x10-lower 0-based record framing)
 *   - +0x1e: 2
 *
 * Returns the new record pointer, or NULL if the manager has no free slot.
 * Real struct/field names beyond what's cross-confirmed above are still
 * unconfirmed - kept as raw offset casts, matching every other file in this
 * same record cluster (game/FreeRecordHeapBuffers.c,
 * game/ToggleRecordFlagAndTeardown.c, game/fn_800BB594.c).
 *
 * The `if (!maskedCols && !maskedCols) {}` below is a confirmed-necessary but
 * semantically-empty register-allocation perturbation - removing it regresses
 * the match; no real basis for it in retail's own source is claimed.
 */
WidgetRecord *AllocWidgetRecord(s32 x, s32 y, s32 cols, s32 rows) {
    u8 *mgr = g_widgetRecordManager;
    s32 count = mgr[0];
    s32 i;

    for (i = 0; i < count; i++) {
        if (!(mgr[1] & (1 << i))) {
            u8 *record = mgr + 0x10 + i * 0xD0;
            FontAtlasContext *atlas;
            s32 cols2;
            s32 maskedCols;
            s32 cellCount;
            s32 bufSize;
            s32 tmp;

            mgr[1] |= (1 << i);
            memset(record, 0, 0xD0);

            *(s16 *) (record + 0x0) = (s16) x;
            maskedCols = (cols & 0x7f) << 1;
            cols2 = cols << 1;
            *(s16 *) (record + 0x2) = (s16) y;
            record[0x10] = (u8) maskedCols;
            record[0x11] = (u8) rows;
            if (!maskedCols && !maskedCols) {
                /* empty - see file's own top comment */
            }
            record[0x1f] = 0;

            atlas = (FontAtlasContext *) GetFontAtlas(0);
            cellCount = cols * rows;
            *(u16 *) (record + 0x18) = atlas->measureCellWidth;
            *(u16 *) (record + 0x1a) = atlas->measureCellHeight;

            bufSize = cellCount << 3;

            tmp = (*(s16 *) (record + 0x18) * cols2 + 0xf) & ~0xf;
            tmp += 0x20;
            *(u16 *) (record + 0x4) = (u16) tmp;

            tmp = (rows * *(s16 *) (record + 0x1a) + 0xf) & ~0xf;
            tmp += 0x20;
            *(u16 *) (record + 0x6) = (u16) tmp;

            *(f32 *) (record + 0x8) = 0.0f;
            *(f32 *) (record + 0xc) = 0.0f;
            record[0x1d] = 0x10;
            record[0x1c] = 0x10;
            record[0x15] = (u8) i;
            *(f32 *) (record + 0x68) = 1.0f;

            *(void **) (record + 0x24) = GameHeapAlloc(bufSize);
            memset(*(void **) (record + 0x24), 0, bufSize);

            *(u16 *) (record + 0x7a) = (u16) cellCount;
            *(u16 *) (record + 0x20) = 0x2000;
            *(s32 *) (record + 0x38) = -1;
            *(f32 *) (record + 0x64) = 2.0f;
            record[0x1e] = 2;

            return (WidgetRecord *) record;
        }
    }

    return NULL;
}

/**
 * @note Address: 0x800BB260
 * @note Size: 0xCC
 * @note Match: 98.63% (fuzzy)
 *
 * Tears down every currently-active record in the shared
 * `g_widgetRecordManager` widget/text-box widget record manager, without
 * freeing the manager object itself (unlike game/
 * ResetResourceRecordManager.c, which additionally frees and reallocates
 * the whole manager). For each active record (same walk/idiom as
 * ResetResourceRecordManager.c's own release loop): clears its bit in the
 * manager's own bitset (index from the record's own +0x25 byte), frees
 * its own +0x34 buffer if set, and frees its own +0x80 buffer if set AND
 * its own +0x7C flags word has bit 0 set - the exact same per-record
 * teardown as game/FreeRecordHeapBuffers.c, just inlined here across
 * every active record instead of a single caller-supplied one. Finally
 * resets the manager's own cached resource slot (+4) back to "unloaded"
 * via ResetResourceSlotToUnloaded.
 *
 * Called with zero arguments from many state init/teardown handlers
 * project-wide (game/CharacterSelectState.c, game/LevelStateExit.c,
 * game/SaveSlotSelectState.c, game/CourseSelectStateExit.c/Init.c, game/
 * LevelStateExitAttractMode.c, game/LevelStateExitStrokePlay.c, game/
 * MaybeExitSaveScreenState.c/MaybeInitSaveScreenState.c, game/
 * MaybeExitSlideshowState.c/MaybeInitSlideshowState.c, game/
 * MaybeInitLoadingScreenState.c, game/ResultsStateExit.c, and several
 * others) - a real "release every UI widget/text box ever allocated"
 * cleanup, called on both entering and leaving a state, leaving the
 * manager itself alive and ready for the next state's own
 * AllocWidgetRecord calls.
 *
 * NonMatching: raw_bytes_match confirms every instruction/operand matches
 * retail except which of r30/r31 holds `mgr` vs. `record` - a pure
 * register-allocation swap (retail: mgr=r30/record=r31; ours: reversed),
 * 12 words differ, byte length identical (204/204). Real logic 100%
 * confirmed (same instruction sequence, same branch targets, same
 * relocations). Tried: declaration-order swap of `mgr`/`record`/`i`
 * (regressed to 15 diffs), hoisting `record`'s declaration to function
 * scope (no change), a `for` loop instead of `while` (no change), and a
 * decomp-permuter run (7400+ iterations, genetic mode, plateaued at
 * score 45-70, no exact match) - not chased further.
 */
void FreeAllWidgetRecords(void) {
    u8 *mgr = g_widgetRecordManager;

    if (mgr != NULL) {
        u8 *record = mgr;
        s32 i = 0;

        while (mgr[1] != 0) {
            if (mgr[1] & (1 << i)) {
                g_widgetRecordManager[1] &= ~(1 << record[0x25]);

                if (*(u32 *) (record + 0x34) != 0) {
                    GameHeapFree(*(void **) (record + 0x34));
                    *(u32 *) (record + 0x34) = 0;
                }

                if (*(u32 *) (record + 0x80) != 0) {
                    if (*(s32 *) (record + 0x7C) & 1) {
                        GameHeapFree(*(void **) (record + 0x80));
                    }
                    *(u32 *) (record + 0x80) = 0;
                }
            }
            record += 0xD0;
            i++;
        }

        ResetResourceSlotToUnloaded(*(s32 **) (mgr + 4));
    }
}


/* Called instead of drawing whenever the current game state is 0x11 - real
 * behavior/signature unconfirmed elsewhere (genuinely unreferenced project-
 * wide beyond this one call site), 0-arg per ground-truth disasm (no
 * argument-setup instructions before the `bl`). */
extern void fn_80098A78(void);


/* Real 4-entry function-pointer table at this exact call site - also
 * referenced by game/sweep_data/sweep_data_8024B138.c's own comment there,
 * though that comment's own index formula (`((flags>>1)&3)*4`, i.e. flag
 * bits 1-2) doesn't hold up against ground-truth disasm/rawdiff at THIS
 * call site: `rlwinm r0,r0,0x1f,0x1c,0x1d` (SH=31, a rotate-RIGHT-by-1, not
 * left) resolves to `(flags >> 3) & 3` - flag bits 3-4, one position
 * higher. Only slot 0 (DrawWidgetGlyphGrid, landed - see its own top
 * comment for the real per-cell glyph-quad draw algorithm) is a real,
 * non-trivial function - the other 3 are genuine confirmed no-ops
 * (Nop_800B9C28/24/20). Declared
 * locally as a typed array (rather than reusing that file's own untyped
 * 4-void*-member struct definition) to match this call site's own real
 * (self, fontAtlas, table) argument shape. */
typedef void (*WidgetGlyphDrawFn)(void *self, void *fontAtlas, void *table);
extern WidgetGlyphDrawFn lbl_8024FFF0[4];

/**
 * @note Address: 0x800BB32C
 * @note Size: 0x268
 * @note Match: 95.26% (fuzzy)
 *
 * Per-frame DRAW step for every currently-active record reachable via the
 * shared widget record manager blob g_widgetRecordManager (see
 * game/AllocWidgetRecord.c's own top comment for the manager layout) - the
 * render-side sibling of game/fn_800BB594.c's own per-frame TICK step
 * (both walk the exact same manager with the exact same 0-based framing;
 * this function even reads the same `+0x70` phase float that
 * game/fn_800BB594.c's own tick step writes). Called with zero arguments
 * once per frame from many *StateUpdate.c handlers project-wide
 * (game/CharacterSelectState.c, game/LevelStateUpdate.c,
 * game/SaveSlotSelectState.c, game/CourseSelectStateUpdate.c,
 * game/HubTransitionUpdate.c, game/LevelStateUpdateAttractMode.c,
 * game/LevelStateUpdateStrokePlay.c, game/MaybeUpdateSaveScreenState.c,
 * game/MaybeUpdateSlideshowState.c, game/ResultsStateUpdate.c) - always
 * AFTER that same state's own game/fn_800BB594.c call and interleaved with
 * other real GX draw calls in the same function, confirming this really
 * does issue draw commands (SetChannelMtx/BindTextTexture/a glyph-draw
 * dispatch), not just bookkeeping, despite living in an "Update" file (an
 * established project pattern - see e.g. game/DrawChampionAimRibbon.c's
 * own call sites).
 *
 * If the current game state is 0x11, calls fn_80098A78() instead of
 * drawing anything and returns.
 *
 * Otherwise, if the manager hasn't been allocated yet, does nothing.
 * Otherwise, lazily kicks a resource load for the manager's own cached
 * texture-cache entry (+4) if its own +4 handle is still the -1 sentinel
 * (`fn_8012D7E0(entry, 1, 0x430)` - the exact same "kick the load the
 * moment it's about to be drawn" idiom as game/DrawIndexedLevelBox.c's own
 * fn_8012D7E0 call and game/AttachMessageTextureCacheEntry.c's own +4
 * sentinel check), then for each bit set in the manager's own
 * active-record bitmask byte (+1), for that record:
 *   - skip (but still count) if the record has no +0x34 glyph buffer
 *     allocated yet, or if its own +0x30 flags word has bit 0x4 set (a
 *     real confirmed "don't draw this record" gate - meaning beyond that
 *     unconfirmed);
 *   - build a scale/pivot matrix: identity by default, but if the +0x30
 *     flags word has bit 0x1000 or 0x2000 set (the SAME "currently
 *     opening/closing" bits game/fn_800BB594.c's own +0x70 phase advance
 *     tests), reads that same +0x70 phase (inverted, `1.0f - phase`, when
 *     bit 0x1000 is set) as a uniform scale factor; if that scale is
 *     exactly 0.0f the record is fully collapsed and this record is
 *     skipped entirely (still counted); otherwise sets the matrix's own
 *     [0][0]/[1][1] diagonal to the scale and its own [3][0]/[3][1]
 *     translation to `pivot * (1.0f - scale)` (the standard "scale around
 *     a fixed pivot" transform), where `pivot = (boxWidth * pivotFracX,
 *     boxHeight * pivotFracY)` - `boxWidth`/`boxHeight` are the record's
 *     own +0x14/+0x16 fields (game/AllocWidgetRecord.c's own "rounded-up
 *     box width/height" fields) and `pivotFracX`/`pivotFracY` are its own
 *     +0x18/+0x1c fields (game/AllocWidgetRecord.c's own "0.0f" default
 *     float fields - real per-widget anchor fractions, unconfirmed beyond
 *     that default);
 *   - concats that scale/pivot matrix with a translate-only matrix built
 *     from the record's own +0x10/+0x12 screen position
 *     (game/AllocWidgetRecord.c's own `x`/`y` fields) and +0x78 Z
 *     (game/AllocWidgetRecord.c's own "1.0f default" field) via
 *     fn_801402A8, then applies the combined matrix via
 *     `SetChannelMtx(0, ...)`;
 *   - if the record's own +0x7c flags word has bit 0x10 set, calls the
 *     SAME per-record function-pointer field game/fn_800BB594.c's own
 *     tick step calls (+0x84), here with mode `3` and a raw `0` 3rd
 *     argument instead of that function's own mode `2`+dt - i.e. this one
 *     field/signature is reused for both a per-frame "tick" invocation and
 *     a per-frame "draw" invocation, gated by 2 different bits of the same
 *     +0x7c word; if that call returns non-zero, this record is done for
 *     this pass;
 *   - otherwise, unless the +0x30 flags word has bit 0x800 set, binds the
 *     manager's own cached texture-cache entry's own +8 texture id via
 *     BindTextTexture and calls DrawWidgetBoxMesh(record + 0x10) - a real
 *     9-slice tiled background-panel mesh draw for the record's own box
 *     (now landed, see that file's own top comment for the full algorithm);
 *   - either way, dispatches through the real 4-entry lbl_8024FFF0 table
 *     (see its own comment above) as
 *     `lbl_8024FFF0[(flags >> 3) & 3](record + 0x10, SetFontAtlas(record's
 *     own +0x2f font-atlas-index byte - game/AdvanceMessageTypewriter.c's
 *     own `self[0x1f]` field, same real byte through that function's own
 *     0x10-lower "self" framing), lbl_8024FFF0)`.
 *
 * Finally, if any record was active this pass, resets the channel matrix
 * back to identity via one more `Mtx44Identity`/`SetChannelMtx(0, ...)`
 * pair - real cleanup, only needed when this function actually touched the
 * channel matrix during the loop.
 *
 * Struct/field semantics beyond what's cross-confirmed above are left as
 * raw offset casts, same as game/FreeAllWidgetRecords.c/game/fn_800BB594.c/
 * game/ResetResourceRecordManager.c.
 *
 * NonMatching: raw_bytes_match confirms every instruction/operand/branch
 * target/relocation matches retail except one spot in the scale/pivot
 * matrix computation - retail rounds the (already-single-precision) phase
 * value into a second register via a redundant `frsp` before reusing it in
 * both `fmadds` calls; this compiles the same 2 `fneg`+2 `fmadds` shape but
 * reuses the one register directly, 1 instruction (4 bytes) short (612/616
 * real bytes). Tried: `pivot*(1.0f-phase)` (CSE'd to a shared `fsubs`+2
 * `fmuls`, 2 short), `pivot - pivot*phase` (fused to `fnmsubs`x2, 4 short),
 * a separate named copy of `phase` before the fmadds pair (no change), and
 * a genetic decomp-permuter run (~50 evaluated candidates, best found no
 * improvement over this shape) - a real MWCC register-scheduling tie-break,
 * not chased further.
 */
void DrawActiveWidgetRecords(void) {
    if (g_gameStateIndex == 0x11) {
        fn_80098A78();
        return;
    }

    {
        u8 *mgr = g_widgetRecordManager;

        if (mgr != NULL) {
            AlignedMtx44 mtx2;
            AlignedMtx44 mtx1;
            AlignedMtx44 mtx0;
            void *entry = *(void **) (mgr + 4);
            s32 localMask = mgr[1];
            u8 *record = mgr;
            s32 i;
            s32 activeCount;

            if (*(s32 *) ((u8 *) entry + 4) == -1) {
                fn_8012D7E0(entry, 1, 0x430);
            }

            activeCount = 0;
            for (i = 0; localMask != 0; record += 0xD0, i++) {
                s32 bit = 1 << i;
                void *loopEntry;
                s32 texId;
                u16 recordFlags;

                if (!(localMask & bit)) {
                    continue;
                }
                localMask &= ~bit;

                loopEntry = *(void **) (mgr + 4);
                texId = *(s32 *) ((u8 *) loopEntry + 8);

                if (*(void **) (record + 0x34) == NULL) {
                    goto count_record;
                }
                if (*(u16 *) (record + 0x30) & 4) {
                    goto count_record;
                }

                Mtx44Identity(mtx0.m);
                recordFlags = *(u16 *) (record + 0x30);

                if (recordFlags & 0x3000) {
                    f32 boxWidth = (f32) *(s16 *) (record + 0x14);
                    f32 boxHeight = (f32) *(s16 *) (record + 0x16);
                    f32 pivotFracX = *(f32 *) (record + 0x18);
                    f32 pivotFracY = *(f32 *) (record + 0x1c);
                    f32 pivotOffsetX = boxWidth * pivotFracX;
                    f32 pivotOffsetY = boxHeight * pivotFracY;
                    f32 phase = *(f32 *) (record + 0x70);

                    if (recordFlags & 0x1000) {
                        phase = 1.0f - phase;
                    }

                    if (phase == 0.0f) {
                        goto count_record;
                    }

                    {
                        f32 negPivotOffsetX = -pivotOffsetX;
                        f32 negPivotOffsetY = -pivotOffsetY;

                        mtx0.m[1][1] = phase;
                        mtx0.m[0][0] = phase;
                        mtx0.m[3][0] = negPivotOffsetX * phase + pivotOffsetX;
                        mtx0.m[3][1] = negPivotOffsetY * phase + pivotOffsetY;
                    }
                }

                Mtx44Identity(mtx1.m);
                mtx1.m[3][0] = (f32) *(s16 *) (record + 0x10);
                mtx1.m[3][1] = (f32) *(s16 *) (record + 0x12);
                mtx1.m[3][2] = *(f32 *) (record + 0x78);

                fn_801402A8(mtx0.m, mtx0.m, mtx1.m);
                SetChannelMtx(0, mtx0.m);

                if (*(u32 *) (record + 0x7c) & 0x10) {
                    s32 (*tickFn)(void *, s32, u32) = *(void **) (record + 0x84);

                    if (tickFn(record + 0x10, 3, 0) != 0) {
                        goto count_record;
                    }
                }

                if (!(*(u16 *) (record + 0x30) & 0x800)) {
                    BindTextTexture(texId);
                    DrawWidgetBoxMesh(record + 0x10);
                }
                lbl_8024FFF0[(*(u16 *) (record + 0x30) >> 3) & 3](
                    record + 0x10, SetFontAtlas(record[0x2f]), lbl_8024FFF0);

count_record:
                activeCount++;
            }

            if (activeCount > 0) {
                Mtx44Identity(mtx2.m);
                SetChannelMtx(0, mtx2.m);
            }
        }
    }
}


/* Per-record "apply flags/dt" step, called on the record's own +0x10
 * sub-struct - see game/AdvanceMessageTypewriter.c's own doc comment for
 * the full writeup (a message/text-box "reveal one more character"
 * typewriter step). */

/**
 * @note Address: 0x800BB594
 * @note Size: 0x1F4
 * @note Match: 84.28% (fuzzy)
 *
 * Per-frame driver for every currently-active record reachable via the
 * shared widget record manager blob g_widgetRecordManager (see
 * game/ResetResourceRecordManager.c's own top comment for the manager
 * layout). Does nothing if the manager hasn't been allocated yet.
 *
 * Otherwise, for each bit set in the manager's own active-record bitmask
 * byte (+1), for that record:
 *   - if the record's own +0x7C flags word has bit 0x8 set, calls a
 *     per-record function pointer at +0x84 with (record+0x10, 2, the
 *     caller's own `dt` reinterpreted as a raw u32 bit pattern rather than
 *     passed as a real float - confirmed via ground-truth disasm, the
 *     callback's own real 3rd-parameter type is an integer, not f32); if
 *     that call returns non-zero, this record is done for this pass;
 *   - otherwise, if the record has no +0x34 buffer allocated yet, this
 *     record is also done for this pass;
 *   - otherwise, if the record's own +0x30 flags word has either of bits
 *     0x1000/0x2000 set: advances a 0..1 "phase" float at +0x70 by
 *     `2.0f * (record's own +0x74 rate) * dt` per call (snapping straight
 *     to 1.0f instead whenever the current game state is 0x11); once
 *     phase reaches >= 1.0f:
 *       - if +0x30 bit 0x1000 is also set, retires the record entirely -
 *         clears its bit (indexed by its own +0x25 byte) out of the
 *         manager's own bitmask and frees its +0x34/+0x80 heap buffers
 *         (+0x80 only when its own +0x7C bit 0 is set) - the exact same
 *         teardown idiom as game/ResetResourceRecordManager.c's own
 *         release loop;
 *       - otherwise just clears +0x30 bits 0x1000/0x2000;
 *       - either way (except the retire case, which skips straight to the
 *         next record), resets a +0x32 countdown counter back to 0;
 *   - otherwise (neither 0x1000 nor 0x2000 set in +0x30): counts the same
 *     +0x32 countdown counter down by 1 per call (clamped at 0, signed
 *     16-bit) while it's still positive; once it reaches 0, and only once
 *     +0x40 or +0x44 is non-NULL: sets +0x30 bit 0x2 (only when +0x30 bit
 *     0x4000 is clear AND the caller's own `flags & 0x240` is non-zero),
 *     then unconditionally calls AdvanceMessageTypewriter(record+0x10, flags, dt).
 *
 * Struct/field semantics unconfirmed beyond what
 * game/ResetResourceRecordManager.c already established (+0x25 slot
 * index, +0x34/+0x80 heap buffers, +0x7C flags) - left as raw offset
 * casts, same as that file and game/FreeRecordHeapBuffers.c/
 * game/ToggleRecordFlagAndTeardown.c.
 *
 * NonMatching (496/500 bytes; every branch target/callee/relocation
 * confirmed correct via ground-truth disasm and raw_bytes_match, register
 * allocation matches retail's exactly): the only remaining diff is the
 * `+0x32` countdown counter's own initial zero-check - retail emits a
 * plain `lha`+`cmpwi` pair there, this compiles to `lha`+`extsh.`
 * instead (semantically identical - both just test the same freshly
 * loaded signed 16-bit value against 0), one instruction (4 bytes)
 * short. Tried both branch directions (`== 0`/`!= 0`), a named local vs.
 * a direct pointer-dereference comparison, and re-deriving the
 * decremented value via a fresh load instead of reusing the same local -
 * MWCC picks `extsh.` every time for this exact shape. A genetic
 * decomp-permuter run (500+ evaluated candidates) also plateaued without
 * closing it - a real MWCC instruction-selection tie-break, not chased
 * further.
 */
void fn_800BB594(s32 flags, f32 dt) {
    u8 *record = g_widgetRecordManager;

    if (record != NULL) {
        s32 localMask = record[1];
        s32 i;
        s32 flagsGate = flags & 0x240;

        for (i = 0; localMask != 0; record += 0xD0, i++) {
            s32 bit = 1 << i;
            f32 localDt;
            u16 recordFlags;

            if (!(localMask & bit)) {
                continue;
            }
            localMask &= ~bit;
            localDt = dt;

            if (*(u32 *) (record + 0x7c) & 0x8) {
                s32 (*tickFn)(void *, s32, u32) = *(void **) (record + 0x84);
                if (tickFn(record + 0x10, 2, *(u32 *) &localDt) != 0) {
                    continue;
                }
            }

            if (*(void **) (record + 0x34) == NULL) {
                continue;
            }

            recordFlags = *(u16 *) (record + 0x30);

            if (recordFlags & 0x3000) {
                f32 rate = *(f32 *) (record + 0x74);
                f32 rateDt = rate * localDt;
                f32 phase = *(f32 *) (record + 0x70);

                phase = 2.0f * rateDt + phase;
                *(f32 *) (record + 0x70) = phase;

                if (g_gameStateIndex == 0x11) {
                    *(f32 *) (record + 0x70) = 1.0f;
                }

                if (*(f32 *) (record + 0x70) >= 1.0f) {
                    if (recordFlags & 0x1000) {
                        u8 slotIndex = *(record + 0x25);

                        g_widgetRecordManager[1] &= ~(1 << slotIndex);

                        if (*(void **) (record + 0x34) != NULL) {
                            GameHeapFree(*(void **) (record + 0x34));
                            *(void **) (record + 0x34) = NULL;
                        }
                        if (*(void **) (record + 0x80) != NULL) {
                            if (*(s32 *) (record + 0x7c) & 1) {
                                GameHeapFree(*(void **) (record + 0x80));
                            }
                            *(void **) (record + 0x80) = NULL;
                        }
                        continue;
                    }
                    *(u16 *) (record + 0x30) = recordFlags & ~0x3000;
                }
                *(u16 *) (record + 0x32) = 0;
            } else {
                if (*(s16 *) (record + 0x32) == 0) {
                    if (*(void **) (record + 0x40) != NULL || *(void **) (record + 0x44) != NULL) {
                        if (!(recordFlags & 0x4000) && flagsGate != 0) {
                            *(u16 *) (record + 0x30) |= 0x2;
                        }
                        AdvanceMessageTypewriter(record + 0x10, flags, localDt);
                    }
                } else {
                    s16 counter = *(s16 *) (record + 0x32) - 1;

                    *(s16 *) (record + 0x32) = counter;
                    if (counter < 0) {
                        *(s16 *) (record + 0x32) = 0;
                    }
                }
            }
        }
    }
}
