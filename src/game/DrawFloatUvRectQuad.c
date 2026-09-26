#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/DrawFloatUvRectQuad.h"

/**
 * @note Address: 0x800A5E64
 * @note Size: 0xE0
 * @note Match: 97.41% (fuzzy)
 *
 * Widget/UI system's core screen-space quad draw primitive - ~44 real
 * call sites project-wide, always with a 0x18-byte `FloatUvRect` record
 * (matching this struct's own size exactly) and a per-call-site depth
 * constant. `GXBegin(GX_QUADS, GX_VTXFMT0, 4)`, standard TL/TR/BR/BL
 * corner order, `GXPosition3f32(x, y, depth)` + `GXTexCoord2s16(u, v)`
 * per vertex - real logic 100% confirmed via disasm; caller is expected
 * to have already configured the GX_VTXFMT0 vertex descriptor (no setup
 * call here, matching game/DrawQuadAtCorners.c's own sibling). `rect` is
 * the real `FloatUvRect *`; call sites whose 8 trailing bytes have a
 * different producer shape (HubRect's 2 f32s, the widget u32[6] copies,
 * byte-indexed table bases) cast explicitly - the union in the header is
 * what makes every one of those shapes legal.
 *
 * NonMatching, 25/56 real instruction diffs (raw_bytes_match) - every
 * instruction's mnemonic/operand/order is identical to retail; the sole
 * difference is which scratch register (r3 vs r4) holds the WGPIPE base
 * address materialized right after `GXBegin`, propagating through the
 * whole vertex-write block. Same class of irreducible-from-C-source tie
 * as dolphin/os/OS.c's own `ClearArena` (confirmed unfixable there via a
 * 257k-iteration permuter run) - a decomp-permuter attempt here hit an
 * unrelated `__builtin_va_list` preprocessing failure in its own
 * self-test compile (not a real logic issue), not re-attempted given the
 * precedent.
 */
void DrawFloatUvRectQuad(FloatUvRect *rect, f32 depth) {
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(rect->x0, rect->y0, depth);
    GXTexCoord2s16(rect->uv.corners.u0, rect->uv.corners.v0);
    GXPosition3f32(rect->x1, rect->y0, depth);
    GXTexCoord2s16(rect->uv.corners.u1, rect->uv.corners.v0);
    GXPosition3f32(rect->x1, rect->y1, depth);
    GXTexCoord2s16(rect->uv.corners.u1, rect->uv.corners.v1);
    GXPosition3f32(rect->x0, rect->y1, depth);
    GXTexCoord2s16(rect->uv.corners.u0, rect->uv.corners.v1);
    GXEnd();
}
