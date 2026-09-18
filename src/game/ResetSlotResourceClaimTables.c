#include <dolphin/types.h>
#include "game/ResetSlotResourceClaimTables.h"

extern u8 lbl_8028BDB0[0x40]; /* real backing storage: game/
                                * PersistentGameState.c's own
                                * `u8 lbl_8028BDB0[0x40];` - same claim
                                * table game/SlotResourceClaimCluster_
                                * 80113368.c's fn_80113368/fn_801133DC/
                                * fn_80113430 triad manages */
extern u8 lbl_8028BDF0[0x80]; /* real backing storage: game/
                                * PersistentGameState.c's own
                                * `u8 lbl_8028BDF0[0x80];` */

/**
 * @note Address: 0x801134A4
 * @note Size: 0x144
 * @note Match: 86.4% (fuzzy)
 *
 * Resets both claim tables (game/SlotResourceClaimCluster_80113368.c's
 * own doc comment) to their "unclaimed" 0xFF sentinel - one-time init,
 * genuinely 0 arguments (confirmed via this function's own disasm: r3 is
 * clobbered on the very first instruction without ever being read).
 *
 * Both loops correctly auto-unroll into retail's exact `mtctr`/`bdnz`
 * shape (4 iterations x 0x20 bytes, then 2 iterations x 0x20 bytes) once
 * written as an unsigned-counter `for` loop over a literal bound - a
 * signed counter or a `do`/`while` form both compiled to a materially
 * different (non-unrolled, or guard-checked) loop shape instead. The
 * remaining residual is retail keeping a genuinely dead, incrementing
 * counter register (r6) alongside the real pointer-advance register
 * inside the first loop's unrolled body - visible directly in ground-
 * truth disasm (`li r6,0` / `addi r6,r6,0x1`, never read again) - almost
 * certainly a leftover loop-counter variable in retail's real source that
 * a straightforward `for (i = 0; i < N; i++) arr[i] = 0xFF;` doesn't
 * reproduce once the loop is fully unrolled and the index optimized away.
 * Tried an explicit outer/inner-block hand-unroll to reintroduce a live
 * outer counter - compiled to the identical bytes as the plain loop
 * (MWCC unrolls both the same way), so not a source-level fix reachable
 * this way; not chased via the permuter given how narrow this residual is
 * (a single dead register, no logic difference).
 */
void ResetSlotResourceClaimTables(void) {
    u32 i;

    for (i = 0; i < 0x80; i++) {
        lbl_8028BDF0[i] = 0xFF;
    }
    for (i = 0; i < 0x40; i++) {
        lbl_8028BDB0[i] = 0xFF;
    }
}
