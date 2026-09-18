#include <dolphin/types.h>
#include <dolphin/gx/GXVert.h>
#include <dolphin/gx/GXGeometry.h>
#include "game/DrawEngineFlush.h"
#include "game/DrawWidgetBoxMesh.h"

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

extern const f32 lbl_8029EDBC; /* 0.0f - real value confirmed via direct DOL float read; same pooled literal as game/AllocWidgetRecord.c/game/fn_800BB594.c's own use */
extern const f32 lbl_8029EDB8; /* 0.1f - real value confirmed via direct DOL float read; added to the record's own +0x68 field (this function's `self`-relative framing - see below) to form every emitted vertex's Z coordinate */
extern const f32 lbl_8029EDC0; /* 16.0f - real value confirmed via direct DOL float read; one 16-unit mesh-grid cell's world-space width/height (a "half" super-cell step, used for the odd-leftover edge column/row) */
extern const f32 lbl_8029EDC4; /* 32.0f - real value confirmed via direct DOL float read; one full 32-unit ("2x2 cell") super-cell step, the normal column/row width/height */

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
        f32 x__ = lbl_8029EDBC;                                              \
        f32 y0__ = (y0Init);                                                 \
        f32 y1__ = (y1Init);                                                 \
        s32 col__;                                                           \
        for (col__ = 0; col__ < (colsVal); col__ += 2) {                     \
            s32 remaining__ = (colsVal) -col__;                              \
            s32 lastCol__ = (remaining__ == 3);                              \
            f32 step__ = lastCol__ ? lbl_8029EDC0 : lbl_8029EDC4;            \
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
 * @note Match: 49.67% (fuzzy) fuzzy (real compiled size 1204 vs retail's 1540
 *       bytes - see the NonMatching note below for why)
 *
 * The tiled 9-slice background-panel mesh draw step for the shared widget/
 * text-box resource-load-record manager (see game/AllocWidgetRecord.c's own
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
 *     (`lbl_8029EDB8`) to form the Z coordinate of every emitted vertex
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

    y0 = lbl_8029EDBC;
    table = (const BoxMeshTileUV *) lbl_80250000;
    z = lbl_8029EDB8 + *(f32 *) (rec + 0x68);
    y1 = y0 + lbl_8029EDC4;
    DRAW_BOX_MESH_ROW(&table[0], y0, y1, cols, z);
    y0 = y1;

    rowLimit = rows - 3;
    for (row = 2; row < rowLimit; row += 2) {
        y1 = y0 + lbl_8029EDC4;
        DRAW_BOX_MESH_ROW(&table[3], y0, y1, cols, z);
        y0 = y1;
    }

    if (row == rowLimit) {
        y1 = y0 + lbl_8029EDC0;
        DRAW_BOX_MESH_ROW(&table[3], y0, y1, cols, z);
        y0 = y1;
    }

    y1 = y0 + lbl_8029EDC4;
    DRAW_BOX_MESH_ROW(&table[6], y0, y1, cols, z);
}
