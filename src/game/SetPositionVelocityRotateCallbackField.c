#include <dolphin/types.h>
#include "game/SetPositionVelocityRotateCallbackField.h"
#include "game/RotatePositionVelocityByFixedAngle.h"


/**
 * @note Address: 0x800583C0
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * First-time decompile of a previously fully-unclaimed gap. Looks up an
 * entry in a table of pointers at `a + 0x68` (real table/field shape
 * unconfirmed) and stores `&RotatePositionVelocityByFixedAngle`'s own
 * address into that entry's own +0x14 field - a callback-pointer
 * initializer. `RotatePositionVelocityByFixedAngle` itself returns s32,
 * hence the explicit function-pointer cast below - the slot's own
 * declared type is still unconfirmed.
 *
 * The table is written as `((u8 **) (a + 0x68))[b]`: indexing from a base
 * that already has the constant added is what gives retail's `add` then
 * immediate-offset `lwz`; `((u8 **) a)[b + 0x1A]` folds the constant into
 * the index instead.
 */
void SetPositionVelocityRotateCallbackField(s32 a, s32 b) {
    u8 *entry = ((u8 **) ((u8 *) a + 0x68))[b];

    *(void (**)(void)) (entry + 0x14) = (void (*)(void)) RotatePositionVelocityByFixedAngle;
}
