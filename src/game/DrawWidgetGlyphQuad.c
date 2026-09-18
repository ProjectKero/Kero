#include <dolphin/types.h>
#include <dolphin/gx/GXVert.h>
#include <dolphin/gx/GXGeometry.h>
#include "game/DrawWidgetGlyphQuad.h"

/**
 * @note Address: 0x800B9FA8
 * @note Size: 0x1BC
 * @note Match: 97.12% (fuzzy) fuzzy (25/91 raw words differ; a pure register-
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
}
