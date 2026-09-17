#include <dolphin/types.h>
#include <dolphin/gx/GXVert.h>
#include <dolphin/gx/GXGeometry.h>
#include "game/DrawQuadAtCorners.h"

/**
 * @note Address: 0x800A4FA8
 * @note Size: 0xDC
 * @note Match: 96.45%
 *
 * Found while chasing game/fn_80065680.c's own undecompiled callees (was a
 * completely unclaimed function inside the auto blob between
 * game/AllocScaleRecord.c and game/SetTevPresetA.c). Sibling of game/
 * DrawOffsetQuad.c's own DrawQuadOffsetXY family (same TexturedRect vertex
 * shape, POS3s16 + TEXCOORD2s16, same TL/TR/BR/BL winding) but with a real
 * difference confirmed via direct disasm: instead of shifting the rect's
 * OWN x0/y0/x1/y1 by a delta, this REPLACES them outright with the 4
 * explicit corner arguments, while still drawing with `uvRect`'s own
 * u0/v0/u1/v1 - i.e. "draw an explicit screen-space box using an atlas
 * entry's texture coordinates only". Confirmed real 6-argument signature
 * from its own body; its one class of real callers (game/fn_80065680.c)
 * always passes 4 literal corner constants forming a rectangle plus a
 * fixed `depth`=1, consistent with this reading. Same stack-copy-then-
 * mutate idiom as its DrawOffsetQuad.c siblings.
 *
 * NonMatching. UPDATED 2026-09-10: rawdiff (raw_bytes_match) showed a real
 * bug - retail's on-stack rect stores r.x1 before r.y0 (an x0/x1/y0/y1
 * field-assignment order, not the C-source-literal x0/y0/x1/y1 order);
 * reordering the 4 field assignments to match fixed that block exactly,
 * 31/55 -> 29/55 instruction mismatches (same 220-byte size before/after).
 * Remaining gap is the GXBegin vertex-write block's whole-scale register
 * rotation (retail's r10/r9/r8/r7/r6/r5/r3/r0 FIFO-address/value roles vs
 * ours) - same class of residual as game/DrawGradientQuad.c. Ran the
 * permuter 2026-09-06 (~9500 iterations, -j 10, GC/2.7 +
 * `-use_lmw_stmw on`) pre-dating this fix: found a candidate scoring 190
 * vs base 235, but applying the EXACT diff structure (verified via
 * `report.json`, not the permuter's own score) showed zero
 * fuzzy_match_percent change - a confirmed scorer-vs-ground-truth false
 * positive, not a real fix. Reverted; not re-chased post-fix.
 */
void DrawQuadAtCorners(TexturedRect *uvRect, s16 depth, s32 x0, s32 y0, s32 x1, s32 y1) {
    TexturedRect r = *uvRect;

    r.x0 = (s16) x0;
    r.x1 = (s16) x1;
    r.y0 = (s16) y0;
    r.y1 = (s16) y1;

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3s16(r.x0, r.y0, depth);
    GXTexCoord2s16(r.u0, r.v0);

    GXPosition3s16(r.x1, r.y0, depth);
    GXTexCoord2s16(r.u1, r.v0);

    GXPosition3s16(r.x1, r.y1, depth);
    GXTexCoord2s16(r.u1, r.v1);

    GXPosition3s16(r.x0, r.y1, depth);
    GXTexCoord2s16(r.u0, r.v1);
    GXEnd();
}
