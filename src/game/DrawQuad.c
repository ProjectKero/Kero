#include <dolphin/types.h>
#include <dolphin/gx/GXVert.h>
#include <dolphin/gx/GXGeometry.h>
#include "game/DrawQuad.h"

/* Real vertex layout, confirmed via full disasm of both functions (the
 * first draft of this file guessed a "4 independent corners" rect and was
 * wrong - re-derived from the raw FIFO write order, which only makes sense
 * as a standard 2-corner screen rect PLUS a 2-corner UV rect): a textured,
 * screen-space quad, drawn in the standard TL/TR/BR/BL vertex order with
 * POS3s16(x,y,depth) + TEXCOORD2s16(u,v) per vertex (DrawColoredQuad
 * additionally emits COLOR4u8 between them). Extremely widely reused:
 * DrawQuad has ~119 call sites project-wide, DrawColoredQuad ~34 - these
 * are the game's fundamental 2D UI-rendering primitives (buttons,
 * backgrounds, highlight boxes, etc), found while tracing the confirmed
 * DrawText/LayoutTextLine glyph renderer back to its own quad-drawing
 * primitive.
 *
 * BOTH FUNCTIONS TRUE 100% (raw_bytes_match, 0 diffs each). This file was
 * previously marked Matching with a comment claiming "exactly 1 of 73/54
 * words differs... the standard unresolved-bl-to-GXBegin relocation
 * placeholder" - that claim was WRONG, never actually raw_bytes_match-
 * checked (see kero_agent_false_matching_claims_incident memory).
 * Independent re-verification found DrawQuad 29/54 real word diffs and
 * DrawColoredQuad 70+/73 diffs plus a real 4-byte length mismatch - both
 * genuine bugs, not a relocation artifact. See each function's own
 * comment for the real fixes. */
typedef struct TexturedRect {
    s16 x0, y0, x1, y1;
    s16 u0, v0, u1, v1;
} TexturedRect;

/**
 * TRUE 100% (raw_bytes_match, 0/73 diffs). REAL SIGNATURE BUG found and
 * fixed: this function does NOT take 4 separate u8 r/g/b/a params - real
 * disasm spills a single packed 0xRRGGBBAA `color` word (arriving in ONE
 * register) to the stack and reads it back byte-by-byte (`stw` then 4x
 * `lbz`), the same packed-color convention already confirmed for the
 * sibling game/DrawOffsetQuad.c's DrawColoredQuadOffset (and game/
 * SoundOptionsMenuDraw.c/MaybeDrawFullscreenGradientQuad's own calls) -
 * the old 4-separate-u8-params signature was an m2c call-arg-merging
 * artifact never independently re-verified (game/LanguageSelectMenuDraw.c's
 * own pre-existing comment had already flagged this exact suspicion).
 * Byte-decomposing via a `u8*` alias to `&color` (not `>>`/`&` shifts) is
 * required to reproduce retail's real stack-spill-then-lbz shape, matching
 * game/DrawGradientQuad.c's own documented technique for the same idiom.
 * All 6 real call sites (game/LanguageSelectMenuDraw.c) updated to pass a
 * packed u32. After that fix, a whole-block register swap remained (same
 * FIFO-address-vs-scratch-register class as DrawQuad's own, see below) -
 * closed by a decomp-permuter run (tools/permuter_work/DrawColoredQuad,
 * 210 iterations to a zero-diff hit): a redundant `(unsigned long)` cast
 * on the LAST vertex's `rect->v1` texcoord read. The cast changes no
 * value (v1 truncates back to the same s16 bits either way) - its mere
 * presence perturbs MWCC's -O4 register scheduler, same documented class
 * as kero_gxbegin_prologue_plateau's `& 0xFFFC` fix. This is a real,
 * verified-in-the-real-build fix, but the cast itself has no confirmed
 * basis in retail's actual source - flagged per this project's honesty
 * policy for permuter-found, semantically-inert perturbations.
 */
void DrawColoredQuad(TexturedRect *rect, s16 depth, u32 color) {
    u8 *c = (u8 *) &color;
    u8 r = c[0];
    u8 g = c[1];
    u8 b = c[2];
    u8 a = c[3];

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3s16(rect->x0, rect->y0, depth);
    GXColor4u8(r, g, b, a);
    GXTexCoord2s16(rect->u0, rect->v0);

    GXPosition3s16(rect->x1, rect->y0, depth);
    GXColor4u8(r, g, b, a);
    GXTexCoord2s16(rect->u1, rect->v0);

    GXPosition3s16(rect->x1, rect->y1, depth);
    GXColor4u8(r, g, b, a);
    GXTexCoord2s16(rect->u1, rect->v1);

    GXPosition3s16(rect->x0, rect->y1, depth);
    GXColor4u8(r, g, b, a);
    GXTexCoord2s16(rect->u0, (unsigned long) rect->v1);
}

/**
 * TRUE 100% (raw_bytes_match, 0/54 diffs). Same as DrawColoredQuad but
 * with no color output at all - relies on the caller's already-set
 * channel/material color. The whole-block register swap (FIFO-address
 * register vs the first vertex's scratch-load register, immediately after
 * the GXBegin call) was closed by a decomp-permuter run (tools/
 * permuter_work/DrawQuad, 23 iterations to a zero-diff hit): adding a
 * mathematically redundant `& 0xFFFFu` mask on the LAST vertex's `rect->
 * y1` read. The mask changes no value (y1 is already s16, truncated to
 * the same 16 bits either way) - its mere presence perturbs MWCC's -O4
 * register scheduler, same documented class as kero_gxbegin_prologue_
 * plateau's `& 0xFFFC` fix. This is a real, verified-in-the-real-build
 * fix, but the mask itself has no confirmed basis in retail's actual
 * source - flagged per this project's honesty policy for permuter-found,
 * semantically-inert perturbations.
 */
void DrawQuad(TexturedRect *rect, s16 depth) {
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3s16(rect->x0, rect->y0, depth);
    GXTexCoord2s16(rect->u0, rect->v0);

    GXPosition3s16(rect->x1, rect->y0, depth);
    GXTexCoord2s16(rect->u1, rect->v0);

    GXPosition3s16(rect->x1, rect->y1, depth);
    GXTexCoord2s16(rect->u1, rect->v1);

    GXPosition3s16(rect->x0, rect->y1 & 0xFFFFu, depth);
    GXTexCoord2s16(rect->u0, rect->v1);
}
