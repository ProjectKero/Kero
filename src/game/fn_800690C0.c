#include <dolphin/types.h>

extern f32 lbl_8029DE64;

/**
 * @note Address: 0x800690C0
 * @note Size: 0x30
 *
 * Task tick callback for the fade-out countdown task
 * (game/CreateFadeTask.c's MaybeCreateFadeTask, which registers this
 * exact signature via AllocTask). While `self`'s own +0x44 float is
 * above the floor value lbl_8029DE64, subtracts `delta` from it,
 * clamping back up to the floor if it undershoots. Always returns 0.
 * Real struct/field names unconfirmed.
 *
 * NonMatching, 2/13 raw diffs: logic/values fully correct (confirmed
 * via full instruction diff, identical otherwise). Retail loads
 * `self->0x44` before the lbl_8029DE64 constant; MWCC's scheduler
 * hoists the independent constant load first regardless of source
 * statement order here - a load-scheduling artifact, not a logic gap.
 */
s32 fn_800690C0(void *self, f32 delta) {
    u8 *base = (u8 *) self;
    f32 current = *(f32 *) (base + 0x44);
    f32 floor = lbl_8029DE64;

    if (current > floor) {
        *(f32 *) (base + 0x44) = *(f32 *) (base + 0x44) - delta;
        if (*(f32 *) (base + 0x44) < floor) {
            *(f32 *) (base + 0x44) = floor;
        }
    }
    return 0;
}
