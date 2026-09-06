#include <dolphin/types.h>
#include <dolphin/gx/GXVert.h>
#include <dolphin/gx/GXGeometry.h>
#include "game/DrawQuad.h"
#include "game/DrawOffsetQuad.h"

/* Same TexturedRect layout as game/DrawQuad.c's own copy (x0,y0,x1,y1,
 * u0,v0,u1,v1, all s16) - redeclared locally per this project's established
 * convention (see game/DrawQuad.h's own top comment) rather than shared via
 * a real struct definition, since the real name/full field set isn't
 * confirmed. */
/**
 * @note Address: 0x800A5300
 * @note Size: 0x150
 *
 * First-time decompile (m2c + hand-disasm, no confirmed real caller found
 * project-wide yet). DrawColoredQuad's own vertex shape (POS3s16 +
 * COLOR4u8 + TEXCOORD2s16, same TL/TR/BR/BL winding as DrawQuad/
 * DrawColoredQuad) but with 2 differences confirmed via direct disasm: (1)
 * `color` arrives as one packed 0xRRGGBBAA u32 (matching this project's
 * other packed-color call sites, e.g. game/SoundOptionsMenuDraw.c's own
 * fn_800BBE74/MaybeDrawFullscreenGradientQuad calls) instead of 4 separate
 * u8 args - confirmed by the real code storing it to its own stack slot
 * and reading it back one byte at a time (`lbz`) in R/G/B/A order; (2) the
 * rect's own x0/x1 and y0/y1 are both shifted by (dx,dy) before being
 * drawn, u/v left untouched. Retail takes a real STACK COPY of the whole
 * rect (all 4 words read up front and spilled) before adjusting x/y and
 * emitting vertices from the copy - same idiom as this file's siblings and
 * game/HubTransitionUpdate.c's own ScaleBoxAboutCenterAndDraw.
 *
 * NonMatching, 83 raw byte diffs (raw_bytes_match, fuzzy 82.5%) - real
 * logic/field-offsets/call-order 100% confirmed. Remaining gap is 2
 * things: (1) retail extracts the 4 color bytes via 4 plain `lbz` reads of
 * its own stack-spilled copy of `color` where our compile extracts them
 * via shift+mask (tried a `u8 *rgba = (u8 *)&color; rgba[N]` rewrite to
 * force the same lbz shape - it DID switch to lbz reads but made the
 * overall diff worse, since it also changed the register-allocator's
 * stmw-vs-individual-stw prologue choice; reverted). (2) the same FIFO-
 * write register-numbering tie-break documented on this file's other 5
 * functions (see DrawQuadOffsetX's own comment for the full writeup) -
 * not chased further.
 */
void DrawColoredQuadOffset(TexturedRect *rect, s16 depth, u32 color, s32 dx, s32 dy) {
    TexturedRect r = *rect;
    u8 red = (u8) (color >> 24);
    u8 green = (u8) (color >> 16);
    u8 blue = (u8) (color >> 8);
    u8 alpha = (u8) color;

    r.x0 += dx;
    r.x1 += dx;
    r.y0 += dy;
    r.y1 += dy;

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3s16(r.x0, r.y0, depth);
    GXColor4u8(red, green, blue, alpha);
    GXTexCoord2s16(r.u0, r.v0);

    GXPosition3s16(r.x1, r.y0, depth);
    GXColor4u8(red, green, blue, alpha);
    GXTexCoord2s16(r.u1, r.v0);

    GXPosition3s16(r.x1, r.y1, depth);
    GXColor4u8(red, green, blue, alpha);
    GXTexCoord2s16(r.u1, r.v1);

    GXPosition3s16(r.x0, r.y1, depth);
    GXColor4u8(red, green, blue, alpha);
    GXTexCoord2s16(r.u0, r.v1);
    GXEnd();
}

/**
 * @note Address: 0x800A5450
 * @note Size: 0x114
 *
 * First-time decompile (m2c + hand-disasm, no confirmed real caller found
 * project-wide yet). DrawQuad's own vertex shape (POS3s16 + TEXCOORD2s16,
 * no color) but with the position shifted by (dx,dy) AND the u texture
 * coordinate independently shifted by du - v is left untouched. Confirmed
 * via direct disasm: only u0/u1 (not v0/v1) get the 3rd offset added. Same
 * stack-copy-then-mutate idiom as this file's siblings.
 *
 * NonMatching, 29 raw byte diffs (raw_bytes_match, fuzzy 96.7%) - real
 * logic/field-offsets/call-order 100% confirmed, entirely in the FIFO-
 * write vertex-emission tail. Same register-numbering tie-break as
 * DrawQuadOffsetX (see that function's own comment for the full writeup);
 * not chased further.
 */
