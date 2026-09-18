#include <dolphin/types.h>
#include <dolphin/gx/GXVert.h>
#include <dolphin/gx/GXGeometry.h>
#include "game/Message.h"
#include "game/LayoutTextLine.h"
#include "game/DrawEngineFlush.h"

extern f32 lbl_8029EAF0; /* 1.0f - real Z-depth constant for this quad type, AND (same literal, same .sdata2 constant-pool slot) the exact sentinel `scale` is compared against to pick between this function's 2 real vertex-position paths (see below) */
extern FontAtlasContext *g_activeFontAtlas;

/**
 * @note Address: 0x8009A1F4
 * @note Size: 0x3A8
 * @note Match: 51.31% (fuzzy)
 *
 * Real single-line text renderer, confirmed field-for-field via full disasm
 * (build/GKREB2/asm/game/DrawText.s, dumped straight from the retail DOL):
 * measures `text` via LayoutTextLine (game/LayoutTextLine.c), centers it
 * horizontally around `centerX` (matching the same round-toward-zero
 * `width/2` idiom used throughout this project for "s32 >> 31 then shift"
 * halving), calls MaybeFlushChannelState (game/DrawEngineFlush.c) - a real
 * call previously missing from this port entirely - then emits one
 * GX_QUADS textured+colored quad per glyph (TL/TR/BR/BL vertex order,
 * POS3f32 + COLOR3u8 (only 3 color bytes are read from `colorArg` - the low
 * byte is dead, never read by retail) + TEXCOORD2s16, matching
 * DrawColoredQuad's own established vertex order). `unused` is a real
 * argument at the retail call site (game/HubTransition.c passes
 * `&g_languagePreviewStrings` there) but is never read anywhere in this
 * function's own body - a harmless extra argument, not a bug (the
 * dangerous direction, a callee reading MORE than the caller supplies, is
 * what's actually unsafe - see the [[kero_no_kr_functions]] standing
 * rule).
 *
 * `scale` does NOT widen each glyph's own UV rectangle (a previous,
 * incorrect port of this function assumed that) - the U-right texture
 * coordinate is always `unk0 + advance*params.unk8` (`params.unk8` is
 * `FontAtlasContext.atlasCellWidth`, copied in by LayoutTextLine - see
 * game/Message.h; a plain s16*s16 integer multiply, confirmed identical to
 * game/DrawTextGlyphs.c's own DrawGlyphQuadsForAtlas, an independently-
 * landed sibling using the exact same formula) in BOTH of retail's 2 real
 * branches, regardless of `scale`. `scale` instead scales each vertex's
 * own {x,y} SCREEN POSITION about a pivot point {centerX, y + atlas->
 * measureCellHeight/2} - i.e. the whole quad grows/shrinks around its own
 * center, not just its texture mapping. Retail picks between 2
 * mathematically-equivalent ways to compute that position depending on
 * whether `scale == lbl_8029EAF0` (1.0f, the "no scaling" case):
 *   - scale == 1.0f: skip the transform entirely (real retail still runs
 *     an explicit `frsp` per coordinate here, but `(v-piv)*1+piv == v`
 *     bit-for-bit for every finite v/piv, so a plain `(f32)` cast is the
 *     same value) - this is the ONLY path a previous port of this function
 *     implemented, unconditionally, for every call.
 *   - scale != 1.0f: real Gekko paired-single - {x,y} and {nextX,yBottom}
 *     are each loaded/stored as one paired-single vec2 (`psq_l`/`psq_st`),
 *     the shared pivot pair is subtracted via `ps_sub`, then `scale` (a
 *     plain scalar) is multiplied back in and the pivot re-added via
 *     `ps_madds0` (which broadcasts scale's own ps0 slot across both
 *     lanes) - m2c can't decode ps_* math (see kero_ps_math_asm_blocks
 *     memory), hand-transcribed directly from disasm as an asm block
 *     (established convention, most recently game/HubTransitionUpdate.c's
 *     ScaleBoxAboutCenterAndDraw, which uses this exact same `ps_sub`+
 *     `ps_madds0` formula but was CONFIRMED NOT mergeable with this file
 *     into one shared function - see that function's own comment for the
 *     real MWCC compile+rebuild test showing that factoring the shared
 *     math out changes -inline auto's compiled shape at the call site even
 *     for a trivial helper, so both stay independent asm islands).
 *     Retail hoists the pivot-pair `psq_l`
 *     out of the per-glyph loop (loaded once, kept live in a register
 *     across every iteration); this port's asm block reloads it every
 *     iteration instead (a real, accepted residual - MWCC's own inline-asm
 *     dialect doesn't have a clean way to keep a `register f32` paired-
 *     single value live across loop iterations through repeated asm
 *     blocks the way retail's own register allocator does across a single
 *     un-split loop body).
 *
 * UPDATED (this pass): went from 32.4% fuzzy / always-wrong-formula to
 * 41.8% fuzzy in a prior pass (3 logic fixes: the missing
 * MaybeFlushChannelState() call, the corrected uRight formula (`params.unk8`,
 * not `scale`), and the real per-vertex scale-about-pivot transform for
 * `scale != 1.0f`).
 *
 * THIS PASS found one more real structural bug, not just a register
 * tie-break: retail computes `x`/`pivot[0]`/`pivot[1]` UNCONDITIONALLY right
 * after the `LayoutTextLine` call, and only checks `count <= 0` and returns
 * AFTER that computation - immediately before loading the r/g/b color bytes
 * and calling `MaybeFlushChannelState`/`GXBegin` (confirmed directly from
 * disasm: retail's `ble <epilogue>` guard sits well after the `fctiwz`/
 * `fadds`/`stfs` sequence that produces `x`/`pivot[1]`, not right after the
 * `bl LayoutTextLine`). The previous port checked `count <= 0` and returned
 * immediately after the call, before ever computing `x`/`pivot` - behaviorally
 * identical (the early-out path never uses those values either way) but a
 * real, closeable ordering mismatch, not a hypothetical one - fixing it
 * (moving the check to after the x/pivot computation) raised fuzzy match
 * from 41.8% to 45.8% (raw_bytes_match: 226 -> 225 real differences - the
 * ordering fix's real effect is concentrated in the instruction-count/
 * scheduling shape captured by fuzzy_match_percent, not the flagged-word
 * count, since most of both functions' bodies still differ word-by-word on
 * register-allocation grounds even where the underlying value is correct).
 * Also swapped the scale-comparison operand order (`lbl_8029EAF0 != scale`,
 * not `scale != lbl_8029EAF0`) to match retail's `fcmpu cr0, f0, f30`
 * (constant loaded into f0 compared first) instead of the reverse.
 *
 * Still NonMatching overall. Confirmed-remaining, not-yet-chased residuals,
 * all register-allocation/scheduling class, none logic (re-verified against
 * fresh disasm this pass, not just carried over from before):
 *   1) retail saves/restores r27-r31 as one `stmw`/`lmw` (5 registers);
 *      this port only needs r28-r31 (4), so MWCC emits individual
 *      `stw`/`lwz` instead - one fewer live callee-saved GPR than retail's
 *      real allocation. Tried explicitly caching all 3 color bytes plus
 *      count plus x with no register-count change; not a source-level fix,
 *      genuinely a register-pressure artifact elsewhere in the function.
 *   2) the scale!=1.0f path's asm block reloads the pivot pair every
 *      iteration (see above) instead of retail's hoisted single load.
 *   3) retail hoists 4 pieces of setup (the &glyphs[0] pointer, the
 *      int-to-float magic-double constant, and the GX write-gather-pipe's
 *      high address half) ABOVE the `if (scale != 1.0f)` branch entirely,
 *      shared by BOTH the scale!=1.0f and scale==1.0f loops; this port
 *      recomputes each independently inside its own loop since the 2 loops
 *      are written as separate C statements with no shared expression for
 *      MWCC's CSE to recognize across the branch. Tried explicitly caching
 *      `uRight`/`nextX` OUT of local variables (recomputing them inline at
 *      each GX call site instead, per this project's usual "don't cache,
 *      re-derive fresh" lever) for the scale==1.0f loop specifically - this
 *      made the match measurably WORSE (254/308 mismatches vs 247/297
 *      before), confirming this loop's locals ARE genuinely load-bearing
 *      here, unlike the usual pattern; reverted.
 *   4) the scale==1.0f path's int-to-float conversions (x/nextX/yBottom)
 *      schedule differently than retail's own magic-number-double
 *      (0x4330000080000000, lbl_8029EAF8) trick - same values, different
 *      instruction interleaving, not hand-matched instruction-for-
 *      instruction here.
 */
