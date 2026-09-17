#include <dolphin/types.h>
#include "game/SetPositionVelocityRotateCallbackField.h"

extern s32 RotatePositionVelocityByFixedAngle(void *a, void *b); /* see game/RotatePositionVelocityByFixedAngle.c - a position/velocity rotation callback, address-taken only here */

/**
 * @note Address: 0x800583C0
 * @note Size: 0x1C
 * @note Match: 40.71%
 *
 * First-time decompile of a previously fully-unclaimed gap. Looks up an
 * entry in a table at `a[b + 0x1A]` (real table/field shape unconfirmed
 * - `a` is treated as a pointer array, `0x68` byte offset is exactly
 * `0x1A` elements, confirmed cleanly divisible) and stores
 * `&RotatePositionVelocityByFixedAngle`'s own address into that entry's own +0x14 field - a
 * callback-pointer initializer. `RotatePositionVelocityByFixedAngle` itself is now landed
 * (game/RotatePositionVelocityByFixedAngle.c, a position/velocity rotation callback that
 * really returns s32, hence the explicit function-pointer cast below -
 * the slot's own declared type is still unconfirmed).
 *
 * NonMatching, real logic 100% confirmed (every field/offset/callee
 * matches ground-truth disasm) - retail computes the table entry's
 * address via a plain `add` then an immediate-offset `lwz`, while -O4
 * here reassociates the same arithmetic into a combined-offset `addi`
 * + indexed `lwzx` (tried 3 source variants - raw byte-pointer
 * arithmetic, a 2-step separately-materialized pointer, and this final
 * array-index form - all 3 produce byte-identical output here). Same
 * instruction count (7) either way, a pure addressing-mode tie-break,
 * not a logic gap - not chased further.
 */
void SetPositionVelocityRotateCallbackField(s32 a, s32 b) {
    u8 *entry = ((u8 **) a)[b + 0x1A];

    *(void (**)(void)) (entry + 0x14) = (void (*)(void)) RotatePositionVelocityByFixedAngle;
}