void DrawQuadOffsetXYU(TexturedRect *rect, s16 depth, s32 dx, s32 dy, s32 du) {
    TexturedRect r = *rect;

    r.x0 += dx;
    r.x1 += dx;
    r.y0 += dy;
    r.y1 += dy;
    r.u0 += du;
    r.u1 += du;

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

/**
 * @note Address: 0x800A5564
 * @note Size: 0xFC
 *
 * DrawQuad's own vertex shape (POS3s16 + TEXCOORD2s16, no color), with
 * the whole rect's position shifted by (dx,dy) - u/v untouched. Real
 * 4-argument (rect, depth, dx, dy) shape confirmed both via direct disasm
 * and its one real call site (game/SoundOptionsMenuDraw.c's controller-
 * type icon-decoration loop, passing a real per-icon (x,y) position
 * table). Same stack-copy-then-mutate idiom as this file's siblings.
 *
 * NonMatching, 29 raw byte diffs (raw_bytes_match, fuzzy 96.4%) - same
 * FIFO-write register-numbering tie-break as DrawQuadOffsetX (see that
 * function's own comment); not chased further.
 */
void DrawQuadOffsetXY(TexturedRect *rect, s16 depth, s32 dx, s32 dy) {
    TexturedRect r = *rect;

    r.x0 += dx;
    r.x1 += dx;
    r.y0 += dy;
    r.y1 += dy;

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

/**
 * @note Address: 0x800A5660
 * @note Size: 0xE4
 *
 * DrawQuad's own vertex shape (POS3s16 + TEXCOORD2s16, no color), with
 * only the rect's y0/y1 shifted by dy - x/u/v untouched. Real 3-argument
 * (rect, depth, dy) shape confirmed via direct disasm AND both of its
 * real callers (game/HubTransitionUpdate.c's main-menu icon row picker,
 * which was previously mis-declared as a 3rd "texOffsetY" argument - it's
 * really a Y POSITION offset, confirmed by disasm showing it added onto
 * y0/y1 alongside the position writes, nowhere near the u/v writes;
 * game/SoundOptionsMenuDraw.c's row-highlight-box loop, which was
 * previously mis-declared with a bogus, unused 4th "selectMask" argument -
 * the real function only ever reads 3 registers, confirmed by direct
 * disasm showing no 4th-argument register read anywhere in its body).
 * Same stack-copy-then-mutate idiom as this file's siblings.
 *
 * NonMatching, 29 raw byte diffs (raw_bytes_match, fuzzy 96.1%) - same
 * FIFO-write register-numbering tie-break as DrawQuadOffsetX (see that
 * function's own comment); not chased further.
 */
void DrawQuadOffsetY(TexturedRect *rect, s16 depth, s32 dy) {
    TexturedRect r = *rect;

    r.y0 += dy;
    r.y1 += dy;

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

/**
 * @note Address: 0x800A5744
 * @note Size: 0xFC
 *
 * DrawQuad's own vertex shape (POS3s16 + TEXCOORD2s16, no color), with
 * x0/x1 shifted by dx AND u0/u1 independently shifted by du - y/v
 * untouched. Confirmed via direct disasm (mirrors DrawQuadOffsetXYU's
 * u-only-not-v pattern, but on the x/u axis instead of x,y/u). No
 * confirmed real caller found project-wide yet. Same stack-copy-then-
 * mutate idiom as this file's siblings.
 *
 * NonMatching, 29 raw byte diffs (raw_bytes_match, fuzzy 96.4%) - same
 * FIFO-write register-numbering tie-break as DrawQuadOffsetX (see that
 * function's own comment); not chased further.
 */
void DrawQuadOffsetXU(TexturedRect *rect, s16 depth, s32 dx, s32 du) {
    TexturedRect r = *rect;

    r.x0 += dx;
    r.x1 += dx;
    r.u0 += du;
    r.u1 += du;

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

/**
 * @note Address: 0x800A5840
 * @note Size: 0xE4
 *
 * DrawQuad's own vertex shape (POS3s16 + TEXCOORD2s16, no color), with
 * only x0/x1 shifted by dx - y/u/v untouched. Real 3-argument
 * (rect, depth, dx) shape confirmed via direct disasm AND its 11 real call
 * sites project-wide (game/SoundOptionsMenuDraw.c), all of which were
 * previously declared with a bogus, unused 4th "selectMask" argument -
 * same dead-register class as DrawQuadOffsetY's own SoundOptionsMenuDraw.c
 * callers, confirmed by direct disasm showing no 4th-argument register
 * read anywhere in this function's body. Same stack-copy-then-mutate
 * idiom as this file's siblings.
 *
 * NonMatching, 29 raw byte diffs (raw_bytes_match, fuzzy 96.1%) - real
 * logic/field-offsets/call-order 100% confirmed, entirely in the FIFO-
 * write vertex-emission tail: retail and our compile pre-fetch the same 8
 * halfwords (x0',y0',x1',y1',u0,v0,u1,v1) into temp registers in the same
 * order before writing them out, but MWCC's -O4 allocator assigns them
 * different specific register numbers each time (values/order/instruction
 * count identical, only WHICH register holds each value differs) - a pure
 * register-numbering tie-break, the same class documented extensively
 * elsewhere in this project (see kero_state_transition_register_swap and
 * kero_gxbegin_and_indexed_load_permuter_wins memory). Tried swapping the
 * x1/x0 increment order (made it worse, 33 diffs). UPDATED 2026-09-04: ran
 * a dedicated decomp-permuter session (tools/permuter_work/DrawQuadOffsetX,
 * single-function base.c + single-function target.o, `-j 16 --best-only
 * --stop-on-zero`, ~5200 iterations/5 minutes) - best score only reached
 * 195/225 (13% improvement), and the winning candidate was pure
 * noise-branch perturbation (2 unused temp vars + a `do{}while(0)` wrapper
 * around 3 of the 4 vertices, no genuine structural insight) - same
 * "artificial perturbation" class this project's own honesty policy
 * rejects porting back. Genuine register-allocator plateau, not chased
 * further.
 */
void DrawQuadOffsetX(TexturedRect *rect, s16 depth, s32 dx) {
    TexturedRect r = *rect;

    r.x0 += dx;
    r.x1 += dx;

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
