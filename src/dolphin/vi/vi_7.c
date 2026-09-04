#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/vi.h>
#include <dolphin/hw_regs.h>

/* real name/address confirmed (0x800DD7BC, 0x21C - immediately after
 * VIGetTvFormat, see vi_6.c) via this file's own disasm, not yet
 * independently implemented */

/* real SDK name/body, verbatim (projectPiki/pikmin2 src/Dolphin/vi/vi.c) -
 * GetCurrentDisplayPosition is confirmed inlined here (not a real call) via
 * disasm: this function reads __VIRegs[VI_VERT_COUNT]/[VI_HORIZ_COUNT]
 * directly with the same stable-read retry loop as pikmin2's real
 * GetCurrentDisplayPosition body, rather than calling it.
 *
 * 2026-09-04: retail materializes the loop's final hcount/vcount values
 * into 2 explicit `mr`s right before the __VIDisplayPositionToXY call
 * (not a fresh recompute) - adding named `finalH`/`finalV` locals
 * assigned right after the loop, passed to the call instead of
 * hcount/vcount directly, matches this and also fixes a real 2-
 * instruction length gap (was 18/24 raw diffs incl. a length mismatch,
 * now 8/24, same length as retail). Remaining gap is a pure r8/r9
 * register-number swap - tried both declaration orders for the new
 * locals and both statement orders for their assignment, no further
 * effect; ran the permuter (~4200 iterations, base score 295) with only
 * a marginal improvement, not chased further. */
void __VIGetCurrentPosition(s16* x, s16* y) {
    u32 hcount, vcount0, vcount;
    u32 finalH, finalV;

    vcount = __VIRegs[VI_VERT_COUNT] & 0x7FF;
    do {
        vcount0 = vcount;
        hcount = __VIRegs[VI_HORIZ_COUNT] & 0x7FF;
        vcount = __VIRegs[VI_VERT_COUNT] & 0x7FF;
    } while (vcount0 != vcount);

    finalH = hcount;
    finalV = vcount;
    __VIDisplayPositionToXY(finalH, finalV, x, y);
}
