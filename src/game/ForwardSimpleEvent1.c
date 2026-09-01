#include <dolphin/types.h>

extern void fn_800A5F68(s32 a);

/**
 * @note Address: 0x800A5F44
 * @note Size: 0x24
 *
 * Confirmed via ground-truth disasm. Forwards its own argument directly to
 * fn_800A5F68. 88.89% - retail has one extra `mr r10, r3` (a dead register
 * copy, never read again, before the call) with no corresponding C
 * construct found; `volatile` produces a stack spill instead (worse, not
 * a register move). Not resolved.
 */
void MaybeForwardSimpleEvent1(s32 a) {
    fn_800A5F68(a);
}
