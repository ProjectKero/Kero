#include <dolphin/types.h>
#include "game/RenderPipelineState.h"

extern u8 lbl_8029A810[0x1420];

/**
 * @note Address: 0x8013338C
 * @note Size: 0x80
 * @note Match: 96.56% (fuzzy)
 *
 * Sets `windingFlipped` (`lbl_8029A810+0x1164`, already named/confirmed
 * via game/RenderPipelineState.c's own RenderState comment - gates
 * RenderOptionCode 0x16's front/back swap) and, only when it actually
 * changes, re-triggers `SetRenderOption(0x16, cullModeValue)`
 * (`+0x6B4`, also already named there) so the cull-mode swap logic picks
 * up the new winding state. Only `flipped == 0` or `1` do anything -
 * any other value is a real no-op (confirmed via the bounds checks
 * themselves, not a guess).
 *
 * 2026-09-04: fixed a real logic bug found via full ground-truth disasm
 * (the old version here was a stale/incomplete diagnosis) - the previous
 * C shape folded `flipped > 1` into the same `flipped >= 0` branch as
 * `flipped == 0`, so it wrongly called SetRenderOption for any value
 * `> 1` too (retail's real compare chain explicitly no-ops for
 * `flipped > 1`, reusing the CR from its `flipped == 1` compare rather
 * than a fresh test). Adding that branch and matching retail's nesting
 * (the `flipped == 1` body is retail's "else" arm, placed at the tail;
 * the `flipped == 0` body is inline right after the compare chain) took
 * this from an 8-byte-short/wrong-block-order gap down to a 4-byte-short
 * one: raw_bytes_match now 20/32 (down from a worse pre-fix state),
 * length 124 vs retail's 128. The single remaining difference is pure
 * branch polarity on the `flipped >= 0` test's negative arm - retail
 * emits `bge body; b end` (branch-to-body-then-unconditional-skip);
 * MWCC's -O4 here always normalizes this to the shorter `blt end`
 * (inverted, body as fallthrough) regardless of source shape - confirmed
 * by writing the *exact* retail control flow via explicit `goto`
 * (`if (0 <= flipped) goto body; goto end; body: ...`), which still
 * compiled back to the same inverted `blt`. Not reachable from any C
 * source under this compiler; not chased further. Ran decomp-permuter
 * 2026-09-06 (~29,600 iterations, -j 10, GC/2.7 + `-use_lmw_stmw on`):
 * best score never left the base (300) - reconfirms this is a genuine
 * plateau, not just an under-tested one.
 */
void SetWindingFlipped(s32 flipped) {
    if (lbl_8029A810[0x1164] != flipped) {
        if (flipped != 1) { // FIXME: try a switch here instead of an if-chain
            if (flipped < 1) {
                if (flipped >= 0) {
                    SetRenderOption(RENDER_OPTION_CULL_MODE, ((RenderState *) lbl_8029A810)->cullModeValue);
                    lbl_8029A810[0x1164] = (u8) flipped;
                }
            }
            /* flipped > 1: no-op, matches retail's real compare chain */
        } else {
            lbl_8029A810[0x1164] = (u8) flipped;
            SetRenderOption(RENDER_OPTION_CULL_MODE, ((RenderState *) lbl_8029A810)->cullModeValue);
        }
    }
}