s32 DrawText(u8 *text, s32 colorArg, void *unused, f32 scale, f32 centerX, f32 y) {
    GlyphMetric glyphs[256];
    DrawGlyphParams params;
    union {
        s32 i;
        u8 b[4];
    } color;
    FontAtlasContext *atlas = g_activeFontAtlas;
    s32 count;
    s32 width;
    u8 r, g, b;
    f32 yBottom;
    f32 pivot[2];
    s32 x;
    s32 i;

    color.i = colorArg;

    count = LayoutTextLine(text, glyphs, &params, &width);

    x = (s32) (centerX - (f32) (width / 2));
    pivot[0] = centerX;
    pivot[1] = y + (f32) (atlas->measureCellHeight / 2);

    if (count <= 0) {
        return count;
    }

    r = color.b[0];
    g = color.b[1];
    b = color.b[2];

    MaybeFlushChannelState();
    GXBegin(GX_QUADS, GX_VTXFMT0, (count * 4) & 0xFFFC);

    if (lbl_8029EAF0 != scale) {
        for (i = 0; i < count; i++) {
            s32 nextX = x + glyphs[i].advance;
            s16 uRight = (s16) (glyphs[i].unk0 + glyphs[i].advance * params.unk8);
            f32 tl[2];
            f32 br[2];

            yBottom = y + params.unk4;
            tl[0] = (f32) x;
            tl[1] = y;
            br[0] = (f32) nextX;
            br[1] = yBottom;

            {
                register f32 *piv = pivot;
                register f32 *a = tl;
                register f32 *bp = br;
                register f32 s = scale;
                register f32 pc, p0, p1;
                asm {
                    psq_l pc, 0(piv), 0, 0
                    psq_l p0, 0(a), 0, 0
                    psq_l p1, 0(bp), 0, 0
                    ps_sub p0, p0, pc
                    ps_sub p1, p1, pc
                    ps_madds0 p0, p0, s, pc
                    ps_madds0 p1, p1, s, pc
                    psq_st p0, 0(a), 0, 0
                    psq_st p1, 0(bp), 0, 0
                }
            }

            GXPosition3f32(tl[0], tl[1], lbl_8029EAF0);
            GXColor3u8(r, g, b);
            GXTexCoord2s16(glyphs[i].unk0, glyphs[i].unk2);

            GXPosition3f32(br[0], tl[1], lbl_8029EAF0);
            GXColor3u8(r, g, b);
            GXTexCoord2s16(uRight, glyphs[i].unk2);

            GXPosition3f32(br[0], br[1], lbl_8029EAF0);
            GXColor3u8(r, g, b);
            GXTexCoord2s16(uRight, (s16) (glyphs[i].unk2 + params.unkA));

            GXPosition3f32(tl[0], br[1], lbl_8029EAF0);
            GXColor3u8(r, g, b);
            GXTexCoord2s16(glyphs[i].unk0, (s16) (glyphs[i].unk2 + params.unkA));

            x = nextX;
        }
    } else {
        for (i = 0; i < count; i++) {
            s32 nextX = x + glyphs[i].advance;
            s16 uRight = (s16) (glyphs[i].unk0 + glyphs[i].advance * params.unk8);

            yBottom = y + params.unk4;

            GXPosition3f32((f32) x, y, lbl_8029EAF0);
            GXColor3u8(r, g, b);
            GXTexCoord2s16(glyphs[i].unk0, glyphs[i].unk2);

            GXPosition3f32((f32) nextX, y, lbl_8029EAF0);
            GXColor3u8(r, g, b);
            GXTexCoord2s16(uRight, glyphs[i].unk2);

            GXPosition3f32((f32) nextX, yBottom, lbl_8029EAF0);
            GXColor3u8(r, g, b);
            GXTexCoord2s16(uRight, (s16) (glyphs[i].unk2 + params.unkA));

            GXPosition3f32((f32) x, yBottom, lbl_8029EAF0);
            GXColor3u8(r, g, b);
            GXTexCoord2s16(glyphs[i].unk0, (s16) (glyphs[i].unk2 + params.unkA));

            x = nextX;
        }
    }
    GXEnd();
    return count;
}
